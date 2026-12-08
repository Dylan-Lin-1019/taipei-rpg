#include "GuiApp.h"
#include "Storage.h"
#include <stdexcept>

#ifdef __EMSCRIPTEN__
#include <emscripten/html5.h>
// 網頁版：直接向瀏覽器登記「放開滑鼠／手指」事件，確保每次點擊都收得到
static bool webClick = false;
static Vector2 webClickPos = { 0, 0 };

// 把網頁上的座標（CSS 像素）換成遊戲畫面的座標
static void setWebClick(double x, double y)
{
    double w = 0, h = 0;
    emscripten_get_element_css_size("#canvas", &w, &h);
    if (w > 0 && h > 0)
    {
        webClickPos.x = static_cast<float>(x * GuiApp::WIDTH / w);
        webClickPos.y = static_cast<float>(y * GuiApp::HEIGHT / h);
        webClick = true;
    }
}
static EM_BOOL onWebMouseUp(int, const EmscriptenMouseEvent* e, void*)
{
    if (e->button == 0)
        setWebClick(e->targetX, e->targetY);
    return EM_FALSE;
}
static EM_BOOL onWebTouchEnd(int, const EmscriptenTouchEvent* e, void*)
{
    if (e->numTouches > 0)
        setWebClick(e->touches[0].targetX, e->touches[0].targetY);
    return EM_FALSE;
}
#endif

// ---------- 顏色 ----------
static const Color COL_BG = { 22, 26, 42, 255 };
static const Color COL_PANEL = { 34, 40, 62, 255 };
static const Color COL_PANEL_EDGE = { 70, 80, 120, 255 };
static const Color COL_BUTTON = { 52, 60, 92, 255 };
static const Color COL_BUTTON_HOVER = { 74, 86, 130, 255 };
static const Color COL_TEXT = { 235, 238, 245, 255 };
static const Color COL_SUBTEXT = { 160, 168, 190, 255 };
static const Color COL_GOLD = { 255, 200, 70, 255 };
static const Color HP_RED = { 230, 80, 90, 255 };
static const Color ENERGY_GREEN = { 90, 200, 120, 255 };
static const Color EXP_BLUE = { 90, 150, 240, 255 };

// 版面配置
static const Rectangle SCENE_RECT = { 20, 84, 420, 250 };
static const Rectangle STATS_RECT = { 20, 344, 420, 150 };
static const Rectangle PANEL_RECT = { 456, 84, 804, 410 };
static const Rectangle LOG_RECT = { 20, 506, 1240, 196 };

GuiApp::GuiApp()
    : screen(SCREEN_TITLE), panel(PANEL_MAIN), travelDest(-1), nameInput(""),
      clickUsed(false), clicked(false), lastTap(false), shakeTimer(0), lastEnemyHp(0), notice("")
{
}

GuiApp::~GuiApp()
{
    UnloadFont(font);
    UnloadFont(bigFont);
}

void GuiApp::loadAssets()
{
    // 只載入程式裡用得到的字（清單由 tools/gen_charset.py 產生）
    char* chars = LoadFileText("assets/charset.txt");
    int count = 0;
    int* codepoints = LoadCodepoints(chars, &count);
    font = LoadFontEx("assets/fonts/jf-openhuninn-2.1.ttf", 28, codepoints, count);
    bigFont = LoadFontEx("assets/fonts/jf-openhuninn-2.1.ttf", 64, codepoints, count);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(bigFont.texture, TEXTURE_FILTER_BILINEAR);
    UnloadCodepoints(codepoints);
    UnloadFileText(chars);

#ifdef __EMSCRIPTEN__
    emscripten_set_mouseup_callback("#canvas", nullptr, EM_FALSE, onWebMouseUp);
    emscripten_set_touchend_callback("#canvas", nullptr, EM_FALSE, onWebTouchEnd);
#endif
}

// =====================================================
// 小工具
// =====================================================

void GuiApp::text(const string& s, float x, float y, float size, Color c)
{
    Vector2 pos = { x, y };
    DrawTextEx(font, s.c_str(), pos, size, 1, c);
}

void GuiApp::bigText(const string& s, float x, float y, float size, Color c)
{
    Vector2 pos = { x, y };
    DrawTextEx(bigFont, s.c_str(), pos, size, 2, c);
}

float GuiApp::textWidth(const string& s, float size)
{
    return MeasureTextEx(font, s.c_str(), size, 1).x;
}

// 一個 UTF-8 字元佔幾個 byte（中文通常是 3 個）
static int utf8Length(unsigned char c)
{
    if (c < 0x80) return 1;
    if (c < 0xE0) return 2;
    if (c < 0xF0) return 3;
    return 4;
}

// 把一段文字依寬度切成好幾行
vector<string> GuiApp::wrap(const string& s, float size, float maxWidth)
{
    vector<string> lines;
    string current = "";
    int i = 0;
    while (i < static_cast<int>(s.size()))
    {
        int len = utf8Length(s[i]);
        string ch = s.substr(i, len);
        if (textWidth(current + ch, size) > maxWidth && current != "")
        {
            lines.push_back(current);
            current = "";
        }
        current += ch;
        i += len;
    }
    if (current != "")
        lines.push_back(current);
    return lines;
}

