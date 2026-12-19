#include <iostream>
#include <algorithm>

#include "Combatant.h"
#include "Skill.h"

double get_emotion_multiplier(Emotion, Emotion);

Combatant::Combatant(std::string n, int hp, int en, int atk, int def, Skill s)
    : name(n), health(hp), max_health(hp), energy(en), max_energy(en), attack(atk), 
    defense(def), emotion(Emotion::Neutral), weapon(n + "Weapon", atk, 85), skill(s) { }

// You will NEVER guess what these do
std::string Combatant::get_name() const
{
    return name;
}
int Combatant::get_health() const
{
    return health;
}
int Combatant::get_max_health() const
{
    return max_health;
}
int Combatant::get_energy() const
{
    return energy;
}
int Combatant::get_max_energy() const
{
    return max_energy;
}
int Combatant::get_raw_atk() const
{
    return attack;
}
Emotion Combatant::get_emotion() const
{
    return emotion;
}
bool Combatant::is_alive() const
{
    return health > 0;
}
const Skill& Combatant::get_skill() const
{
    return skill;
}

//Anger raises attack stat by 1/3
int Combatant::get_effective_attack() const {
    if (emotion == Emotion::Angry)
    {
        return static_cast<int>(weapon.getAttack() * 1.3);
    }
    return weapon.getAttack();
}

// Sadness raises defense by 1/4, Anger lowers defense by 1/3
int Combatant::get_effective_defense() const
{
    if (emotion == Emotion::Sad)
    {
        return static_cast<int>(defense * 1.25);
    }
    if (emotion == Emotion::Angry)
    {
        return static_cast<int>(defense * 0.7);
    }
    return defense;
}

void Combatant::set_emotion(Emotion new_emotion)
{
    emotion = new_emotion;
    std::cout << name << " became " << emotion_to_string(emotion) << "!" << std::endl;
}

void Combatant::heal(int health_amount, int energy_amount)
{
    // Need to make sure it does not go over the max health
    health = std::min(max_health, health + health_amount);
    energy = std::min(max_energy, energy + energy_amount);
}

bool Combatant::use_energy(int cost)
{
    if (energy < cost)
    {
        return false;
    }
    energy -= cost;
    return true;
}

int Combatant::receive_damage(int raw_damage)
{
    // Sadness raises defense but you lose some energy instead
    if (emotion == Emotion::Sad && energy > 0)
    {
        int energy_loss = std::min(energy, static_cast<int>(raw_damage * 0.3));
        int health_loss = raw_damage - energy_loss;
        energy -= energy_loss;
        // Max so that the lowest health is 0 (dead)
        health = std::max(0, health - health_loss);
        std::cout << name << " took " << health_loss << " damage and lost " << energy_loss << " energy!" << std::endl;
        return health_loss;
    }
    else
    {
        health = std::max(0, health - raw_damage);
        std::cout << name << " took " << raw_damage << " damage!" << std::endl;
        return raw_damage;
    }
} 

void Combatant::perform_attack(Combatant& target)
{
    int hit_chance = (this->get_emotion() == Emotion::Happy) ? 75 : 95;
    // Generate a number from 1 - 100. If it is greater than the hit chance then the attack misses.
    if ((std::rand() % 100 + 1) > hit_chance || this->get_effective_attack() == 0)
    {
        std::cout << this->get_name() << "'s attack missed!" << std::endl;
        return;
    }

    int base_damage = std::max(1, (this->get_effective_attack() * 2) - target.get_effective_defense());
    double mult = get_emotion_multiplier(this->get_emotion(), target.get_emotion());
    int final_damage = std::max(1, static_cast<int>(base_damage * mult));

    // Crit chance is 10% unless happy, in which case it is 35% This makes up for the lowered base hit chance when happy
    int crit_chance = (this->get_emotion() == Emotion::Happy) ? 35 : 10;
    if ((std::rand() % 100 + 1) <= crit_chance)
    {
        final_damage = static_cast<int>(final_damage * 1.5);
        std::cout << "RIGHT IN THE HEART! ";
    }

    if (mult > 1.0) std::cout << "(Emotional Advantage!) ";
    if (mult < 1.0) std::cout << "(Emotional Disadvantage...)   ";

    std::cout << this->get_name() << " attacks " << target.get_name() << "!" << std::endl;
    int damage_dealt = target.receive_damage(final_damage);
} 

void Combatant::execute_skill(Combatant& recipient)
{
    Skill skill = this->get_skill();

    if (!this->use_energy(skill.get_cost()))
    {
        throw std::runtime_error("Not enough energy");
    }

    if (recipient.is_alive())
    {
        if (skill.get_healing() != 0) 
        {
            recipient.heal(skill.get_healing(), 0); 
            std::cout << "something something healing" << std::endl;
        }

        recipient.health -= skill.get_damage();

        switch (skill.get_emotion()) {
        case Emotion::Sad:
            std::cout << "something something sad" << std::endl;
        case Emotion::Happy:
            std::cout <<"something something happy" << std::endl;
        case Emotion::Angry:
            std::cout << "something something angry" << std::endl;
        }
        recipient.set_emotion(skill.get_emotion());
    }

}

// calculate emotion type advantage
double get_emotion_multiplier(Emotion attacker, Emotion defender)
{
    if (attacker == Emotion::Neutral || defender == Emotion::Neutral || attacker == defender)
    {
        return 1.0;
    }
    if ((attacker == Emotion::Happy && defender == Emotion::Angry) || (attacker == Emotion::Angry && defender == Emotion::Sad) || (attacker == Emotion::Sad && defender == Emotion::Happy))
    {
        return 1.5;
    }
    return 0.8;
}


void Combatant::modify_attack(int input)
{
    attack = input;
}

void Combatant::print_status() const
{
    std::cout << name << " [" << emotion_to_string(emotion) << "] - " << "HEALTH: " << health << "/" << max_health << " | " << "ENERGY: " << energy << "/" << max_energy << std::endl;
}

Teammate::Teammate(std::string n, int hp, int en, int atk, int def, Skill s) 
    : Combatant(n, hp, en, atk, def, s) {}


Enemy::Enemy(std::string n, int hp, int en, int atk, int def, Skill s) : Combatant(n, hp, en, atk, def, s) {}