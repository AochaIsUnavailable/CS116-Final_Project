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
    int defense;
    Emotion emotion;
    Weapon weapon;
    Skill skill;

public:
    Combatant(std::string cN, int hp, int en, int atk, int def, Skill s);
    virtual ~Combatant() = default;

    // Getters
    std::string get_name() const;
    Emotion get_emotion() const;
    bool is_alive() const;
    const Skill& get_skill() const;

    // These ones are a bit more complicated because numbers will be different based on stat changes and emotions
    virtual int get_effective_attack() const;
    int get_effective_defense() const;

    // Setters
    /**
     * @param new_emotion emotion to set combatant
     */
    void set_emotion(Emotion new_emotion);
    /**
     * @param heal_amount hp amount to heal recipient
     * @param energy_amount energy amount to recover in recipient
     */
    void heal(int health_amount, int energy_amount);
    /**
     * @param cost energy cost to subtract from combatant
     * @return true if cost <= available energy, false if cost > available energy
     */
    bool use_energy(int cost);
    // Raw damage because it will be modified by attack & defense stats
    /**
     * @param raw_damage the raw damage stat of combatant
     * @return dealt damage after damage calculations
     */
    int receive_damage(int raw_damage);
    /**
     * @param input set combatant attack to input
     */
    void modify_attack(int input);

    // Another pre-graphics function
    virtual void print_status() const;  

    virtual void execute_skill(Combatant& recipient);
    virtual void perform_attack(Combatant& target);
};



class Teammate : public Combatant
{
private:
    Weapon weapon;

public:
    /**
     * @param n name of the teammate
     * @param hp hp of the teammate
     * @param en energy of the teammate
     * @param atk base attack damage of the teammate
     * @param def base defense of the teammate
     * @param s skill of the teammate
     */
    Teammate(std::string n, int hp, int en, int atk, int def, Skill s);

    /**
     * @return skill of combatant
     */
    Skill get_skill();
};



class Enemy : public Combatant
{
public:
    /**
     * @param n enemy name
     * @param hp enemy hp
     * @param en enemy energy
     * @param atk enemy atk
     * @param def enemy def
     */
    Enemy(std::string n, int hp, int en, int atk, int def);
};

#endif