bool GuiApp::button(Rectangle r, const string& label, bool enabled, Color accent)
{
    Vector2 mouse = GetMousePosition();
#ifdef __EMSCRIPTEN__
    if (clicked)
        mouse = webClickPos;   // 網頁版用點擊當下的位置
#endif
    bool hover = enabled && CheckCollisionPointRec(mouse, r);
    Color fill = COL_BUTTON;
    if (!enabled)
        fill = Color{ 40, 44, 60, 255 };
    else if (hover)
        fill = COL_BUTTON_HOVER;

    DrawRectangleRounded(r, 0.25f, 8, fill);
    if (hover)
        DrawRectangleRoundedLinesEx(r, 0.25f, 8, 2, accent);
    // 左邊一條小色條
    DrawRectangleRounded(Rectangle{ r.x, r.y + 8, 5, r.height - 16 }, 1.0f, 4, enabled ? accent : COL_SUBTEXT);

    float size = 22;
    Color tc = enabled ? COL_TEXT : Color{ 110, 115, 135, 255 };
    text(label, r.x + 18, r.y + (r.height - size) / 2, size, tc);

    if (hover && !clickUsed && clicked)
    {
        clickUsed = true;
        return true;
    }
    return false;
}

void GuiApp::bar(float x, float y, float w, float h, int value, int maxValue, Color c, const string& label)
{
    float ratio = 0;
    if (maxValue > 0)
        ratio = static_cast<float>(value) / maxValue;
    if (ratio > 1) ratio = 1;
    if (ratio < 0) ratio = 0;
    DrawRectangleRounded(Rectangle{ x, y, w, h }, 0.5f, 6, Color{ 20, 22, 34, 255 });
    if (ratio > 0)
        DrawRectangleRounded(Rectangle{ x, y, w * ratio, h }, 0.5f, 6, c);
    string s = label + " " + to_string(value) + "/" + to_string(maxValue);
    text(s, x + 8, y + (h - 18) / 2, 18, COL_TEXT);
}

void GuiApp::panelBox(Rectangle r)
{
    DrawRectangleRounded(r, 0.04f, 8, COL_PANEL);
    DrawRectangleRoundedLinesEx(r, 0.04f, 8, 1, COL_PANEL_EDGE);
}

Color GuiApp::locationColor(int loc)
{
    if (loc == 0) return Color{ 90, 190, 110, 255 };    // 公館：綠
    if (loc == 1) return Color{ 240, 90, 130, 255 };    // 西門町：粉紅
    return Color{ 80, 150, 255, 255 };                  // 信義區：藍
}

void GuiApp::addLog(const string& s)
{
    log.push_back(s);
    if (log.size() > 60)
        log.erase(log.begin());
}

void GuiApp::pullMessages()
{
    vector<string> msgs = game.takeMessages();
    for (int i = 0; i < static_cast<int>(msgs.size()); i++)
        addLog(msgs[i]);
}

// 每做完一個動作就呼叫：取訊息、檢查戰鬥與結局
void GuiApp::afterAction()
{
    pullMessages();
    if (game.isOver())
    {
        screen = SCREEN_ENDING;
        return;
    }
    if (game.inCombat())
    {
        if (panel != PANEL_COMBAT && panel != PANEL_COMBAT_BAG)
            lastEnemyHp = game.getEnemy().getHp();
        if (panel != PANEL_COMBAT_BAG)
            panel = PANEL_COMBAT;
    }
    else if (panel == PANEL_COMBAT || panel == PANEL_COMBAT_BAG)
        panel = PANEL_MAIN;
    if (game.hasPendingQuest())
        panel = PANEL_QUEST_OFFER;
}

// =====================================================
// 主迴圈的一幀
// =====================================================

void GuiApp::frame()
{
    clickUsed = false;
    // 一般的點擊用「放開滑鼠」判斷；觸控板輕點有時按下和放開發生在同一幀，
    // 所以也用 raylib 的手勢偵測（GESTURE_TAP）補上，只算第一幀。
    bool tap = IsGestureDetected(GESTURE_TAP);
    clicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || (tap && !lastTap);
    lastTap = tap;
#ifdef __EMSCRIPTEN__
    clicked = webClick;
    webClick = false;
#endif
    if (shakeTimer > 0)
        shakeTimer -= GetFrameTime();

    BeginDrawing();
    ClearBackground(COL_BG);

    if (screen == SCREEN_TITLE)
        drawTitle();
    else if (screen == SCREEN_NAME)
        drawNameInput();
    else if (screen == SCREEN_PLAY)
        drawPlay();
    else
        drawEnding();

    EndDrawing();
}

// =====================================================
// 標題畫面
// =====================================================

void GuiApp::drawTitle()
{
    Rectangle sky = { 0, 0, WIDTH, HEIGHT };
    drawSky(sky, 21);
    drawXinyi(Rectangle{ 700, 160, 560, 560 }, true);
    drawXimen(Rectangle{ 0, 360, 520, 360 }, true);
    DrawRectangle(0, HEIGHT - 30, WIDTH, 30, Color{ 70, 75, 90, 255 });

    bigText("台北物語", 90, 120, 96, COL_GOLD);
    text("Taipei RPG — 七天的城市冒險", 96, 232, 28, COL_TEXT);

    Color accent = COL_GOLD;
    if (button(Rectangle{ 96, 300, 300, 60 }, "開始新遊戲", true, accent))
    {
        screen = SCREEN_NAME;
        nameInput = "";
    }
    if (button(Rectangle{ 96, 376, 300, 60 }, "讀取存檔", true, accent))
    {
        try
        {
            game.load(storageSavePath());
            log.clear();
            panel = PANEL_MAIN;
            screen = SCREEN_PLAY;
            afterAction();
        }
        catch (runtime_error& e)
        {
            notice = e.what();
        }
    }
    if (notice != "")
        text(notice, 96, 452, 22, HP_RED);
}

