#include <iostream>
#include <array>
#include <algorithm>

#include "Combatant.h"

Combatant::Combatant(std::string n, int hp, int en, int atk, int def) : name(n), health(hp), max_health(hp), energy(en), max_energy(en), attack(atk), defense(def), emotion(Emotion::Neutral) {}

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
    return energy;
}
Emotion Combatant::get_emotion() const
{
    return emotion;
}
bool Combatant::is_alive() const
{
    return health > 0;
}

// Anger raises Attack stat by 1/3
int Combatant::get_effective_attack() const
{
    array<int, 2> allAttacks = weapon.getAttack();
    int healthAttack = allAttacks.at(0);

    if (emotion == Emotion::Angry)
    {
        return static_cast<int>(healthAttack * 1.3);
    }
    return healthAttack;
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

void Combatant::print_status() const
{
    std::cout << name << " [" << emotion_to_string(emotion) << "] - " << "HEALTH: " << health << "/" << max_health << " | " << "ENERGY: " << energy << "/" << max_energy << std::endl;
}

Teammate::Teammate(std::string n, int hp, int en, int atk, int def, std::string sname, int scost) : Combatant(n, hp, en, atk, def), skill_name(sname), skill_cost(scost) {}

std::string Teammate::get_skill_name() const
{
    return skill_name;
}

int Teammate::get_skill_cost() const
{
    return skill_cost;
}

std::array<int, 2> get_attack() const 
{
    return weapon.getAttack();
}

Enemy::Enemy(std::string n, int hp, int en, int atk, int def) : Combatant(n, hp, en, atk, def) {} 
{}
