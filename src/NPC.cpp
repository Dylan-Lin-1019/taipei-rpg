#include "NPC.h"

NPC::NPC(string n, string r, string g)
    : Character(n, 1, 50, 5, 5), role(r), greeting(g)
{
}

string NPC::getRole() const { return role; }
string NPC::getGreeting() const { return greeting; }
