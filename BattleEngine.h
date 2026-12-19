#ifndef BATTLEENGINE_H
#define BATTLEENGINE_H

#include <vector>

#include "Combatant.h"

class BattleEngine
{
private:
    std::vector<Teammate*> team;
    Enemy enemy;

    bool is_party_alive() const; 
    void display_board() const; 
    void execute_skill(Teammate& actor, Combatant& recepient);

public:
    BattleEngine(Enemy enemyin, std::vector<Teammate*> teamin);
    ~BattleEngine();
    void run_battle();  
};

#endif