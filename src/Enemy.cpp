#include "Enemy.h"
#include "Player.h"
#include <cstdlib>

Enemy::Enemy(string n, int lv, int h, int pw, int lu, int rm, int re)
    : Character(n, lv, h, pw, lu), rewardMoney(rm), rewardExp(re), turnCount(0)
{
}

Enemy::~Enemy() {}

int Enemy::getRewardMoney() const { return rewardMoney; }
int Enemy::getRewardExp() const { return rewardExp; }

string Enemy::attack(Player& p)
{
    turnCount++;
    int dmg = power + rand() % (luck + 1);
    p.takeDamage(dmg);
    return name + " 攻擊你，造成 " + to_string(dmg) + " 點傷害！";
}

// ---------- Thug ----------
Thug::Thug(int lv)
    : Enemy("街頭混混", lv, 30 + lv * 10, 4 + lv * 2, 3, 100 + lv * 30, 30 + lv * 10)
{
}
string Thug::getRole() const { return "混混"; }
string Thug::getTaunt() const { return "「喂！看什麼看？把錢交出來！」"; }

// ---------- Scammer ----------
Scammer::Scammer(int lv)
    : Enemy("詐騙車手", lv, 50 + lv * 10, 6 + lv * 2, 6, 400, 60)
{
}
string Scammer::getRole() const { return "詐騙集團"; }
string Scammer::getTaunt() const { return "「您好，這裡是銀行客服，您的帳戶有異常喔～」"; }

string Scammer::attack(Player& p)
{
    turnCount++;
    if (rand() % 3 == 0 && p.getMoney() > 0)
    {
        int stolen = 50 + rand() % 100;
        if (stolen > p.getMoney())
            stolen = p.getMoney();
        p.changeMoney(-stolen);
        return name + " 趁亂騙走了你 $" + to_string(stolen) + "！";
    }
    return Enemy::attack(p);
}

// ---------- ScamBoss ----------
ScamBoss::ScamBoss()
    : Enemy("詐騙集團首腦 黑狐", 6, 180, 14, 8, 3000, 200)
{
}
string ScamBoss::getRole() const { return "首腦"; }
string ScamBoss::getTaunt() const { return "「在信義區，錢就是一切。你擋不了我的。」"; }

string ScamBoss::attack(Player& p)
{
    turnCount++;
    if (turnCount % 3 == 0)
    {
        int dmg = power * 2;
        p.takeDamage(dmg);
        return name + " 使出「假投資真詐財」重擊，造成 " + to_string(dmg) + " 點傷害！";
    }
    return Enemy::attack(p);
}
