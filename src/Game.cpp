#include "Game.h"
#include <cstdlib>
#include <fstream>
#include <stdexcept>

// =====================================================
// 建構 / 解構 / 世界設定
// =====================================================

Game::Game()
    : player(nullptr), currentLoc(HOME_LOCATION), day(1), hour(START_HOUR), over(false),
      enemy(nullptr), enemyQuestId(-1), pendingQuestId(-1)
{
    setupWorld();
}

Game::~Game()
{
    delete player;
    delete enemy;
    for (int i = 0; i < static_cast<int>(items.size()); i++)
        delete items[i];
}

void Game::setupWorld()
{
    // ---------- 道具（編號 = 在 items 裡的位置）----------
    items.push_back(new Food(0, "便當", 80, 40));
    items.push_back(new Drink(1, "珍珠奶茶", 60, 30));
    items.push_back(new Food(2, "雞排", 90, 50));
    items.push_back(new Drink(3, "提神飲料", 100, 50));
    items.push_back(new Equipment(4, "棒球棍", 600, 4, 0));
    items.push_back(new Equipment(5, "幸運御守", 800, 0, 4));
    items.push_back(new Food(6, "高級牛排", 400, 150));
    items.push_back(new Equipment(7, "名牌西裝", 2000, 3, 3));

    // ---------- 地點 ----------
    Location gongguan(0, "公館",
        "台大與師大商圈旁的學生區，水源市場的小吃香氣四溢。你的租屋處就在這裡。", 10);
    gongguan.addNPC(NPC("阿哲", "台大學長", "「期末考快到了，我的筆記還沒送出去……」"));
    gongguan.addNPC(NPC("小雯", "學妹", "「聽說信義區最近詐騙很多，學長要小心喔！」"));
    gongguan.addShopItem(0);
    gongguan.addShopItem(1);
    gongguan.setJob("當家教", 350, 3, 20);

    Location ximen(1, "西門町",
        "人潮洶湧的徒步區，潮牌、電影院與街頭藝人。入夜後的巷弄不太平靜。", 40);
    ximen.addNPC(NPC("小美", "雞排攤老闆娘", "「要來一塊雞排嗎？剛炸好的喔！」"));
    ximen.addNPC(NPC("阿龍", "神秘男子", "「年輕人，想不想賺點快錢？」"));
    ximen.addNPC(NPC("阿光", "街頭藝人", "「晚上的巷子很亂，有把球棒防身比較安心。」"));
    ximen.addShopItem(2);
    ximen.addShopItem(3);
    ximen.addShopItem(4);
    ximen.addShopItem(5);
    ximen.setJob("發傳單", 250, 2, 20);

    Location xinyi(2, "信義區",
        "台北 101 與百貨公司林立的商業中心，光鮮亮麗的背後也藏著金錢遊戲。", 25);
    xinyi.addNPC(NPC("王經理", "百貨公司經理", "「最近有詐騙集團盯上我們的客人，真頭痛。」"));
    xinyi.addNPC(NPC("老K", "西裝男", "「在這裡，只有錢會說話。」"));
    xinyi.addShopItem(6);
    xinyi.addShopItem(7);
    xinyi.addShopItem(3);
    xinyi.setJob("百貨公司打工", 500, 4, 30);

    locations.push_back(gongguan);
    locations.push_back(ximen);
    locations.push_back(xinyi);

    // ---------- 任務 ----------
    // Quest(id, 標題, 說明, 委託人, 類型, 目標地點, 目標NPC, 目標敵人, 錢, 經驗, 善惡, 前置, 互斥)
    quests.push_back(Quest(0, "學長的筆記", "把期末考筆記送到西門町給小美（她是阿哲的表姊）。",
        "阿哲", QUEST_DELIVER, 1, "小美", ENEMY_THUG, 200, 40, 1, -1, -1));
    quests.push_back(Quest(1, "雞排攤的麻煩", "在西門町四處探索，趕走騷擾雞排攤的混混。",
        "小美", QUEST_DEFEAT, 1, "", ENEMY_THUG, 500, 60, 1, 0, -1));
    quests.push_back(Quest(2, "可疑的包裹", "把一個不能打開的包裹送去信義區給老K，別問裡面是什麼。",
        "阿龍", QUEST_DELIVER, 2, "老K", ENEMY_THUG, 1500, 40, -2, -1, 3));
    quests.push_back(Quest(3, "百貨公司的詐騙案", "在信義區四處探索，揪出詐騙車手。",
        "王經理", QUEST_DEFEAT, 2, "", ENEMY_SCAMMER, 1000, 80, 1, -1, 2));
    quests.push_back(Quest(4, "黑狐的真面目", "車手供出了首腦「黑狐」。在信義區找到他並打倒他！",
        "王經理", QUEST_DEFEAT, 2, "", ENEMY_BOSS, 3000, 200, 2, 3, -1));
    quests.push_back(Quest(5, "老K的生意", "把一袋現金送回西門町給阿龍。",
        "老K", QUEST_DELIVER, 1, "阿龍", ENEMY_THUG, 3000, 60, -3, 2, -1));
}

