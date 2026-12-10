#include <iostream>
#include <cstdlib>
#include <algorithm>

#include "BattleEngine.h"

BattleEngine::BattleEngine(Enemy enemyin, std::vector<Teammate*> teamin) :  enemy(enemyin)
{
    for (Teammate* mate : teamin)
    {
        team.push_back(mate);
    }
}

BattleEngine::~BattleEngine()
{
    for (Teammate* mate : team)
    {
        delete mate;
    }
    team.clear();
}

// Rock Paper Scisscors if it was good
double BattleEngine::get_emotion_multiplier(Emotion attacker, Emotion defender) const
{
    if (attacker == Emotion::Neutral || defender == Emotion::Neutral || attacker == defender)
    {
        return 1.0;
    }
    if ((attacker == Emotion::Happy && defender == Emotion::Angry) || (attacker == Emotion::Angry && defender == Emotion::Sad) || (attacker == Emotion::Sad   && defender == Emotion::Happy)) 
    {
        return 1.5;
    }
    return 0.8;
}

bool BattleEngine::is_party_alive() const
{
    for (Teammate* mate : team)
    {
        if (mate->is_alive())
        {
            return true;
        }
    }
    return false;
}

void BattleEngine::perform_attack(Combatant& attacker, Combatant& target)
{
    int hit_chance = (attacker.get_emotion() == Emotion::Happy) ? 75 : 95;
    // Generate a number from 1 - 100. If it is greater than the hit chance then the attack misses.
    if ((std::rand() % 100 + 1) > hit_chance)
    {
        std::cout << attacker.get_name() << "'s attack missed!" << std::endl;
        return;
    }

    int base_damage = std::max(1, (attacker.get_effective_attack() * 2) - target.get_effective_defense());
    double mult = get_emotion_multiplier(attacker.get_emotion(), target.get_emotion());
    int final_damage = std::max(1, static_cast<int>(base_damage * mult));

    // Crit chance is 10% unless happy, in which case it is 35% This makes up for the lowered base hit chance when happy
    int crit_chance = (attacker.get_emotion() == Emotion::Happy) ? 35 : 10;
    if ((std::rand() % 100 + 1) <= crit_chance)
    {
        final_damage = static_cast<int>(final_damage * 1.5);
        std::cout << "RIGHT IN THE HEART! ";
    }

    if (mult > 1.0) std::cout << "(Emotional Advantage!) ";
    if (mult < 1.0) std::cout << "(Emotional Disadvantage...)   ";

    std::cout << attacker.get_name() << " attacks " << target.get_name() << "!" << std::endl;
    int damage_dealt = target.receive_damage(final_damage);
}

// This is very basic and not super expandable but I didn't want to go through the process of making a Skill class and building out the process of choosing multiple skills yet
// Also need the ability to choose who to target
void BattleEngine::execute_skill(Teammate& actor, Combatant& recipient)
{
    if (!actor.use_energy(actor.get_skill_cost()))
    {
        std::cout << "Not enough ENERGY! Using basic attack instead." << std::endl;
        perform_attack(actor, enemy);
        return;
    }

    std::string name = actor.get_name();
    if (name == "ESRA")
    {
        std::cout << "something something sad" << std::endl;
        recipient.set_emotion(Emotion::Sad);
    }
    else if (name == "ARTHUR")
    {
        std::cout << "something something happy" << std::endl;
        recipient.set_emotion(Emotion::Happy);
    }
    else if (name == "MEAGHAN")
    {
        std::cout << "something something angry" << std::endl;
        recipient.set_emotion(Emotion::Angry);
    }
    else if (name == "TONY")
    {
        if (recipient.is_alive())
        {
            recipient.heal(55, 0);
            std::cout << "something something healing" << std::endl;
        }
    }
}

void BattleEngine::display_board() const
{
    std::cout << "\n============================================\n";
    enemy.print_status();
    std::cout << "--------------------------------------------\n";
    for (Teammate* mate : team) 
    {
        mate->print_status();
    }
    std::cout << "============================================\n";
}

void BattleEngine::run_battle()
{
    std::cout << "Generic encounter text!!!!" << std::endl;

    while (enemy.is_alive() && is_party_alive())
    {
        display_board();

        // Team Turn
        for (Teammate* mate : team)
        {
            if (!mate->is_alive() || !enemy.is_alive()) continue;

            std::cout << "What will " << mate->get_name() << " do?" << std::endl;
            std::cout << "1. Attack" << std::endl;
            std::cout << "2. " << mate->get_skill_name() << " (" << mate->get_skill_cost() << " ENERGY)" << std::endl;
            // I don't know if it is worth the effort to have multiple snacks and such
            std::cout << "3. Eat Snack" << std::endl;
            std::cout << "> ";

            int choice = 1;
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                choice = 1;
            }
            if (choice == 2)
            {
                std::cout << "Select a target:" << std::endl;
                std::cout << "1. " << enemy.get_name() << std::endl;
                for (int i = 0; i < team.size(); i++)
                {
                    std::cout << i + 2 << ". " << team[i]->get_name() << std::endl;
                }
                int receive;
                if (!(std::cin >> receive))
                {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    receive = 1;
                }
                if (receive > 1 && receive < team.size() + 2)
                {
                    execute_skill(*mate, *team[receive-2]);
                }
                else
                {
                    execute_skill(*mate, enemy);
                }
            }
            else if (choice == 3)
            {
                mate->heal(30, 15);
                std::cout << mate->get_name() << " ate a snack" << std::endl;
            }
            else
            {
                perform_attack(*mate, enemy);
            }
        }

        // Enemy Turn
        if (enemy.is_alive() && is_party_alive())
        {
            std::vector<Teammate*> valid_targets;
            for (Teammate* mate : team)
            {
                if (mate->is_alive())
                {
                    valid_targets.push_back(mate);
                }
            }

            std::cout << std::endl;
            // Adding at least a bit more randomness to gameplay
            if ((std::rand() % 100 + 1) <= 25)
            {
                std::cout << enemy.get_name() << " becomes angry" << std::endl;
                enemy.set_emotion(Emotion::Angry);
            }
            else
            {
                Teammate* target = valid_targets[std::rand() % valid_targets.size()];
                perform_attack(enemy, *target);
            }
        }
    }

    if (enemy.is_alive())
    {
        std::cout << "Game Over" << std::endl;
    }
    else
    {
        std::cout << std::endl << "VICTORY" << std::endl;
    }
}