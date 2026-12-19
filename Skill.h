#ifndef SKILL_H
#define SKILL_H

#include <string>

#include "Emotion.h"

class Skill
{
private:
// I know we are not implementing any damaging skills, but this makes it expandable
// In general, skills will only have a damage, healing, or emotion effect, but not combinations of those
    std::string name;
    int cost;
    int damage;
    int healing;
    Emotion emotion;
public:
    /**
     * @param n skill name
     * @param c skill energy cost
     * @param d skill damage
     * @param h skill healing
     * @param e skill emotion modifier
     */
    Skill(std::string n, int c, int d, int h, Emotion e);
    std::string get_name() const;
    int get_cost() const;
    int get_damage() const;
    int get_healing() const;
    Emotion get_emotion() const;
};

#endif