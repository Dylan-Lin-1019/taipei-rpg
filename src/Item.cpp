#include "Item.h"
#include "Player.h"

Item::Item(int i, string n, int p, string d) : id(i), name(n), price(p), description(d) {}
Item::~Item() {}

int Item::getId() const { return id; }
string Item::getName() const { return name; }
int Item::getPrice() const { return price; }
string Item::getDescription() const { return description; }

Food::Food(int i, string n, int p, int h)
    : Item(i, n, p, "回復 " + to_string(h) + " HP"), healAmount(h) {}

string Food::use(Player& p) const
{
    p.heal(healAmount);
    return "你吃了" + name + "，HP 回復到 " + to_string(p.getHp()) + "。";
}

Drink::Drink(int i, string n, int p, int e)
    : Item(i, n, p, "回復 " + to_string(e) + " 體力"), energyAmount(e) {}

string Drink::use(Player& p) const
{
    p.changeEnergy(energyAmount);
    return "你喝了" + name + "，體力回復到 " + to_string(p.getEnergy()) + "。";
}

Equipment::Equipment(int i, string n, int p, int pb, int lb)
    : Item(i, n, p, "永久 力量+" + to_string(pb) + " 幸運+" + to_string(lb)),
      powerBonus(pb), luckBonus(lb) {}

string Equipment::use(Player& p) const
{
    p.addStats(powerBonus, luckBonus);
    return "你裝備了" + name + "，覺得自己變強了！";
}

ostream& operator<<(ostream& out, const Item& item)
{
    out << item.getName() << "（$" << item.getPrice() << "，" << item.getDescription() << "）";
    return out;
}
