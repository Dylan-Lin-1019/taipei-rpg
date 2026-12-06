#ifndef GUIAPP_H
#define GUIAPP_H

#include <string>
#include <vector>
#include "raylib.h"
#include "Game.h"
using namespace std;

// 圖形介面（使用 raylib）。
// 跟 ConsoleUI 一樣，只負責「畫畫面、接收滑鼠鍵盤」，遊戲規則全部交給 Game。
class GuiApp
{
public:
    static const int WIDTH = 1280;
    static const int HEIGHT = 720;

private:
    enum Screen { SCREEN_TITLE, SCREEN_NAME, SCREEN_PLAY, SCREEN_ENDING };
    enum Panel
    {
        PANEL_MAIN, PANEL_TRAVEL, PANEL_TRANSPORT, PANEL_TALK, PANEL_QUEST_OFFER,
        PANEL_SHOP, PANEL_BAG, PANEL_QUESTS, PANEL_COMBAT, PANEL_COMBAT_BAG
    };

    Game game;
    Font font;          // 一般文字
    Font bigFont;       // 大標題
    Screen screen;
    Panel panel;
    int travelDest;     // 移動時選好的目的地
    string nameInput;
    vector<string> log; // 下方訊息欄
    bool clickUsed;     // 這一幀的滑鼠點擊已經被某個按鈕用掉了
    bool clicked;       // 這一幀有沒有點擊
    bool lastTap;       // 上一幀是不是已經偵測到觸控板輕點
    float shakeTimer;   // 戰鬥時畫面晃動
    int lastEnemyHp;
    string notice;      // 標題畫面的提示（例如讀檔失敗）

    // ----- 小工具 -----
    void text(const string& s, float x, float y, float size, Color c);
    void bigText(const string& s, float x, float y, float size, Color c);
    float textWidth(const string& s, float size);
    vector<string> wrap(const string& s, float size, float maxWidth);
    bool button(Rectangle r, const string& label, bool enabled, Color accent);
    void bar(float x, float y, float w, float h, int value, int maxValue, Color c, const string& label);
    void panelBox(Rectangle r);
    Color locationColor(int loc);
    void pullMessages();
    void addLog(const string& s);
    void afterAction();

    // ----- 各個畫面 -----
    void drawTitle();
    void drawNameInput();
    void drawPlay();
    void drawEnding();

    void drawTopBar();
    void drawScene(Rectangle r);
    void drawSky(Rectangle r, int hour);
    void drawGongguan(Rectangle r, bool night);
    void drawXimen(Rectangle r, bool night);
    void drawXinyi(Rectangle r, bool night);
    void drawEnemy(Rectangle r);
    void drawStats(Rectangle r);
    void drawLog(Rectangle r);

    void drawMainPanel(Rectangle r);
    void drawTravelPanel(Rectangle r);
    void drawTransportPanel(Rectangle r);
    void drawTalkPanel(Rectangle r);
    void drawQuestOfferPanel(Rectangle r);
    void drawShopPanel(Rectangle r);
    void drawBagPanel(Rectangle r, bool inBattle);
    void drawQuestsPanel(Rectangle r);
    void drawCombatPanel(Rectangle r);

public:
    GuiApp();
    ~GuiApp();
    void loadAssets();
    void frame();      // 更新並畫出一幀
};

#endif
