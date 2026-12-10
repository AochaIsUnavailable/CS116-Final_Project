#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "BattleEngine.h"
#include "Combatant.h"

int main()
{
    std::srand(std::time(nullptr));
    Enemy opponent = Enemy("MICHAEL MCTHROW", 360, 100, 20, 12);
    std::vector<Teammate*> team;
    team.push_back(new Teammate("ESRA", 120, 60, 22, 12, "Placeholder Skill", 10));
    team.push_back(new Teammate("ARTHUR", 140, 40, 25, 14, "Placeholder Skill", 10));
    team.push_back(new Teammate("MEAGHAN", 105, 55, 19, 10, "Placeholder Skill", 10));
    team.push_back(new Teammate("TONY", 130, 75, 16, 18, "Placeholder Skill", 15));
    BattleEngine battle = BattleEngine(opponent, team);
    battle.run_battle();
    return 0;
}