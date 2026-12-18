#ifndef BATTLEENGINE_H
#define BATTLEENGINE_H

#include <vector>

#include "Combatant.h"

class BattleEngine
{
private:
    // User Input From Main
    std::vector<Teammate*> team;
    Enemy enemy;

    /**
     * @return emotion type advantage; 1, 1.5, or 0.8
     */
    double get_emotion_multiplier(Emotion attacker, Emotion defender) const;
    /**
     * @return true if at least one party member is alive
     */
    bool is_party_alive() const;
    /**
     * @param attacker the one performing the attack
     * @param target the one recieving the attack
     */
    void perform_attack(Combatant& attacker, Combatant& target);
    /**
     * @param actor the one performing the skill
     * @param recipient the one recieving the skill
     */
    void execute_skill(Teammate& actor, Combatant& recipient);
    /**
     * @brief displays all enemies and teammates, including stats
     */
    void display_board() const;
    

public:
    /**
     * @param enemyin currently only able to go against a single enemy
     * @param teamin vector of teammates that are battling
     */
    BattleEngine(Enemy enemyin, std::vector<Teammate*> teamin);
    ~BattleEngine();
    /**
     * @brief the function that runs the battle
     */
    void run_battle();  
};

#endif