#include "Character.h"

Character::Character(string n, int lv, int h, int pw, int lu)
    : name(n), level(lv), hp(h), maxHp(h), power(pw), luck(lu)
{
}

Character::~Character()
{
}

string Character::getName() const { return name; }
int Character::getLevel() const { return level; }
int Character::getHp() const { return hp; }
int Character::getMaxHp() const { return maxHp; }
int Character::getPower() const { return power; }
int Character::getLuck() const { return luck; }
bool Character::isAlive() const { return hp > 0; }

void Character::takeDamage(int dmg)
{
    if (dmg < 0)
        dmg = 0;
    hp -= dmg;
    if (hp < 0)
        hp = 0;
}

void Character::heal(int amount)
{
    hp += amount;
    if (hp > maxHp)
        hp = maxHp;
}

ostream& operator<<(ostream& out, const Character& c)
{
    out << "[" << c.getRole() << "] " << c.getName()
        << "  Lv." << c.getLevel()
        << "  HP " << c.getHp() << "/" << c.getMaxHp()
        << "  力量 " << c.getPower();
    return out;
}
