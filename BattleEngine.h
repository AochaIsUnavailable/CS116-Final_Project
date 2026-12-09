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
    void execute_skill(Teammate& actor);
    void display_board() const;
    

public:
    BattleEngine(std::string enemy_name, int enemy_hp, int enemy_energy, int enemy_atk, int enemy_def, 
                std::string teammate_name_1, int teammate_hp_1, int teammate_energy_1, int teammate_atk_1, int teammate_def_1, std::string teammate_skill_1, int skill_cost_1, 
                std::string teammate_name_2, int teammate_hp_2, int teammate_energy_2, int teammate_atk_2, int teammate_def_2, std::string teammate_skill_2, int skill_cost_2,
                std::string teammate_name_3, int teammate_hp_3, int teammate_energy_3, int teammate_atk_3, int teammate_def_3, std::string teammate_skill_3, int skill_cost_3,
                std::string teammate_name_4, int teammate_hp_4, int teammate_energy_4, int teammate_atk_4, int teammate_def_4, std::string teammate_skill_4, int skill_cost_4);
    ~BattleEngine();
    void run_battle();  
};

#endif