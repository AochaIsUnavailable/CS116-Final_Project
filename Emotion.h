#ifndef EMOTION_H
#define EMOTION_H

#include <string>

// Enumeration so it is restricted to these 4 values
enum class Emotion {Neutral, Happy, Sad, Angry};

// This is mainly for while doing text-based gameplay. Not sure if we will need after implementing graphics
std::string emotion_to_string(Emotion e);

#endif