void GuiApp::drawNameInput()
{
    drawSky(Rectangle{ 0, 0, WIDTH, HEIGHT }, 18);
    drawGongguan(Rectangle{ 0, 300, WIDTH, 420 }, false);

    Rectangle box = { 340, 120, 600, 380 };
    panelBox(box);
    text("你的名字是？", box.x + 40, box.y + 30, 32, COL_TEXT);
    text("（可以用鍵盤輸入英文名字，或點下面的名字）", box.x + 40, box.y + 74, 20, COL_SUBTEXT);

    // 鍵盤輸入（英文與數字）
    int key = GetCharPressed();
    while (key > 0)
    {
        if (key >= 32 && key < 127 && nameInput.size() < 12)
            nameInput += static_cast<char>(key);
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && nameInput.size() > 0)
    {
        // 刪掉最後一個字（中文一個字佔好幾個 byte）
        int i = nameInput.size() - 1;
        while (i > 0 && (static_cast<unsigned char>(nameInput[i]) & 0xC0) == 0x80)
            i--;
        nameInput = nameInput.substr(0, i);
    }

    Rectangle input = { box.x + 40, box.y + 116, 520, 56 };
    DrawRectangleRounded(input, 0.2f, 8, Color{ 20, 24, 38, 255 });
    DrawRectangleRoundedLinesEx(input, 0.2f, 8, 2, COL_GOLD);
    string shown = nameInput;
    if (static_cast<int>(GetTime() * 2) % 2 == 0)
        shown += "|";
    text(shown, input.x + 16, input.y + 14, 28, COL_TEXT);

    const string presets[4] = { "小明", "阿華", "小美", "阿傑" };
    for (int i = 0; i < 4; i++)
    {
        if (button(Rectangle{ box.x + 40 + i * 130.0f, box.y + 196, 120, 48 }, presets[i], true, COL_GOLD))
            nameInput = presets[i];
    }

    bool start = button(Rectangle{ box.x + 40, box.y + 280, 250, 60 }, "出發！", true, COL_GOLD)
                 || IsKeyPressed(KEY_ENTER);
    if (button(Rectangle{ box.x + 310, box.y + 280, 250, 60 }, "返回", true, COL_SUBTEXT))
        screen = SCREEN_TITLE;
    if (start)
    {
        string name = nameInput;
        if (name == "")
            name = "旅人";
        game.newGame(name);
        log.clear();
        panel = PANEL_MAIN;
        screen = SCREEN_PLAY;
        afterAction();
    }
}

// =====================================================
// 遊戲畫面
// =====================================================

void GuiApp::drawPlay()
{
    // 戰鬥中一定顯示戰鬥面板
    if (game.inCombat() && panel != PANEL_COMBAT && panel != PANEL_COMBAT_BAG)
        panel = PANEL_COMBAT;

    drawTopBar();
    drawScene(SCENE_RECT);
    drawStats(STATS_RECT);
    drawLog(LOG_RECT);

    panelBox(PANEL_RECT);
    Rectangle inner = { PANEL_RECT.x + 24, PANEL_RECT.y + 20, PANEL_RECT.width - 48, PANEL_RECT.height - 40 };
    switch (panel)
    {
    case PANEL_MAIN: drawMainPanel(inner); break;
    case PANEL_TRAVEL: drawTravelPanel(inner); break;
    case PANEL_TRANSPORT: drawTransportPanel(inner); break;
    case PANEL_TALK: drawTalkPanel(inner); break;
    case PANEL_QUEST_OFFER: drawQuestOfferPanel(inner); break;
    case PANEL_SHOP: drawShopPanel(inner); break;
    case PANEL_BAG: drawBagPanel(inner, false); break;
    case PANEL_QUESTS: drawQuestsPanel(inner); break;
    case PANEL_COMBAT: drawCombatPanel(inner); break;
    case PANEL_COMBAT_BAG: drawBagPanel(inner, true); break;
    }
}

void GuiApp::drawTopBar()
{
    DrawRectangle(0, 0, WIDTH, 68, Color{ 16, 19, 32, 255 });
    int loc = game.getCurrentLocationId();
    DrawRectangle(0, 66, WIDTH, 2, locationColor(loc));

    bigText(game.getCurrentLocation().getName(), 24, 12, 40, locationColor(loc));

    string day = "第 " + to_string(game.getDay()) + " / " + to_string(Game::MAX_DAYS) + " 天";
    string time = to_string(game.getHour()) + ":00";
    text(day, 260, 22, 26, COL_TEXT);
    text(time, 420, 22, 26, COL_GOLD);

    // 一天的時間進度條（8:00 ~ 24:00）
    float ratio = (game.getHour() - Game::START_HOUR) / 16.0f;
    DrawRectangleRounded(Rectangle{ 520, 30, 200, 10 }, 1, 6, Color{ 50, 55, 80, 255 });
    DrawRectangleRounded(Rectangle{ 520, 30, 200 * ratio, 10 }, 1, 6, COL_GOLD);

    string money = "$ " + to_string(game.getPlayer().getMoney());
    text(money, WIDTH - 40 - textWidth(money, 30), 18, 30, COL_GOLD);
}

