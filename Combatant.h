#ifndef COMBATANT_H
#define COMBATANT_H

#include <string>

#include "Emotion.h"
#include "Skill.h"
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
    Weapon weapon;
    Skill skill;

public:
    Combatant(std::string cN, int hp, int en, int atk, int def, Skill s);
    virtual ~Combatant() = default;

    // Getters
    std::string get_name() const;
    int get_health() const;
    int get_max_health() const;
    int get_energy() const;
    int get_max_energy() const;
    int get_raw_atk() const;
    Emotion get_emotion() const;
    bool is_alive() const;

    // These ones are a bit more complicated because numbers will be different based on stat changes and emotions
    virtual int get_effective_attack() const;
    int get_effective_defense() const;

    // Setters
    void set_emotion(Emotion new_emotion);
    void heal(int health_amount, int energy_amount);
    // This one is to check if the character can use an energy-costing skill, not for actually using up the energy
    bool use_energy(int cost);
    // Raw damage because it will be modified by attack & defense stats
    int receive_damage(int raw_damage);
    // This is for specific skill stuff and nothing else
    void modify_attack(int input);

    // Another pre-graphics function
    virtual void print_status() const;  

    const Skill& get_skill() const;
    virtual void execute_skill(Combatant& recipient);
    virtual void perform_attack(Combatant& target);
};

class Teammate : public Combatant
{
private:
    Weapon weapon;

public:
    Teammate(std::string n, int hp, int en, int atk, int def, Skill s);
};

class Enemy : public Combatant
{
public:
    Enemy(std::string n, int hp, int en, int atk, int def, Skill s);
};

#endif