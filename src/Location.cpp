#include "Location.h"

Location::Location(int i, string n, string d, int dg)
    : id(i), name(n), description(d), jobName(""), jobPay(0), jobHours(0), jobEnergy(0), danger(dg)
{
}

void Location::addNPC(const NPC& npc) { npcs.push_back(npc); }
void Location::addShopItem(int itemId) { shopItemIds.push_back(itemId); }

void Location::setJob(string n, int pay, int hours, int energy)
{
    jobName = n;
    jobPay = pay;
    jobHours = hours;
    jobEnergy = energy;
}

int Location::getId() const { return id; }
string Location::getName() const { return name; }
string Location::getDescription() const { return description; }
int Location::getNPCCount() const { return npcs.size(); }
const NPC& Location::getNPC(int index) const { return npcs[index]; }
int Location::getShopItemCount() const { return shopItemIds.size(); }
int Location::getShopItemId(int index) const { return shopItemIds[index]; }
string Location::getJobName() const { return jobName; }
int Location::getJobPay() const { return jobPay; }
int Location::getJobHours() const { return jobHours; }
int Location::getJobEnergy() const { return jobEnergy; }
int Location::getDanger() const { return danger; }

bool Location::operator==(const Location& other) const { return id == other.id; }
bool Location::operator!=(const Location& other) const { return !(*this == other); }
