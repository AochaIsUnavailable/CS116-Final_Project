#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <stdexcept>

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
            std::cout << "2. " << mate->get_skill().get_name() << " (" << mate->get_skill().get_cost() << " ENERGY)" << std::endl;
            // I don't know if it is worth the effort to have multiple snacks and such
            std::cout << "3. Eat Snack" << std::endl;
            std::cout << "> ";

            int choice = 1; // implement if choice is other than 1-3
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                choice = 1;
            }
            if (choice == 1)
            {
                mate->perform_attack(enemy);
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
                try {
                    if (receive > 1 && receive < team.size() + 2) // no error if receive >= team.size + 2
                    {
                        mate->execute_skill(*team[receive - 2]);
                    }
                    else
                    {
                        mate->execute_skill(enemy);
                    }
                } 
                catch (std::runtime_error) {
                    std::cout << "Not enough ENERGY! Using basic attack instead." << "\n";
                    mate->perform_attack(enemy);
                }
            }
            else if (choice == 3)
            {
                mate->heal(30, 15);
                std::cout << mate->get_name() << " ate a snack" << std::endl;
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
                enemy.perform_attack(*target);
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

// helper functions below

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