void GuiApp::drawScene(Rectangle r)
{
    float dx = 0;
    if (shakeTimer > 0)
        dx = (static_cast<int>(GetTime() * 60) % 2 == 0) ? 6 : -6;
    Rectangle s = { r.x + dx, r.y, r.width, r.height };

    BeginScissorMode(static_cast<int>(r.x), static_cast<int>(r.y), static_cast<int>(r.width), static_cast<int>(r.height));
    int hour = game.getHour();
    bool night = hour >= 19;
    drawSky(s, hour);
    int loc = game.getCurrentLocationId();
    if (loc == 0)
        drawGongguan(s, night);
    else if (loc == 1)
        drawXimen(s, night);
    else
        drawXinyi(s, night);

    // 主角（小人）
    float px = s.x + 70, py = s.y + s.height - 30;
    DrawCircle(static_cast<int>(px), static_cast<int>(py - 46), 10, Color{ 255, 220, 180, 255 });
    DrawRectangleRounded(Rectangle{ px - 10, py - 36, 20, 30 }, 0.4f, 4, COL_GOLD);
    DrawRectangle(static_cast<int>(px - 8), static_cast<int>(py - 8), 6, 10, Color{ 40, 40, 60, 255 });
    DrawRectangle(static_cast<int>(px + 2), static_cast<int>(py - 8), 6, 10, Color{ 40, 40, 60, 255 });

    if (game.inCombat())
        drawEnemy(s);
    EndScissorMode();
    DrawRectangleRoundedLinesEx(r, 0.04f, 8, 2, locationColor(loc));
}

void GuiApp::drawSky(Rectangle r, int hour)
{
    Color top, bottom;
    if (hour < 16)
    {
        top = Color{ 110, 180, 240, 255 };
        bottom = Color{ 200, 230, 255, 255 };
    }
    else if (hour < 19)
    {
        top = Color{ 250, 130, 90, 255 };
        bottom = Color{ 255, 210, 140, 255 };
    }
    else
    {
        top = Color{ 10, 14, 40, 255 };
        bottom = Color{ 40, 40, 90, 255 };
    }
    DrawRectangleGradientV(static_cast<int>(r.x), static_cast<int>(r.y),
                           static_cast<int>(r.width), static_cast<int>(r.height), top, bottom);
    if (hour >= 19)
    {
        // 星星（用固定的公式算位置，每一幀都一樣）
        for (int i = 0; i < 40; i++)
        {
            float sx = r.x + (i * 97) % static_cast<int>(r.width);
            float sy = r.y + (i * 53) % static_cast<int>(r.height * 0.5f);
            DrawCircle(static_cast<int>(sx), static_cast<int>(sy), 1.2f, Fade(WHITE, 0.7f));
        }
        DrawCircle(static_cast<int>(r.x + r.width - 60), static_cast<int>(r.y + 40), 16, Color{ 250, 245, 210, 255 });
    }
    else
        DrawCircle(static_cast<int>(r.x + r.width - 60), static_cast<int>(r.y + 40), 20, Color{ 255, 230, 120, 255 });
}

// 畫一棟有窗戶的大樓
static void building(float x, float y, float w, float h, Color c, bool night)
{
    DrawRectangle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(w), static_cast<int>(h), c);
    Color win = night ? Color{ 255, 220, 120, 255 } : Color{ 180, 210, 235, 255 };
    for (float wy = y + 8; wy + 8 < y + h - 4; wy += 16)
        for (float wx = x + 6; wx + 6 < x + w - 2; wx += 12)
        {
            // 晚上有些窗戶是暗的
            int k = static_cast<int>(wx * 7 + wy * 3) % 5;
            if (night && k == 0)
                continue;
            DrawRectangle(static_cast<int>(wx), static_cast<int>(wy), 6, 8, win);
        }
}

void GuiApp::drawGongguan(Rectangle r, bool night)
{
    float ground = r.y + r.height - 30;
    // 遠山
    DrawTriangle(Vector2{ r.x, ground }, Vector2{ r.x + r.width * 0.45f, ground }, Vector2{ r.x + r.width * 0.2f, ground - 90 },
                 night ? Color{ 30, 50, 60, 255 } : Color{ 110, 160, 120, 255 });
    DrawTriangle(Vector2{ r.x + r.width * 0.3f, ground }, Vector2{ r.x + r.width, ground }, Vector2{ r.x + r.width * 0.7f, ground - 110 },
                 night ? Color{ 25, 45, 55, 255 } : Color{ 90, 145, 105, 255 });
    // 低矮的公寓
    Color c = night ? Color{ 70, 60, 70, 255 } : Color{ 190, 150, 120, 255 };
    building(r.x + r.width * 0.25f, ground - 90, r.width * 0.16f, 90, c, night);
    building(r.x + r.width * 0.43f, ground - 70, r.width * 0.14f, 70, c, night);
    building(r.x + r.width * 0.75f, ground - 100, r.width * 0.16f, 100, c, night);
    // 椰子樹（台大的椰林大道）
    for (int i = 0; i < 2; i++)
    {
        float tx = r.x + r.width * (0.62f + i * 0.07f);
        DrawRectangle(static_cast<int>(tx), static_cast<int>(ground - 80), 6, 80, Color{ 120, 90, 60, 255 });
        DrawCircle(static_cast<int>(tx + 3), static_cast<int>(ground - 84), 18, night ? Color{ 30, 80, 50, 255 } : Color{ 60, 160, 80, 255 });
    }
    DrawRectangle(static_cast<int>(r.x), static_cast<int>(ground), static_cast<int>(r.width), 30, Color{ 80, 85, 95, 255 });
}