void Game::clearRuntimeState()
{
    delete enemy;
    enemy = nullptr;
    enemyQuestId = -1;
    pendingQuestId = -1;
    messages.clear();
    over = false;
}

void Game::newGame(string playerName)
{
    clearRuntimeState();
    delete player;
    player = new Player(playerName, items.size());
    player->addItem(0, 2);   // 開局送兩個便當
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
        quests[i].setStatus(QUEST_NOT_TAKEN);
    currentLoc = HOME_LOCATION;
    day = 1;
    hour = START_HOUR;

    say("歡迎來到台北，" + playerName + "！");
    say("你只有 " + to_string(MAX_DAYS) + " 天的時間。賺錢、幫助別人，或是走上歪路——結局由你決定。");
}

// =====================================================
// 小工具
// =====================================================

void Game::say(string msg) { messages.push_back(msg); }

vector<string> Game::takeMessages()
{
    vector<string> out = messages;
    messages.clear();
    return out;
}

void Game::advanceTime(int hours)
{
    hour += hours;
    if (hour >= END_HOUR)
    {
        say("已經半夜了，你累得在路邊睡著……（隔天體力只恢復一半）");
        sleepUntilMorning(50, 50);
    }
}

void Game::sleepUntilMorning(int hpPercent, int energyPercent)
{
    day++;
    hour = START_HOUR;
    player->heal(player->getMaxHp() * hpPercent / 100);
    player->changeEnergy(player->getMaxEnergy() * energyPercent / 100);
    checkDayLimit();
    if (!over)
        say("—— 第 " + to_string(day) + " 天早上 8:00 ——");
}

void Game::checkDayLimit()
{
    if (day > MAX_DAYS)
    {
        over = true;
        day = MAX_DAYS;
        hour = END_HOUR;
        say("七天過去了……");
    }
}

int Game::distance(int from, int to) const
{
    if (from == to)
        return 0;
    // 公館(0) 到 信義區(2) 比較遠
    if ((from == 0 && to == 2) || (from == 2 && to == 0))
        return 2;
    return 1;
}

bool Game::isQuestAvailable(int questId) const
{
    const Quest& q = quests[questId];
    if (q.getStatus() != QUEST_NOT_TAKEN)
        return false;
    if (q.getPrerequisite() >= 0 && quests[q.getPrerequisite()].getStatus() != QUEST_DONE)
        return false;
    if (q.getExclusiveWith() >= 0 && quests[q.getExclusiveWith()].getStatus() != QUEST_NOT_TAKEN)
        return false;
    return true;
}

void Game::completeQuest(int questId)
{
    Quest& q = quests[questId];
    q.setStatus(QUEST_DONE);
    *player += q.getRewardMoney();   // 使用多載的 +=
    player->changeKarma(q.getKarmaChange());
    say("★ 任務完成：「" + q.getTitle() + "」！獲得 $" + to_string(q.getRewardMoney())
        + " 與 " + to_string(q.getRewardExp()) + " 經驗。");
    if (q.getKarmaChange() > 0)
        say("你覺得自己做了一件好事。");
    else if (q.getKarmaChange() < 0)
        say("錢是賺到了，但心裡有點不安……");
    if (player->gainExp(q.getRewardExp()))
        say("▲ 升級了！現在是 Lv." + to_string(player->getLevel()) + "。");
}

// =====================================================
// 查詢
// =====================================================

