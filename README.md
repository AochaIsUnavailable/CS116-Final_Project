# CS116-Final_Project
omori battle simulator

Contributors: Tony, Arthur, Meaghan, Esra

This is a text-based Omori battle simulator. The mechanics we have implemented are: Skills, Combatants, Emotions, and a simple Snack.

BattleEngine:
    Implements all the mechanics of the game, including how the game works
        skills, attacks, emotions, and the actual battle sequence

Combatant:
    Classes for base class combatant, as well as derived classes teammate and enemy
        Teammate: can use skills
        Enemy: cannot use skills

Emotion:
    enum of 4 types of emotions: happy, sad, angry, and neutral
    toString function to return emotion name

Skill:
    all skills have a name and a cost
    a skill will either do damage, apply an emotion modifier, or heal