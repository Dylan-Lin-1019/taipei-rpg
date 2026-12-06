#include "Quest.h"

Quest::Quest(int i, string t, string d, string g, QuestType ty,
             int loc, string npc, EnemyKind e,
             int m, int x, int k, int pre, int ex)
    : id(i), title(t), description(d), giverName(g), type(ty),
      targetLocation(loc), targetNpcName(npc), targetEnemy(e),
      rewardMoney(m), rewardExp(x), karmaChange(k),
      prerequisite(pre), exclusiveWith(ex), status(QUEST_NOT_TAKEN)
{
}

int Quest::getId() const { return id; }
string Quest::getTitle() const { return title; }
string Quest::getDescription() const { return description; }
string Quest::getGiverName() const { return giverName; }
QuestType Quest::getType() const { return type; }
int Quest::getTargetLocation() const { return targetLocation; }
string Quest::getTargetNpcName() const { return targetNpcName; }
EnemyKind Quest::getTargetEnemy() const { return targetEnemy; }
int Quest::getRewardMoney() const { return rewardMoney; }
int Quest::getRewardExp() const { return rewardExp; }
int Quest::getKarmaChange() const { return karmaChange; }
int Quest::getPrerequisite() const { return prerequisite; }
int Quest::getExclusiveWith() const { return exclusiveWith; }
QuestStatus Quest::getStatus() const { return status; }
void Quest::setStatus(QuestStatus s) { status = s; }

bool Quest::operator<(const Quest& other) const
{
    return rewardMoney < other.rewardMoney;
}

ostream& operator<<(ostream& out, const Quest& q)
{
    out << "【" << q.getTitle() << "】（委託人：" << q.getGiverName() << "）"
        << q.getDescription()
        << "  報酬 $" << q.getRewardMoney() << "、經驗 " << q.getRewardExp();
    return out;
}
