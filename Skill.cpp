#include <iostream>
#include <string>

#include "Skill.h"

Skill::Skill(std::string n, int c, int d, int h, Emotion e) : name(n), cost(c), damage(d), healing(h), emotion(e) {}

std::string Skill::get_name() const
{
    return name;
}

int Skill::get_cost() const
{
    return cost;
}

int Skill::get_damage() const
{
    return damage;
}

int Skill::get_healing() const
{
    return healing;
}

Emotion Skill::get_emotion() const
{
    return emotion;
}
