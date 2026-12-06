#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "Game.h"

// 文字介面：只負責「讀玩家輸入、印出畫面」，遊戲規則都在 Game 裡。
// 之後要做圖形介面（例如 SFML）時，只要另外寫一個 GUI 類別呼叫同一個 Game 就好。
class ConsoleUI
{
private:
    Game& game;
    bool stopped;   // 玩家選擇離開，或輸入已經結束（例如 Ctrl+D）

    bool readLine(string& line);
    int readInt(int minValue, int maxValue);
    void printMessages();
    void printStatus();

    bool titleMenu();          // 回傳 false 代表玩家選擇離開
    void mainMenu();
    void travelMenu();
    void talkMenu();
    void shopMenu();
    void inventoryMenu(bool inBattle);
    void questLog();
    void combatMenu();
    void showEnding();

public:
    ConsoleUI(Game& g);
    void run();
};

#endif