void GuiApp::drawXimen(Rectangle r, bool night)
{
    float ground = r.y + r.height - 30;
    // 西門紅樓（紅磚八角樓）
    float hx = r.x + r.width * 0.55f;
    DrawRectangle(static_cast<int>(hx), static_cast<int>(ground - 80), 90, 80, Color{ 170, 60, 50, 255 });
    DrawTriangle(Vector2{ hx + 100, ground - 80 }, Vector2{ hx + 45, ground - 115 }, Vector2{ hx - 10, ground - 80 },
                 Color{ 120, 40, 35, 255 });
    DrawRectangle(static_cast<int>(hx + 35), static_cast<int>(ground - 40), 20, 40, Color{ 60, 30, 25, 255 });
    // 五顏六色的商店與招牌
    Color shops[4] = { Color{ 230, 90, 130, 255 }, Color{ 90, 170, 230, 255 }, Color{ 250, 190, 60, 255 }, Color{ 140, 110, 220, 255 } };
    for (int i = 0; i < 4; i++)
    {
        float x = r.x + 110 + i * 34.0f;
        if (i >= 2)
            x = r.x + r.width * 0.82f + (i - 2) * 34.0f;
        Color c = night ? Color{ 60, 55, 80, 255 } : Color{ 200, 200, 210, 255 };
        building(x, ground - 120 + i * 10, 32, 120 - i * 10.0f, c, night);
        // 霓虹招牌（晚上會閃）
        bool on = !night || (static_cast<int>(GetTime() * 3) + i) % 3 != 0;
        if (on)
            DrawRectangle(static_cast<int>(x + 8), static_cast<int>(ground - 110 + i * 10), 14, 40, shops[i]);
    }
    DrawRectangle(static_cast<int>(r.x), static_cast<int>(ground), static_cast<int>(r.width), 30, Color{ 120, 100, 100, 255 });
}

void GuiApp::drawXinyi(Rectangle r, bool night)
{
    float ground = r.y + r.height - 30;
    Color tower = night ? Color{ 60, 90, 110, 255 } : Color{ 120, 170, 160, 255 };
    // 旁邊的大樓
    building(r.x + r.width * 0.2f, ground - 120, 40, 120, night ? Color{ 50, 55, 80, 255 } : Color{ 150, 160, 180, 255 }, night);
    building(r.x + r.width * 0.72f, ground - 140, 46, 140, night ? Color{ 50, 55, 80, 255 } : Color{ 150, 160, 180, 255 }, night);
    building(r.x + r.width * 0.84f, ground - 90, 40, 90, night ? Color{ 45, 50, 75, 255 } : Color{ 170, 175, 190, 255 }, night);
    // 台北 101：八節往上變窄的塔
    float cx = r.x + r.width * 0.52f;
    float y = ground - 50;
    DrawRectangle(static_cast<int>(cx - 26), static_cast<int>(y), 52, 50, tower);
    for (int i = 0; i < 8; i++)
    {
        float segH = (r.height - 130) / 10;   // 依畫面高度調整，避免塔頂被切掉
        if (segH > 22)
            segH = 22;
        Vector2 a = { cx - 18, y };
        Vector2 b = { cx + 18, y };
        Vector2 c = { cx + 22, y - segH };
        Vector2 d = { cx - 22, y - segH };
        DrawTriangle(a, b, c, tower);
        DrawTriangle(a, c, d, tower);
        if (night)
            DrawLine(static_cast<int>(d.x), static_cast<int>(d.y), static_cast<int>(c.x), static_cast<int>(c.y), Color{ 120, 255, 200, 255 });
        y -= segH;
    }
    DrawRectangle(static_cast<int>(cx - 10), static_cast<int>(y - 20), 20, 20, tower);
    DrawRectangle(static_cast<int>(cx - 2), static_cast<int>(y - 60), 4, 40, tower);
    DrawRectangle(static_cast<int>(r.x), static_cast<int>(ground), static_cast<int>(r.width), 30, Color{ 70, 75, 90, 255 });
}

void GuiApp::drawEnemy(Rectangle r)
{
    const Enemy& e = game.getEnemy();
    float ex = r.x + r.width - 110, ey = r.y + r.height - 30;
    float scale = 1.0f;
    Color body = Color{ 200, 60, 70, 255 };
    if (e.getRole() == "詐騙集團")
        body = Color{ 150, 80, 200, 255 };
    if (e.getRole() == "首腦")
    {
        body = Color{ 30, 30, 30, 255 };
        scale = 1.5f;
    }
    // 被打到時閃白
    if (shakeTimer > 0)
        body = WHITE;
    DrawCircle(static_cast<int>(ex), static_cast<int>(ey - 70 * scale), 14 * scale, Color{ 240, 200, 170, 255 });
    DrawRectangleRounded(Rectangle{ ex - 16 * scale, ey - 56 * scale, 32 * scale, 46 * scale }, 0.3f, 4, body);
    DrawRectangle(static_cast<int>(ex - 12 * scale), static_cast<int>(ey - 12 * scale), static_cast<int>(8 * scale), static_cast<int>(12 * scale), Color{ 30, 30, 40, 255 });
    DrawRectangle(static_cast<int>(ex + 4 * scale), static_cast<int>(ey - 12 * scale), static_cast<int>(8 * scale), static_cast<int>(12 * scale), Color{ 30, 30, 40, 255 });
    // 怒氣符號
    text("!!", ex + 18 * scale, ey - 100 * scale, 26, HP_RED);
}

