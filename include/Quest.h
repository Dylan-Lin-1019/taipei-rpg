#ifndef QUEST_H
#define QUEST_H

#include <string>
#include <iostream>
using namespace std;

enum QuestType { QUEST_DELIVER, QUEST_DEFEAT };
enum QuestStatus { QUEST_NOT_TAKEN, QUEST_ACTIVE, QUEST_DONE };
enum EnemyKind { ENEMY_THUG, ENEMY_SCAMMER, ENEMY_BOSS };

// 一個委託任務
class Quest
{
private:
    int id;
    string title;
    string description;
    string giverName;       // 誰給的任務
    QuestType type;
    int targetLocation;     // 要在哪個地點完成
    string targetNpcName;   // QUEST_DELIVER：要找誰
    EnemyKind targetEnemy;  // QUEST_DEFEAT：要打倒什麼
    int rewardMoney;
    int rewardExp;
    int karmaChange;
    int prerequisite;       // 要先完成哪個任務（-1 = 沒有）
    int exclusiveWith;      // 接了這個就不能接哪個任務（-1 = 沒有）
    QuestStatus status;

public:
    Quest(int id, string title, string desc, string giver, QuestType type,
          int targetLocation, string targetNpc, EnemyKind enemy,
          int money, int exp, int karma, int prerequisite, int exclusiveWith);

    int getId() const;
    string getTitle() const;
    string getDescription() const;
    string getGiverName() const;
    QuestType getType() const;
    int getTargetLocation() const;
    string getTargetNpcName() const;
    EnemyKind getTargetEnemy() const;
    int getRewardMoney() const;
    int getRewardExp() const;
    int getKarmaChange() const;
    int getPrerequisite() const;
    int getExclusiveWith() const;
    QuestStatus getStatus() const;
    void setStatus(QuestStatus s);

    // 依報酬比較任務（可以拿來排序）
    bool operator<(const Quest& other) const;
};

ostream& operator<<(ostream& out, const Quest& q);

#endif
