// 台北物語 GUI 版的進入點。
// 遊戲規則跟終端機版共用 src/ 裡的類別，只有畫面換成 raylib。
#include <cstdlib>
#include <ctime>
#include "raylib.h"
#include "GuiApp.h"
#include "Storage.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
// 網頁版：瀏覽器會一直呼叫這個函式來畫下一幀
static void webFrame(void* app)
{
    static_cast<GuiApp*>(app)->frame();
}
#endif

int main()
{
    srand(time(nullptr));
    storageInit();

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(GuiApp::WIDTH, GuiApp::HEIGHT, "台北物語 Taipei RPG");
#ifndef __EMSCRIPTEN__
    // 讓程式不管從哪裡打開，都能找到 assets 資料夾
    ChangeDirectory(GetApplicationDirectory());
#endif
    SetTargetFPS(60);

    GuiApp* app = new GuiApp();
    app->loadAssets();

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg(webFrame, app, 0, 1);
#else
    while (!WindowShouldClose())
        app->frame();
    delete app;
    CloseWindow();
#endif
    return 0;
}
