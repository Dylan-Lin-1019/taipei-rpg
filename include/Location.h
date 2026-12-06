#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include <vector>
#include "NPC.h"
using namespace std;

// 地圖上的一個地點（公館、西門町、信義區……）
class Location
{
private:
    int id;
    string name;
    string description;
    vector<NPC> npcs;
    vector<int> shopItemIds;   // 這裡的商店賣哪些道具

    // 打工資訊
    string jobName;
    int jobPay;
    int jobHours;
    int jobEnergy;

    int danger;   // 0~100：晚上在這裡探索遇到混混的機率

public:
    Location(int id, string name, string desc, int danger);

    void addNPC(const NPC& npc);
    void addShopItem(int itemId);
    void setJob(string name, int pay, int hours, int energy);

    int getId() const;
    string getName() const;
    string getDescription() const;
    int getNPCCount() const;
    const NPC& getNPC(int index) const;
    int getShopItemCount() const;
    int getShopItemId(int index) const;
    string getJobName() const;
    int getJobPay() const;
    int getJobHours() const;
    int getJobEnergy() const;
    int getDanger() const;

    // 運算子多載：比較兩個地點是否相同
    bool operator==(const Location& other) const;
    bool operator!=(const Location& other) const;
};

#endif
