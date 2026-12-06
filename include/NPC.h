#ifndef NPC_H
#define NPC_H

#include "Character.h"

// 可以對話的路人角色，也繼承 Character。
class NPC : public Character
{
private:
    string role;
    string greeting;   // 平常打招呼的台詞

public:
    NPC(string name, string role, string greeting);
    string getRole() const;
    string getGreeting() const;
};

#endif
