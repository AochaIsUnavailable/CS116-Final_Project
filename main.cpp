#include <cstdlib>
#include <ctime>

#include "BattleEngine.h"

int main()
{
    std::srand(std::time(nullptr));
    BattleEngine battle = BattleEngine("MICHAEL MCTHROW", 360, 100, 20, 12, "ESRA", 120, 60, 22, 12, "Placeholder Skill", 10, "ARTHUR", 140, 40, 25, 14, "Placeholder Skill", 10, "MEAGHAN", 105, 55, 19, 10, "Placeholder Skill", 10, "TONY", 130, 75, 16, 18, "Placeholder Skill", 15);
    battle.run_battle();
    return 0;
}