bool Game::hasStarted() const { return player != nullptr; }
bool Game::isOver() const { return over; }
const Player& Game::getPlayer() const { return *player; }
int Game::getDay() const { return day; }
int Game::getHour() const { return hour; }
int Game::getCurrentLocationId() const { return currentLoc; }
const Location& Game::getCurrentLocation() const { return locations[currentLoc]; }
int Game::getLocationCount() const { return locations.size(); }
const Location& Game::getLocation(int id) const { return locations[id]; }
int Game::getItemCount() const { return items.size(); }
const Item& Game::getItem(int id) const { return *items[id]; }
int Game::getQuestCount() const { return quests.size(); }
const Quest& Game::getQuest(int id) const { return quests[id]; }

int Game::getTravelHours(int dest, TransportMode mode) const
{
    int d = distance(currentLoc, dest);
    if (mode == TRANSPORT_MRT)
        return d;
    if (mode == TRANSPORT_BIKE)
        return d + 1;
    return d * 2 + 1;
}

bool Game::npcHasNews(int npcIndex) const
{
    const Location& here = locations[currentLoc];
    if (npcIndex < 0 || npcIndex >= here.getNPCCount())
        return false;
    string name = here.getNPC(npcIndex).getName();
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
    {
        const Quest& q = quests[i];
        if (q.getStatus() == QUEST_ACTIVE && q.getType() == QUEST_DELIVER
            && q.getTargetLocation() == currentLoc && q.getTargetNpcName() == name)
            return true;
        if (q.getGiverName() == name && isQuestAvailable(i))
            return true;
    }
    return false;
}

string Game::getQuestHint(int questId) const
{
    const Quest& q = quests[questId];
    if (q.getStatus() == QUEST_DONE)
        return "已完成";
    if (q.getStatus() == QUEST_ACTIVE)
        return q.getDescription();

    // 還沒接：先檢查是不是因為選了另一條路而接不到
    int ex = q.getExclusiveWith();
    if (ex >= 0 && quests[ex].getStatus() != QUEST_NOT_TAKEN)
        return "已錯過：你選擇了「" + quests[ex].getTitle() + "」，這條路線接不到這個任務。";
    int pre = q.getPrerequisite();
    if (pre >= 0 && quests[pre].getStatus() != QUEST_DONE)
        return "尚未解鎖：要先完成「" + quests[pre].getTitle() + "」。";

    // 可以接了：找出委託人在哪裡
    for (int i = 0; i < static_cast<int>(locations.size()); i++)
        for (int j = 0; j < locations[i].getNPCCount(); j++)
            if (locations[i].getNPC(j).getName() == q.getGiverName())
                return "可以接：去" + locations[i].getName() + "找" + q.getGiverName() + "。";
    return "可以接：去找" + q.getGiverName() + "。";
}

int Game::getTravelCost(TransportMode mode) const
{
    if (mode == TRANSPORT_MRT)
        return 30;
    if (mode == TRANSPORT_BIKE)
        return 10;
    return 0;
}

int Game::getTravelEnergy(TransportMode mode) const
{
    if (mode == TRANSPORT_MRT)
        return 5;
    if (mode == TRANSPORT_BIKE)
        return 15;
    return 25;
}

// =====================================================
// 玩家動作
// =====================================================

bool Game::travel(int dest, TransportMode mode)
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return false;
    }
    if (dest < 0 || dest >= static_cast<int>(locations.size()) || dest == currentLoc)
    {
        say("你已經在這裡了。");
        return false;
    }
    int cost = getTravelCost(mode);
    int energy = getTravelEnergy(mode);
    int hours = getTravelHours(dest, mode);
    if (player->getMoney() < cost)
    {
        say("錢不夠，搭不了車。");
        return false;
    }
    if (player->getEnergy() < energy)
    {
        say("你太累了，走不動。先吃點東西或休息吧。");
        return false;
    }

    player->changeMoney(-cost);
    player->changeEnergy(-energy);
    currentLoc = dest;

    if (mode == TRANSPORT_MRT)
        say("你搭捷運來到了" + locations[dest].getName() + "。（花了 " + to_string(hours) + " 小時）");
    else if (mode == TRANSPORT_BIKE)
        say("你騎 YouBike 來到了" + locations[dest].getName() + "。（花了 " + to_string(hours) + " 小時）");
    else
        say("你一路走到了" + locations[dest].getName() + "。（花了 " + to_string(hours) + " 小時）");

    // 晚上不搭捷運，在路上可能遇到混混
    bool nightOnStreet = (hour >= 20 && mode != TRANSPORT_MRT);
    advanceTime(hours);
    if (!over && nightOnStreet && rand() % 100 < locations[dest].getDanger() + 20)
    {
        say("夜路上，一個人影擋住了你的去路……");
        startCombat(createEnemy(ENEMY_THUG), -1);
    }
    return true;
}

