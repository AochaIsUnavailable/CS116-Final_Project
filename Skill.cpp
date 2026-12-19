#include <iostream>
#include <string>

#include "Skill.h"

Skill::Skill(std::string n, int c, int d, int h, Emotion e) : name(n), cost(c), damage(d), healing(h), emotion(e) {}

std::string Skill::get_name()
{
    return name;
}

int Skill::get_cost()
{
    return cost;
}

int Skill::get_damage()
{
    return damage;
}

int Skill::get_healing()
{
    return healing;
}

Emotion Skill::get_emotion()
{
    return emotion;
}