void GuiApp::drawStats(Rectangle r)
{
    panelBox(r);
    const Player& p = game.getPlayer();
    text(p.getName() + "   Lv." + to_string(p.getLevel()), r.x + 18, r.y + 12, 24, COL_TEXT);
    string karma = "善惡 " + to_string(p.getKarma());
    text(karma, r.x + r.width - 18 - textWidth(karma, 20), r.y + 14, 20,
         p.getKarma() >= 0 ? ENERGY_GREEN : HP_RED);

    float w = r.width - 36;
    bar(r.x + 18, r.y + 46, w, 22, p.getHp(), p.getMaxHp(), HP_RED, "HP");
    bar(r.x + 18, r.y + 74, w, 22, p.getEnergy(), p.getMaxEnergy(), ENERGY_GREEN, "體力");
    bar(r.x + 18, r.y + 102, w * 0.5f, 22, p.getExp(), 100, EXP_BLUE, "經驗");
    text("力量 " + to_string(p.getPower()) + "   幸運 " + to_string(p.getLuck()),
         r.x + 30 + w * 0.5f, r.y + 104, 20, COL_SUBTEXT);
}

void GuiApp::drawLog(Rectangle r)
{
    panelBox(r);
    float size = 20;
    float lineH = 27;
    int maxLines = static_cast<int>((r.height - 20) / lineH);

    // 從最新的訊息往回找，直到填滿
    vector<string> lines;
    vector<bool> isNewest;
    for (int i = static_cast<int>(log.size()) - 1; i >= 0 && static_cast<int>(lines.size()) < maxLines; i--)
    {
        vector<string> w = wrap(log[i], size, r.width - 40);
        for (int j = static_cast<int>(w.size()) - 1; j >= 0 && static_cast<int>(lines.size()) < maxLines; j--)
        {
            lines.insert(lines.begin(), w[j]);
            isNewest.insert(isNewest.begin(), i >= static_cast<int>(log.size()) - 3);
        }
    }
    for (int i = 0; i < static_cast<int>(lines.size()); i++)
        text(lines[i], r.x + 20, r.y + 12 + i * lineH, size, isNewest[i] ? COL_TEXT : COL_SUBTEXT);
}

// =====================================================
// 右邊的操作面板
// =====================================================

void GuiApp::drawMainPanel(Rectangle r)
{
    const Location& here = game.getCurrentLocation();
    Color accent = locationColor(game.getCurrentLocationId());
    vector<string> desc = wrap(here.getDescription(), 20, r.width);
    for (int i = 0; i < static_cast<int>(desc.size()); i++)
        text(desc[i], r.x, r.y + i * 26, 20, COL_SUBTEXT);

    float top = r.y + 70;
    float bw = (r.width - 16) / 2;
    float bh = 52;
    float gap = 10;
    string labels[10] = {
        "移動到其他地點", "和人說話",
        "打工：" + here.getJobName() + "（$" + to_string(here.getJobPay()) + "／" + to_string(here.getJobHours()) + " 小時）",
        "逛商店", "背包", "四處探索（1 小時）", "睡覺到明天", "任務清單", "存檔", "回到標題畫面"
    };
    for (int i = 0; i < 10; i++)
    {
        Rectangle b = { r.x + (i % 2) * (bw + 16), top + (i / 2) * (bh + gap), bw, bh };
        if (!button(b, labels[i], true, accent))
            continue;
        switch (i)
        {
        case 0: panel = PANEL_TRAVEL; break;
        case 1: panel = PANEL_TALK; break;
        case 2: game.work(); afterAction(); break;
        case 3: panel = PANEL_SHOP; break;
        case 4: panel = PANEL_BAG; break;
        case 5: game.explore(); afterAction(); break;
        case 6: game.sleep(); afterAction(); break;
        case 7: panel = PANEL_QUESTS; break;
        case 8:
            try
            {
                game.save(storageSavePath());
                storageAfterSave();
                addLog("已存檔！下次可以從標題畫面「讀取存檔」繼續。");
            }
            catch (runtime_error& e)
            {
                addLog(string("存檔失敗：") + e.what());
            }
            break;
        case 9:
            screen = SCREEN_TITLE;
            notice = "";
            break;
        }
    }
}

static Rectangle listButton(Rectangle r, int index)
{
    return Rectangle{ r.x, r.y + 50 + index * 62.0f, r.width, 54 };
}

void GuiApp::drawTravelPanel(Rectangle r)
{
    text("要去哪裡？", r.x, r.y, 26, COL_TEXT);
    int row = 0;
    for (int i = 0; i < game.getLocationCount(); i++)
    {
        if (i == game.getCurrentLocationId())
            continue;
        if (button(listButton(r, row), game.getLocation(i).getName(), true, locationColor(i)))
        {
            travelDest = i;
            panel = PANEL_TRANSPORT;
        }
        row++;
    }
    if (button(listButton(r, row + 1), "返回", true, COL_SUBTEXT))
        panel = PANEL_MAIN;
}

