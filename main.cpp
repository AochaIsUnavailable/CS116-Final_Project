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
    Enemy opponent = Enemy("MICHAEL MCTHROW", 360, 100, 20, 12);
    std::vector<Teammate*> team;
    team.push_back(new Teammate("ESRA", 120, 60, 22, 12, Weapon("Estrogen", 15, 85), Skill("Sad Skill", 10, 0, 0, Emotion::Sad)));
    team.push_back(new Teammate("ARTHUR", 140, 40, 25, 14, Weapon("Second Hand Embarrasment", 25, 60), Skill("Happy Skill", 10, 0, 0, Emotion::Happy)));
    team.push_back(new Teammate("MEAGHAN", 105, 55, 19, 10, Weapon("Weird Spells from Minecraft Notes", 20, 80), Skill("Angry Skill", 10, 0, 0, Emotion::Angry)));
    team.push_back(new Teammate("TONY", 130, 75, 16, 18, Weapon("Mogging", 20, 80), Skill("Healing Skill", 15, 0, 55, Emotion::Neutral)));
    BattleEngine battle = BattleEngine(opponent, team);
    battle.run_battle();
    return 0;
}