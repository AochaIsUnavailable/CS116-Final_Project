#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "BattleEngine.h"
#include "Combatant.h"
#include "Skill.h"

int main()
{
    std::srand(std::time(nullptr));
  
    // Character Declarations
    Enemy opponent = Enemy("MICHAEL MCTHROW", 360, 100, 75, 12, Skill("Sorry ur nerfed", 0, 0, 0, Emotion::Neutral));
    std::vector<Teammate*> team;
    team.push_back(new Teammate("ESRA", 120, 60, 22, 12, Skill("Sad Skill", 10, 0, 0, Emotion::Sad)));
    team.push_back(new Teammate("ARTHUR", 140, 40, 25, 14, Skill("Happy Skill", 10, 0, 0, Emotion::Happy)));
    team.push_back(new Teammate("MEAGHAN", 105, 55, 19, 10, Skill("Angry Skill", 10, 0, 0, Emotion::Angry)));
    team.push_back(new Teammate("TONY", 130, 75, 16, 18, Skill("Healing Skill", 15, 0, 55, Emotion::Neutral)));

    // Place characters into BattleEngine, then run battle
    BattleEngine battle = BattleEngine(opponent, team);
    battle.run_battle();

    return 0;
}