void Game::talk(int npcIndex)
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return;
    }
    const Location& here = locations[currentLoc];
    if (npcIndex < 0 || npcIndex >= here.getNPCCount())
        return;
    const NPC& npc = here.getNPC(npcIndex);

    // 1. 有沒有進行中的「送東西」任務是要交給這個人的？
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
    {
        const Quest& q = quests[i];
        if (q.getStatus() == QUEST_ACTIVE && q.getType() == QUEST_DELIVER
            && q.getTargetLocation() == currentLoc && q.getTargetNpcName() == npc.getName())
        {
            say(npc.getName() + "：「謝啦，東西我收到了。」");
            completeQuest(i);
            return;
        }
    }

    // 2. 這個人有沒有任務可以給玩家？
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
    {
        if (quests[i].getGiverName() == npc.getName() && isQuestAvailable(i))
        {
            pendingQuestId = i;
            say(npc.getName() + "（" + npc.getRole() + "）：「可以拜託你一件事嗎？」");
            return;
        }
    }

    // 3. 因為玩家選了另一條路線，這個人不再信任玩家
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
    {
        int ex = quests[i].getExclusiveWith();
        if (quests[i].getGiverName() == npc.getName() && quests[i].getStatus() == QUEST_NOT_TAKEN
            && ex >= 0 && quests[ex].getStatus() != QUEST_NOT_TAKEN)
        {
            say(npc.getName() + "：「聽說你接了『" + quests[ex].getTitle() + "』？抱歉，我的事不能交給你。」");
            return;
        }
    }

    // 4. 普通聊天
    say(npc.getName() + "（" + npc.getRole() + "）：" + npc.getGreeting());
}

bool Game::hasPendingQuest() const { return pendingQuestId >= 0; }
const Quest& Game::getPendingQuest() const { return quests[pendingQuestId]; }

string Game::getPendingQuestWarning() const
{
    if (pendingQuestId < 0)
        return "";
    int ex = quests[pendingQuestId].getExclusiveWith();
    if (ex < 0)
        return "";
    return "【路線抉擇】接下這個任務後，就再也不能接「" + quests[ex].getTitle()
           + "」（委託人：" + quests[ex].getGiverName() + "），結局也會不同。";
}

void Game::answerPendingQuest(bool accept)
{
    if (pendingQuestId < 0)
        return;
    if (accept)
    {
        quests[pendingQuestId].setStatus(QUEST_ACTIVE);
        say("你接下了任務「" + quests[pendingQuestId].getTitle() + "」。");
    }
    else
        say("你婉拒了。之後改變心意可以再來找對方。");
    pendingQuestId = -1;
}

void Game::work()
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return;
    }
    const Location& here = locations[currentLoc];
    if (here.getJobName() == "")
    {
        say("這裡沒有工作可以做。");
        return;
    }
    if (hour + here.getJobHours() > END_HOUR)
    {
        say("太晚了，已經沒有人在徵人了。");
        return;
    }
    if (player->getEnergy() < here.getJobEnergy())
    {
        say("你太累了，沒辦法工作。");
        return;
    }
    player->changeEnergy(-here.getJobEnergy());
    *player += here.getJobPay();
    say("你" + here.getJobName() + "了 " + to_string(here.getJobHours()) + " 小時，賺到 $"
        + to_string(here.getJobPay()) + "。");
    if (player->gainExp(10))
        say("▲ 升級了！現在是 Lv." + to_string(player->getLevel()) + "。");
    advanceTime(here.getJobHours());
}

void Game::buy(int shopIndex)
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return;
    }
    const Location& here = locations[currentLoc];
    if (shopIndex < 0 || shopIndex >= here.getShopItemCount())
        return;
    const Item& item = *items[here.getShopItemId(shopIndex)];
    if (player->getMoney() < item.getPrice())
    {
        say("錢不夠買" + item.getName() + "。");
        return;
    }
    player->changeMoney(-item.getPrice());
    player->addItem(item.getId(), 1);
    say("你買了" + item.getName() + "。");
}

