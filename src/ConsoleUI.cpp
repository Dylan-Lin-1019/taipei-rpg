#include "ConsoleUI.h"
#include "Storage.h"
#include <iostream>
#include <cstdlib>
#include <stdexcept>
using namespace std;

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
// 網頁版：等玩家在網頁的輸入框按下 Enter，再把那一行文字放進 buf
EM_ASYNC_JS(int, webReadLine, (char* buf, int size), {
    const line = await Module.waitForLine();
    stringToUTF8(line, buf, size);
    return 1;
});
#endif

ConsoleUI::ConsoleUI(Game& g) : game(g), stopped(false) {}

// 讀一整行輸入；輸入結束（例如 Ctrl+D）時回傳 false
bool ConsoleUI::readLine(string& line)
{
    cout.flush();
#ifdef __EMSCRIPTEN__
    char buf[256];
    webReadLine(buf, 256);
    line = buf;
    return true;
#else
    if (!getline(cin, line))
        return false;
    return true;
#endif
}

// 讀一個介於 minValue 和 maxValue 之間的整數；輸入錯誤就重新問
int ConsoleUI::readInt(int minValue, int maxValue)
{
    while (true)
    {
#ifndef __EMSCRIPTEN__
        cout << "> ";   // 網頁版有自己的輸入框，不用印提示符號
#endif
        string line;
        if (!readLine(line))
        {
            stopped = true;
            return 0;   // 輸入結束，當作選 0
        }
        // 檢查是不是全部都是數字
        bool ok = (line.size() > 0 && line.size() < 6);
        for (int i = 0; i < static_cast<int>(line.size()); i++)
            if (line[i] < '0' || line[i] > '9')
                ok = false;
        if (ok)
        {
            int x = atoi(line.c_str());
            if (x >= minValue && x <= maxValue)
                return x;
        }
        cout << "請輸入 " << minValue << " ~ " << maxValue << " 之間的數字。" << endl;
    }
}

void ConsoleUI::printMessages()
{
    vector<string> msgs = game.takeMessages();
    for (int i = 0; i < static_cast<int>(msgs.size()); i++)
        cout << "  " << msgs[i] << endl;
}

void ConsoleUI::printStatus()
{
    const Player& p = game.getPlayer();
    cout << endl << "==================================================" << endl;
    cout << " 第 " << game.getDay() << "/" << Game::MAX_DAYS << " 天  "
         << game.getHour() << ":00   📍 " << game.getCurrentLocation().getName() << endl;
    cout << " " << p << "  幸運 " << p.getLuck() << endl;
    cout << " 💰 $" << p.getMoney() << "   體力 " << p.getEnergy() << "/" << p.getMaxEnergy()
         << "   經驗 " << p.getExp() << "/100" << endl;
    cout << "==================================================" << endl;
}

void ConsoleUI::run()
{
    cout << endl;
    cout << "  ╔══════════════════════════════╗" << endl;
    cout << "  ║     台 北 物 語  Taipei RPG    ║" << endl;
    cout << "  ╚══════════════════════════════╝" << endl;

    if (!titleMenu())
        return;

    while (!game.isOver() && !stopped)
    {
        if (game.inCombat())
            combatMenu();
        else
            mainMenu();
    }
    if (game.isOver())
        showEnding();
}

bool ConsoleUI::titleMenu()
{
    while (true)
    {
        cout << endl << "1. 新遊戲" << endl << "2. 讀取存檔" << endl << "0. 離開" << endl;
        int c = readInt(0, 2);
        if (c == 0)
            return false;
        if (c == 1)
        {
            cout << "請輸入你的名字：" << endl;
            string name;
            readLine(name);
            if (name == "")
                name = "無名氏";
            game.newGame(name);
            printMessages();
            return true;
        }
        try
        {
            game.load(storageSavePath());
            printMessages();
            return true;
        }
        catch (runtime_error& e)
        {
            cout << "讀檔失敗：" << e.what() << endl;
        }
    }
}

void ConsoleUI::mainMenu()
{
    printStatus();
    const Location& here = game.getCurrentLocation();
    cout << here.getDescription() << endl << endl;
    cout << "1. 移動到其他地點" << endl;
    cout << "2. 和人說話" << endl;
    cout << "3. 打工（" << here.getJobName() << "，$" << here.getJobPay() << "，"
         << here.getJobHours() << " 小時）" << endl;
    cout << "4. 逛商店" << endl;
    cout << "5. 背包" << endl;
    cout << "6. 四處探索（1 小時）" << endl;
    cout << "7. 睡覺到明天" << endl;
    cout << "8. 任務清單" << endl;
    cout << "9. 存檔" << endl;
    cout << "0. 離開遊戲" << endl;

    int c = readInt(0, 9);
    switch (c)
    {
    case 1: travelMenu(); break;
    case 2: talkMenu(); break;
    case 3: game.work(); break;
    case 4: shopMenu(); break;
    case 5: inventoryMenu(false); break;
    case 6: game.explore(); break;
    case 7: game.sleep(); break;
    case 8: questLog(); break;
    case 9:
        try
        {
            game.save(storageSavePath());
            storageAfterSave();
            cout << "  已存檔！" << endl;
        }
        catch (runtime_error& e)
        {
            cout << "  存檔失敗：" << e.what() << endl;
        }
        break;
    case 0:
        cout << "要先存檔嗎？ 1. 存檔後離開  2. 直接離開  0. 取消" << endl;
        c = readInt(0, 2);
        if (c == 0)
            return;
        if (c == 1)
        {
            try { game.save(storageSavePath()); storageAfterSave(); }
            catch (runtime_error& e) { cout << "存檔失敗：" << e.what() << endl; return; }
        }
        cout << "下次見！" << endl;
        stopped = true;
        return;
    }
    printMessages();
}

