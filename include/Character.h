#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <iostream>
using namespace std;

// 所有角色（玩家、敵人、NPC）的共同父類別。
// 這是一個抽象類別：getRole() 是純虛擬函式，不能直接建立 Character 物件。
class Character
{
protected:
    static const int EXP_LV = 100;   // 每升一級需要的經驗值（沿用課程範例）
    string name;
    int level;
    int hp;
    int maxHp;
    int power;
    int luck;

public:
    Character(string n, int lv, int hp, int power, int luck);
    virtual ~Character();

    string getName() const;
    int getLevel() const;
    int getHp() const;
    int getMaxHp() const;
    int getPower() const;
    int getLuck() const;
    bool isAlive() const;

    void takeDamage(int dmg);
    void heal(int amount);

    // 純虛擬函式：每種角色都要回答「我是誰」
    virtual string getRole() const = 0;
};

// 運算子多載：cout << 角色
ostream& operator<<(ostream& out, const Character& c);

#endif
