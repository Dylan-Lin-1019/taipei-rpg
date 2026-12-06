#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include <vector>

// 玩家：繼承 Character，多了金錢、體力、經驗、善惡值與背包。
class Player : public Character
{
private:
    int exp;
    int money;
    int energy;
    int maxEnergy;
    int karma;              // 善惡值：做好事 +，做壞事 -，會影響結局
    vector<int> inventory;  // inventory[itemId] = 持有數量

public:
    Player(string name, int itemTypeCount);

    string getRole() const;

    int getExp() const;
    int getMoney() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getKarma() const;
    int getItemCount(int itemId) const;
    int getItemTypeCount() const;

    // 回傳 true 代表升級了
    bool gainExp(int amount);
    void changeMoney(int amount);
    void changeEnergy(int amount);
    void changeKarma(int amount);
    void addStats(int powerBonus, int luckBonus);
    void addItem(int itemId, int count);
    bool removeItem(int itemId);

    // 運算子多載：player += 金額
    Player& operator+=(int moneyAmount);

    // 存檔／讀檔用：把所有欄位寫成一行一行的文字
    void save(ostream& out) const;
    void load(istream& in);
};

#endif
