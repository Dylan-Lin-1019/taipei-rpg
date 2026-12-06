#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

class Player;

// 敵人父類別。attack() 是虛擬函式，每種敵人攻擊方式不同（多型）。
class Enemy : public Character
{
protected:
    int rewardMoney;
    int rewardExp;
    int turnCount;   // 戰鬥進行到第幾回合

public:
    Enemy(string name, int lv, int hp, int power, int luck, int rewardMoney, int rewardExp);
    virtual ~Enemy();

    int getRewardMoney() const;
    int getRewardExp() const;

    // 攻擊玩家，回傳描述這次攻擊的文字
    virtual string attack(Player& p);
    virtual string getTaunt() const = 0;
};

// 街頭混混：普通攻擊
class Thug : public Enemy
{
public:
    Thug(int lv);
    string getRole() const;
    string getTaunt() const;
};

// 詐騙集團成員：有機率騙走你的錢
class Scammer : public Enemy
{
public:
    Scammer(int lv);
    string getRole() const;
    string getTaunt() const;
    string attack(Player& p);
};

// 詐騙集團首腦：每三回合一次重擊
class ScamBoss : public Enemy
{
public:
    ScamBoss();
    string getRole() const;
    string getTaunt() const;
    string attack(Player& p);
};

#endif
