#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>
using namespace std;

class Player;

// 道具父類別。use() 是虛擬函式，不同道具有不同效果（多型）。
class Item
{
protected:
    int id;
    string name;
    int price;
    string description;

public:
    Item(int id, string name, int price, string desc);
    virtual ~Item();

    int getId() const;
    string getName() const;
    int getPrice() const;
    string getDescription() const;

    // 對玩家使用這個道具，回傳描述效果的文字
    virtual string use(Player& p) const = 0;
};

// 食物：回復 HP
class Food : public Item
{
private:
    int healAmount;
public:
    Food(int id, string name, int price, int heal);
    string use(Player& p) const;
};

// 飲料：回復體力
class Drink : public Item
{
private:
    int energyAmount;
public:
    Drink(int id, string name, int price, int energy);
    string use(Player& p) const;
};

// 裝備：使用後永久提升能力
class Equipment : public Item
{
private:
    int powerBonus;
    int luckBonus;
public:
    Equipment(int id, string name, int price, int powerBonus, int luckBonus);
    string use(Player& p) const;
};

ostream& operator<<(ostream& out, const Item& item);

#endif
