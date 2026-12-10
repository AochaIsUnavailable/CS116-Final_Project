#ifndef BATTLEENGINE_H
#define BATTLEENGINE_H

#include <vector>

#include "Combatant.h"

class BattleEngine
{
private:
    std::vector<Teammate*> team;
    Enemy enemy;

    // Calculation emotion type advantage
    double get_emotion_multiplier(Emotion attacker, Emotion defender) const;
    bool is_party_alive() const;
    void perform_attack(Combatant& attacker, Combatant& target);
    void execute_skill(Teammate& actor, Combatant& recipient);
    void display_board() const;
    

public:
    BattleEngine(Enemy enemyin, std::vector<Teammate*> teamin);
    ~BattleEngine();
    void run_battle();  
};

#endif