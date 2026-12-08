#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include "Player.h"
#include "Enemy.h"
#include "Item.h"
#include "Location.h"
#include "Quest.h"
using namespace std;

enum TransportMode { TRANSPORT_MRT, TRANSPORT_BIKE, TRANSPORT_WALK };

// Game 只負責「遊戲規則與狀態」，完全不使用 cin / cout。
// 每個動作做完後，把要給玩家看的文字放進 messages，
// 由介面（現在是 ConsoleUI，之後可以換成 SFML 圖形介面）取出來顯示。
class Game
{
public:
    static const int MAX_DAYS = 7;
    static const int START_HOUR = 8;
    static const int END_HOUR = 24;
    static const int HOME_LOCATION = 0;   // 公館的租屋處

private:
    Player* player;
    vector<Location> locations;
    vector<Item*> items;        // 道具圖鑑，Game 負責 new / delete
    vector<Quest> quests;

    int currentLoc;
    int day;
    int hour;
    bool over;

    Enemy* enemy;               // 目前戰鬥中的敵人（沒有戰鬥時是 nullptr）
    int enemyQuestId;           // 這場戰鬥屬於哪個任務（-1 = 不是任務）
    int pendingQuestId;         // NPC 正在提出、等玩家回覆的任務

    vector<string> messages;

    // 不允許複製 Game（裡面有用 new 配置的指標）
    Game(const Game&);
    Game& operator=(const Game&);

    void setupWorld();
    void clearRuntimeState();
    void say(string msg);
    void advanceTime(int hours);
    void sleepUntilMorning(int hpPercent, int energyPercent);
    void checkDayLimit();
    Enemy* createEnemy(EnemyKind kind);
    void startCombat(Enemy* e, int questId);
    void endCombat();
    void winCombat();
    void loseCombat();
    void enemyTurn();
    void completeQuest(int questId);
    bool isQuestAvailable(int questId) const;
    int distance(int from, int to) const;

public:
    Game();
    ~Game();

    // ----- 開始 / 結束 -----
    void newGame(string playerName);
    bool hasStarted() const;
    bool isOver() const;
    string getEndingTitle() const;
    string getEndingText() const;

    // ----- 查詢狀態（介面用來畫畫面）-----
    const Player& getPlayer() const;
    int getDay() const;
    int getHour() const;
    int getCurrentLocationId() const;
    const Location& getCurrentLocation() const;
    int getLocationCount() const;
    const Location& getLocation(int id) const;
    int getItemCount() const;
    const Item& getItem(int id) const;
    int getQuestCount() const;
    const Quest& getQuest(int id) const;
    int getTravelHours(int dest, TransportMode mode) const;
    // 這個 NPC 有沒有任務要給你，或是你有東西要交給他（介面可以加上提示符號）
    bool npcHasNews(int npcIndex) const;
    // 還沒接的任務要怎麼接到（例如「去西門町找阿龍」或「先完成某任務」）
    string getQuestHint(int questId) const;
    int getTravelCost(TransportMode mode) const;
    int getTravelEnergy(TransportMode mode) const;

    // 取出並清空待顯示的訊息
    vector<string> takeMessages();

    // ----- 玩家動作 -----
    bool travel(int dest, TransportMode mode);
    void talk(int npcIndex);
    bool hasPendingQuest() const;
    const Quest& getPendingQuest() const;
    // 這個任務是路線分歧點嗎？是的話回傳警告文字，不是就回傳空字串
    string getPendingQuestWarning() const;
    void answerPendingQuest(bool accept);
    void work();
    void buy(int shopIndex);
    void useItem(int itemId);
    void explore();
    void sleep();

    // ----- 戰鬥 -----
    bool inCombat() const;
    const Enemy& getEnemy() const;
    void combatAttack();
    void combatUseItem(int itemId);
    void combatFlee();

    // ----- 存檔 / 讀檔（失敗時丟出 runtime_error）-----
    void save(string filename) const;
    void load(string filename);
};

#endif
