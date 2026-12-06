#include "Player.h"

Player::Player(string n, int itemTypeCount)
    : Character(n, 1, 100, 10, 5),
      exp(0), money(500), energy(100), maxEnergy(100), karma(0),
      inventory(itemTypeCount, 0)
{
}

string Player::getRole() const { return "玩家"; }

int Player::getExp() const { return exp; }
int Player::getMoney() const { return money; }
int Player::getEnergy() const { return energy; }
int Player::getMaxEnergy() const { return maxEnergy; }
int Player::getKarma() const { return karma; }
int Player::getItemTypeCount() const { return inventory.size(); }

int Player::getItemCount(int itemId) const
{
    if (itemId < 0 || itemId >= static_cast<int>(inventory.size()))
        return 0;
    return inventory[itemId];
}

bool Player::gainExp(int amount)
{
    exp += amount;
    bool leveledUp = false;
    while (exp >= EXP_LV)
    {
        exp -= EXP_LV;
        level++;
        maxHp += 15;
        hp = maxHp;
        power += 3;
        luck += 1;
        leveledUp = true;
    }
    return leveledUp;
}

void Player::changeMoney(int amount)
{
    money += amount;
    if (money < 0)
        money = 0;
}

void Player::changeEnergy(int amount)
{
    energy += amount;
    if (energy > maxEnergy)
        energy = maxEnergy;
    if (energy < 0)
        energy = 0;
}

void Player::changeKarma(int amount) { karma += amount; }

void Player::addStats(int powerBonus, int luckBonus)
{
    power += powerBonus;
    luck += luckBonus;
}

void Player::addItem(int itemId, int count)
{
    if (itemId >= 0 && itemId < static_cast<int>(inventory.size()))
        inventory[itemId] += count;
}

bool Player::removeItem(int itemId)
{
    if (getItemCount(itemId) <= 0)
        return false;
    inventory[itemId]--;
    return true;
}

Player& Player::operator+=(int moneyAmount)
{
    changeMoney(moneyAmount);
    return *this;
}

void Player::save(ostream& out) const
{
    out << name << "\n";
    out << level << " " << exp << " " << hp << " " << maxHp << " "
        << power << " " << luck << " " << money << " "
        << energy << " " << maxEnergy << " " << karma << "\n";
    out << inventory.size();
    for (int i = 0; i < static_cast<int>(inventory.size()); i++)
        out << " " << inventory[i];
    out << "\n";
}

void Player::load(istream& in)
{
    getline(in, name);
    in >> level >> exp >> hp >> maxHp >> power >> luck >> money
       >> energy >> maxEnergy >> karma;
    int n = 0;
    in >> n;
    inventory.assign(n, 0);
    for (int i = 0; i < n; i++)
        in >> inventory[i];
}