void Game::useItem(int itemId)
{
    if (itemId < 0 || itemId >= static_cast<int>(items.size()) || !player->removeItem(itemId))
    {
        say("你沒有這個道具。");
        return;
    }
    say(items[itemId]->use(*player));   // 多型：依道具種類呼叫不同的 use()
}

void Game::explore()
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return;
    }
    if (player->getEnergy() < 5)
    {
        say("你太累了，沒力氣到處走。");
        return;
    }
    player->changeEnergy(-5);

    // 如果這裡有進行中的「打倒敵人」任務，就會遇到目標
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
    {
        const Quest& q = quests[i];
        if (q.getStatus() == QUEST_ACTIVE && q.getType() == QUEST_DEFEAT
            && q.getTargetLocation() == currentLoc)
        {
            say("你在附近打聽消息，終於找到了任務目標！");
            advanceTime(1);
            if (!over)
                startCombat(createEnemy(q.getTargetEnemy()), i);
            return;
        }
    }

    int danger = locations[currentLoc].getDanger();
    if (hour >= 20)
        danger += 20;
    int roll = rand() % 100;
    advanceTime(1);
    if (over)
        return;

    if (roll < danger)
    {
        say("你逛進一條小巷，被人盯上了！");
        startCombat(createEnemy(ENEMY_THUG), -1);
    }
    else if (roll < danger + 15 + player->getLuck())
    {
        int found = 20 + rand() % 80;
        *player += found;
        say("你在路邊撿到了 $" + to_string(found) + "！今天運氣不錯。");
    }
    else
        say("你在" + locations[currentLoc].getName() + "逛了一小時，沒什麼特別的事。");
}

void Game::sleep()
{
    if (inCombat())
    {
        say("戰鬥中不能這樣做！");
        return;
    }
    if (currentLoc == HOME_LOCATION)
    {
        say("你回到公館的租屋處，好好睡了一覺。");
        sleepUntilMorning(100, 100);
    }
    else if (player->getMoney() >= 200)
    {
        player->changeMoney(-200);
        say("你花 $200 住了一晚旅館。");
        sleepUntilMorning(100, 100);
    }
    else
    {
        say("你沒錢住旅館，只好在網咖的椅子上睡一晚……");
        sleepUntilMorning(50, 60);
    }
}

// =====================================================
// 戰鬥
// =====================================================

Enemy* Game::createEnemy(EnemyKind kind)
{
    if (kind == ENEMY_SCAMMER)
        return new Scammer(player->getLevel());
    if (kind == ENEMY_BOSS)
        return new ScamBoss();
    return new Thug(player->getLevel());
}

void Game::startCombat(Enemy* e, int questId)
{
    delete enemy;
    enemy = e;
    enemyQuestId = questId;
    say("【遭遇】" + enemy->getName() + " 出現了！" + enemy->getTaunt());
}

void Game::endCombat()
{
    delete enemy;
    enemy = nullptr;
    enemyQuestId = -1;
}

bool Game::inCombat() const { return enemy != nullptr; }
const Enemy& Game::getEnemy() const { return *enemy; }

void Game::enemyTurn()
{
    say(enemy->attack(*player));   // 多型：不同敵人有不同攻擊方式
    if (!player->isAlive())
        loseCombat();
}

void Game::combatAttack()
{
    if (!inCombat())
        return;
    int dmg = player->getPower() + rand() % (player->getLuck() + 1);
    if (rand() % 100 < player->getLuck() * 2)
    {
        dmg *= 2;
        say("會心一擊！");
    }
    enemy->takeDamage(dmg);
    say("你對 " + enemy->getName() + " 造成 " + to_string(dmg) + " 點傷害。");
    if (!enemy->isAlive())
        winCombat();
    else
        enemyTurn();
}

void Game::combatUseItem(int itemId)
{
    if (!inCombat())
        return;
    if (player->getItemCount(itemId) <= 0)
    {
        say("你沒有這個道具。");
        return;
    }
    useItem(itemId);
    enemyTurn();
}

void Game::combatFlee()
{
    if (!inCombat())
        return;
    if (enemyQuestId >= 0 && quests[enemyQuestId].getTargetEnemy() == ENEMY_BOSS)
    {
        // 首腦戰也可以逃，只是機率比較低
        if (rand() % 100 < 30)
        {
            say("你趁黑狐不注意，逃出了大樓！");
            endCombat();
            return;
        }
    }
    else if (rand() % 100 < 50 + player->getLuck() * 3)
    {
        say("你成功逃跑了！");
        endCombat();
        return;
    }
    say("逃跑失敗！");
    enemyTurn();
}

