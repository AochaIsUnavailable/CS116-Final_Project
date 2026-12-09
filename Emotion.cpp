#include <iostream>

#include "Emotion.h"

// Again, we might not need this after implementing graphics
std::string emotion_to_string(Emotion e)
{
    if (e == Emotion::Happy)
    {
        return "HAPPY";
    }
    else if (e == Emotion::Sad)
    {
        return "SAD";
    }
    else if (e == Emotion::Angry)
    {
        return "ANGRY";
    }
    else
    {
        return "NEUTRAL";
    }
}