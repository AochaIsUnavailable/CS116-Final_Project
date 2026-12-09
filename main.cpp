#include <cstdlib>
#include <ctime>

#include "BattleEngine.h"

int main()
{
    std::srand(std::time(nullptr));
    BattleEngine battle;
    battle.run_battle();
    return 0;
}