void Game::winCombat()
{
    say("你打倒了 " + enemy->getName() + "！獲得 $" + to_string(enemy->getRewardMoney())
        + " 與 " + to_string(enemy->getRewardExp()) + " 經驗。");
    *player += enemy->getRewardMoney();
    if (player->gainExp(enemy->getRewardExp()))
        say("▲ 升級了！現在是 Lv." + to_string(player->getLevel()) + "。");
    int questId = enemyQuestId;
    endCombat();
    if (questId >= 0)
        completeQuest(questId);
}

void Game::loseCombat()
{
    endCombat();
    int lost = player->getMoney() / 2;
    player->changeMoney(-lost);
    say("你被打倒了……醒來時已經躺在台大醫院，錢包少了 $" + to_string(lost) + "。");
    currentLoc = HOME_LOCATION;
    player->heal(1);   // 先讓 HP 不是 0，下面再回復
    sleepUntilMorning(50, 50);
}

// =====================================================
// 結局
// =====================================================

string Game::getEndingTitle() const
{
    int karma = player->getKarma();
    int money = player->getMoney();
    if (quests[4].getStatus() == QUEST_DONE && karma >= 2)
        return "台北英雄";
    if (karma <= -3)
        return money >= 3000 ? "地下大亨" : "迷途浪子";
    if (money >= 6000)
        return "信義區新貴";
    return "平凡的台北生活";
}

string Game::getEndingText() const
{
    string title = getEndingTitle();
    if (title == "台北英雄")
        return "你打倒了詐騙集團首腦黑狐，新聞報導了你的事蹟。台北的街頭因為你而更安全了。";
    if (title == "地下大亨")
        return "你和阿龍、老K的生意越做越大。錢是賺到了，但你再也回不去從前的生活。";
    if (title == "迷途浪子")
        return "你走上了歪路，卻也沒賺到什麼錢。夜深人靜時，你常常想起公館的那間小套房。";
    if (title == "信義區新貴")
        return "你靠著努力打工與聰明理財，存下一大筆錢，在信義區找到了好工作。";
    return "七天過得很快。你沒有成為英雄，也沒有變成壞人，只是又多認識了台北一點。";
}

// =====================================================
// 存檔 / 讀檔（檔案 I/O）
// =====================================================

void Game::save(string filename) const
{
    if (player == nullptr)
        throw runtime_error("還沒有開始遊戲，無法存檔。");
    if (inCombat())
        throw runtime_error("戰鬥中不能存檔！");

    ofstream out(filename);
    if (!out)
        throw runtime_error("無法開啟存檔檔案：" + filename);

    out << "TAIPEI_RPG_SAVE_V1\n";
    out << day << " " << hour << " " << currentLoc << "\n";
    player->save(out);
    out << quests.size();
    for (int i = 0; i < static_cast<int>(quests.size()); i++)
        out << " " << static_cast<int>(quests[i].getStatus());
    out << "\n";
    out.close();
}

void Game::load(string filename)
{
    ifstream in(filename);
    if (!in)
        throw runtime_error("找不到存檔：" + filename);

    string header;
    getline(in, header);
    if (header != "TAIPEI_RPG_SAVE_V1")
        throw runtime_error("存檔格式不正確。");

    int d = 0, h = 0, loc = 0;
    in >> d >> h >> loc;
    in.ignore(1000, '\n');

    Player* p = new Player("", items.size());
    p->load(in);

    int qn = 0;
    in >> qn;
    vector<int> status(qn, 0);
    for (int i = 0; i < qn; i++)
        in >> status[i];

    if (!in || qn != static_cast<int>(quests.size())
        || loc < 0 || loc >= static_cast<int>(locations.size()))
    {
        delete p;
        throw runtime_error("存檔內容損壞。");
    }

    // 全部讀成功才真正套用
    clearRuntimeState();
    delete player;
    player = p;
    day = d;
    hour = h;
    currentLoc = loc;
    for (int i = 0; i < qn; i++)
        quests[i].setStatus(static_cast<QuestStatus>(status[i]));
    say("讀檔成功！歡迎回來，" + player->getName() + "。");
}