void GuiApp::drawTransportPanel(Rectangle r)
{
    text("怎麼去" + game.getLocation(travelDest).getName() + "？", r.x, r.y, 26, COL_TEXT);
    const string names[3] = { "搭捷運", "騎 YouBike", "走路" };
    const Player& p = game.getPlayer();
    for (int m = 0; m < 3; m++)
    {
        TransportMode mode = static_cast<TransportMode>(m);
        int cost = game.getTravelCost(mode);
        int energy = game.getTravelEnergy(mode);
        string label = names[m] + "    $" + to_string(cost) + "  ·  " + to_string(game.getTravelHours(travelDest, mode))
                       + " 小時  ·  體力 -" + to_string(energy);
        bool ok = p.getMoney() >= cost && p.getEnergy() >= energy;
        if (button(listButton(r, m), label, ok, locationColor(travelDest)))
        {
            game.travel(travelDest, mode);
            panel = PANEL_MAIN;
            afterAction();
        }
    }
    if (button(listButton(r, 4), "返回", true, COL_SUBTEXT))
        panel = PANEL_TRAVEL;
}

void GuiApp::drawTalkPanel(Rectangle r)
{
    text("要和誰說話？（有 ! 的人有事找你）", r.x, r.y, 26, COL_TEXT);
    const Location& here = game.getCurrentLocation();
    for (int i = 0; i < here.getNPCCount(); i++)
    {
        string label = here.getNPC(i).getName() + "（" + here.getNPC(i).getRole() + "）";
        if (game.npcHasNews(i))
            label += "   !";
        if (button(listButton(r, i), label, true, locationColor(game.getCurrentLocationId())))
        {
            game.talk(i);
            panel = PANEL_MAIN;
            afterAction();
        }
    }
    if (button(listButton(r, here.getNPCCount() + 1), "返回", true, COL_SUBTEXT))
        panel = PANEL_MAIN;
}

void GuiApp::drawQuestOfferPanel(Rectangle r)
{
    const Quest& q = game.getPendingQuest();
    text("委託：" + q.getTitle(), r.x, r.y, 30, COL_GOLD);
    text("委託人：" + q.getGiverName(), r.x, r.y + 46, 22, COL_SUBTEXT);
    vector<string> lines = wrap(q.getDescription(), 24, r.width);
    for (int i = 0; i < static_cast<int>(lines.size()); i++)
        text(lines[i], r.x, r.y + 90 + i * 32, 24, COL_TEXT);
    text("報酬：$" + to_string(q.getRewardMoney()) + "、經驗 " + to_string(q.getRewardExp()),
         r.x, r.y + 160, 24, COL_GOLD);

    // 路線抉擇的警告（紅字）
    vector<string> warn = wrap(game.getPendingQuestWarning(), 20, r.width);
    for (int i = 0; i < static_cast<int>(warn.size()); i++)
        text(warn[i], r.x, r.y + 202 + i * 26, 20, HP_RED);

    float bw = (r.width - 16) / 2;
    if (button(Rectangle{ r.x, r.y + 280, bw, 60 }, "接受", true, ENERGY_GREEN))
    {
        game.answerPendingQuest(true);
        panel = PANEL_MAIN;
        afterAction();
    }
    if (button(Rectangle{ r.x + bw + 16, r.y + 280, bw, 60 }, "拒絕", true, HP_RED))
    {
        game.answerPendingQuest(false);
        panel = PANEL_MAIN;
        afterAction();
    }
}

void GuiApp::drawShopPanel(Rectangle r)
{
    text("商店（你有 $" + to_string(game.getPlayer().getMoney()) + "）", r.x, r.y, 26, COL_TEXT);
    const Location& here = game.getCurrentLocation();
    for (int i = 0; i < here.getShopItemCount(); i++)
    {
        const Item& item = game.getItem(here.getShopItemId(i));
        string label = item.getName() + "   $" + to_string(item.getPrice()) + "   " + item.getDescription();
        bool ok = game.getPlayer().getMoney() >= item.getPrice();
        if (button(listButton(r, i), label, ok, COL_GOLD))
        {
            game.buy(i);
            afterAction();
        }
    }
    if (button(listButton(r, here.getShopItemCount()), "返回", true, COL_SUBTEXT))
        panel = PANEL_MAIN;
}

void GuiApp::drawBagPanel(Rectangle r, bool inBattle)
{
    text(inBattle ? "要使用哪個道具？（會用掉這回合）" : "背包", r.x, r.y, 26, COL_TEXT);
    const Player& p = game.getPlayer();
    int row = 0;
    for (int i = 0; i < game.getItemCount() && row < 5; i++)
    {
        if (p.getItemCount(i) <= 0)
            continue;
        const Item& item = game.getItem(i);
        string label = item.getName() + " x" + to_string(p.getItemCount(i)) + "   " + item.getDescription();
        if (button(listButton(r, row), label, true, ENERGY_GREEN))
        {
            if (inBattle)
            {
                game.combatUseItem(i);
                panel = PANEL_COMBAT;
            }
            else
                game.useItem(i);
            afterAction();
        }
        row++;
    }
    if (row == 0)
        text("背包是空的。", r.x, r.y + 60, 22, COL_SUBTEXT);
    if (button(listButton(r, 5), "返回", true, COL_SUBTEXT))
        panel = inBattle ? PANEL_COMBAT : PANEL_MAIN;
}

