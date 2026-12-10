#ifndef COMBATANT_H
#define COMBATANT_H

#include <string>
#include <array> 

#include "Emotion.h"
#include "Weapon.h"

// Party members and opponents will both be derived classes.
class Combatant
{
protected:
    std::string name;
    int health;
    int max_health;
    int energy;
    int max_energy;
    int attack;
    int defense;
    Emotion emotion;

public:
    Combatant(std::string n, int hp, int en, int atk, int def);
    virtual ~Combatant() = default; // we dont need this bc we arent defining copy constructor or copy assignment

    // Getters
    std::string get_name() const;
    int get_health() const;
    int get_max_health() const;
    int get_energy() const;
    int get_max_energy() const;
    Emotion get_emotion() const;
    bool is_alive() const;

    // These ones are a bit more complicated because numbers will be different based on stat changes and emotions
    int get_effective_attack() const;
    int get_effective_defense() const;

    // Setters
    void set_emotion(Emotion new_emotion);
    void heal(int health_amount, int energy_amount);
    // This one is to check if the character can use an energy-costing skill, not for actually using up the energy
    bool use_energy(int cost);
    // Raw damage because it will be modified by attack & defense stats
    int receive_damage(int raw_damage);

    // Another pre-graphics function
    void print_status() const;
};

class Teammate : public Combatant
{
private:
    std::string skill_name;
    int skill_cost;
    Weapon weapon;

public:
    Teammate(std::string n, int hp, int en, int atk, int def, std::string sname, int scost);

    std::string get_skill_name() const;
    int get_skill_cost() const;
    std::array<int, 2> get_attack() const; 
};

class Enemy : public Combatant
{
public:
    Enemy(std::string n, int hp, int en, int atk, int def);
};

#endif