void ConsoleUI::travelMenu()
{
    cout << "要去哪裡？" << endl;
    for (int i = 0; i < game.getLocationCount(); i++)
    {
        if (i == game.getCurrentLocationId())
            continue;
        cout << i + 1 << ". " << game.getLocation(i).getName() << endl;
    }
    cout << "0. 取消" << endl;
    int dest = readInt(0, game.getLocationCount()) - 1;
    if (dest < 0 || dest == game.getCurrentLocationId())
        return;

    const string names[3] = { "捷運", "YouBike", "走路" };
    cout << "怎麼去？" << endl;
    for (int m = 0; m < 3; m++)
    {
        TransportMode mode = static_cast<TransportMode>(m);
        cout << m + 1 << ". " << names[m] << "（$" << game.getTravelCost(mode)
             << "，" << game.getTravelHours(dest, mode) << " 小時，體力 -"
             << game.getTravelEnergy(mode) << "）" << endl;
    }
    cout << "0. 取消" << endl;
    int m = readInt(0, 3);
    if (m == 0)
        return;
    game.travel(dest, static_cast<TransportMode>(m - 1));
}

void ConsoleUI::talkMenu()
{
    const Location& here = game.getCurrentLocation();
    cout << "要和誰說話？" << endl;
    for (int i = 0; i < here.getNPCCount(); i++)
    {
        cout << i + 1 << ". " << here.getNPC(i).getName() << "（" << here.getNPC(i).getRole() << "）";
        if (game.npcHasNews(i))
            cout << " (!)";
        cout << endl;
    }
    cout << "0. 取消" << endl;
    int c = readInt(0, here.getNPCCount());
    if (c == 0)
        return;
    game.talk(c - 1);
    printMessages();

    if (game.hasPendingQuest())
    {
        cout << "  " << game.getPendingQuest() << endl;
        if (game.getPendingQuestWarning() != "")
            cout << "  " << game.getPendingQuestWarning() << endl;
        cout << "要接下這個任務嗎？ 1. 接受  2. 拒絕" << endl;
        game.answerPendingQuest(readInt(1, 2) == 1);
    }
}

void ConsoleUI::shopMenu()
{
    const Location& here = game.getCurrentLocation();
    cout << "歡迎光臨！（你有 $" << game.getPlayer().getMoney() << "）" << endl;
    for (int i = 0; i < here.getShopItemCount(); i++)
        cout << i + 1 << ". " << game.getItem(here.getShopItemId(i)) << endl;
    cout << "0. 離開" << endl;
    int c = readInt(0, here.getShopItemCount());
    if (c > 0)
        game.buy(c - 1);
}

void ConsoleUI::inventoryMenu(bool inBattle)
{
    const Player& p = game.getPlayer();
    vector<int> owned;   // 玩家有的道具編號
    for (int i = 0; i < game.getItemCount(); i++)
        if (p.getItemCount(i) > 0)
            owned.push_back(i);

    if (owned.size() == 0)
    {
        cout << "  背包是空的。" << endl;
        return;
    }
    cout << "背包：" << endl;
    for (int i = 0; i < static_cast<int>(owned.size()); i++)
        cout << i + 1 << ". " << game.getItem(owned[i]) << " x" << p.getItemCount(owned[i]) << endl;
    cout << "要使用哪一個？（0 = 不用）" << endl;
    int c = readInt(0, owned.size());
    if (c == 0)
        return;
    if (inBattle)
        game.combatUseItem(owned[c - 1]);
    else
        game.useItem(owned[c - 1]);
}

void ConsoleUI::questLog()
{
    cout << "—— 任務清單（共 " << game.getQuestCount() << " 個）——" << endl;
    for (int i = 0; i < game.getQuestCount(); i++)
    {
        const Quest& q = game.getQuest(i);
        if (q.getStatus() == QUEST_DONE)
            cout << " [完成]   ";
        else if (q.getStatus() == QUEST_ACTIVE)
            cout << " [進行中] ";
        else
            cout << " [未接]   ";
        cout << q.getTitle() << "（委託人：" << q.getGiverName() << "）" << endl;
        cout << "          " << game.getQuestHint(i) << endl;
    }
    cout << "  ※ 「可疑的包裹」和「百貨公司的詐騙案」只能二選一，一次遊戲最多完成 4 個任務。" << endl;
}

void ConsoleUI::combatMenu()
{
    const Enemy& e = game.getEnemy();
    const Player& p = game.getPlayer();
    cout << endl << "------------------ 戰鬥 ------------------" << endl;
    cout << " " << e << endl;
    cout << " 你：HP " << p.getHp() << "/" << p.getMaxHp() << endl;
    cout << "1. 攻擊  2. 使用道具  3. 逃跑" << endl;
    int c = readInt(1, 3);
    if (stopped)
        return;
    if (c == 1)
        game.combatAttack();
    else if (c == 2)
        inventoryMenu(true);
    else
        game.combatFlee();
    printMessages();
}

void ConsoleUI::showEnding()
{
    printMessages();
    const Player& p = game.getPlayer();
    cout << endl << "==================== 結局 ====================" << endl;
    cout << "  《" << game.getEndingTitle() << "》" << endl;
    cout << "  " << game.getEndingText() << endl << endl;
    cout << "  最終等級 Lv." << p.getLevel() << "，存款 $" << p.getMoney()
         << "，善惡值 " << p.getKarma() << endl;
    int done = 0;
    for (int i = 0; i < game.getQuestCount(); i++)
        if (game.getQuest(i).getStatus() == QUEST_DONE)
            done++;
    cout << "  完成任務 " << done << "/" << game.getQuestCount() << "（一輪最多 4 個，另一條路線下次再玩）" << endl;
    cout << "==============================================" << endl;
}