void GuiApp::drawQuestsPanel(Rectangle r)
{
    text("任務清單（共 " + to_string(game.getQuestCount()) + " 個）", r.x, r.y, 26, COL_TEXT);
    if (button(Rectangle{ r.x + r.width - 140, r.y - 6, 140, 44 }, "返回", true, COL_SUBTEXT))
        panel = PANEL_MAIN;

    float y = r.y + 46;
    for (int i = 0; i < game.getQuestCount(); i++)
    {
        const Quest& q = game.getQuest(i);
        string tag = "[未接] ";
        Color c = COL_SUBTEXT;
        if (q.getStatus() == QUEST_DONE)
            tag = "[完成] ";
        else if (q.getStatus() == QUEST_ACTIVE)
        {
            tag = "[進行中] ";
            c = COL_GOLD;
        }
        text(tag + q.getTitle() + "（" + q.getGiverName() + "）", r.x, y, 21, c);
        // 第二行：說明或提示，太長就只顯示第一行
        vector<string> lines = wrap(game.getQuestHint(i), 17, r.width - 20);
        if (lines.size() > 0)
            text(lines[0], r.x + 20, y + 25, 17, q.getStatus() == QUEST_ACTIVE ? COL_TEXT : COL_SUBTEXT);
        y += 50;
    }
    text("※「可疑的包裹」和「百貨公司的詐騙案」只能二選一，一次遊戲最多完成 4 個任務。", r.x, y + 2, 16, COL_SUBTEXT);
}

void GuiApp::drawCombatPanel(Rectangle r)
{
    const Enemy& e = game.getEnemy();
    // 敵人血量變少了，就晃一下畫面
    if (e.getHp() < lastEnemyHp)
        shakeTimer = 0.25f;
    lastEnemyHp = e.getHp();

    bigText("戰鬥！", r.x, r.y - 6, 44, HP_RED);
    text("[" + e.getRole() + "] " + e.getName() + "   Lv." + to_string(e.getLevel()), r.x, r.y + 56, 26, COL_TEXT);
    bar(r.x, r.y + 96, r.width, 30, e.getHp(), e.getMaxHp(), HP_RED, "敵人 HP");
    vector<string> taunt = wrap(e.getTaunt(), 20, r.width);
    for (int i = 0; i < static_cast<int>(taunt.size()); i++)
        text(taunt[i], r.x, r.y + 140 + i * 26, 20, COL_SUBTEXT);

    const Player& p = game.getPlayer();
    bar(r.x, r.y + 200, r.width, 30, p.getHp(), p.getMaxHp(), ENERGY_GREEN, "你的 HP");

    float bw = (r.width - 32) / 3;
    if (button(Rectangle{ r.x, r.y + 270, bw, 70 }, "攻擊", true, HP_RED))
    {
        game.combatAttack();
        afterAction();
    }
    else if (button(Rectangle{ r.x + bw + 16, r.y + 270, bw, 70 }, "使用道具", true, ENERGY_GREEN))
        panel = PANEL_COMBAT_BAG;
    else if (button(Rectangle{ r.x + (bw + 16) * 2, r.y + 270, bw, 70 }, "逃跑", true, COL_SUBTEXT))
    {
        game.combatFlee();
        afterAction();
    }
}

// =====================================================
// 結局
// =====================================================

void GuiApp::drawEnding()
{
    drawSky(Rectangle{ 0, 0, WIDTH, HEIGHT }, 17);
    drawXinyi(Rectangle{ 760, 200, 520, 520 }, false);

    Rectangle box = { 80, 70, 760, 580 };
    panelBox(box);
    text("七天的冒險結束了", box.x + 40, box.y + 30, 24, COL_SUBTEXT);
    bigText("《" + game.getEndingTitle() + "》", box.x + 30, box.y + 70, 60, COL_GOLD);

    vector<string> lines = wrap(game.getEndingText(), 24, box.width - 80);
    for (int i = 0; i < static_cast<int>(lines.size()); i++)
        text(lines[i], box.x + 40, box.y + 170 + i * 34, 24, COL_TEXT);

    const Player& p = game.getPlayer();
    int done = 0;
    for (int i = 0; i < game.getQuestCount(); i++)
        if (game.getQuest(i).getStatus() == QUEST_DONE)
            done++;
    float y = box.y + 320;
    text("最終等級    Lv." + to_string(p.getLevel()), box.x + 40, y, 24, COL_TEXT);
    text("存款        $" + to_string(p.getMoney()), box.x + 40, y + 36, 24, COL_TEXT);
    text("善惡值      " + to_string(p.getKarma()), box.x + 40, y + 72, 24, COL_TEXT);
    text("完成任務    " + to_string(done) + " / " + to_string(game.getQuestCount()) + "（一輪最多 4 個）", box.x + 40, y + 108, 24, COL_TEXT);

    if (button(Rectangle{ box.x + 40, box.y + box.height - 86, 280, 60 }, "回到標題畫面", true, COL_GOLD))
    {
        screen = SCREEN_TITLE;
        notice = "";
    }
}
