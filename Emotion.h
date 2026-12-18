#ifndef EMOTION_H
#define EMOTION_H

#include <string>

// Enumeration so it is restricted to these 4 values
enum class Emotion {Neutral, Happy, Sad, Angry};

// Gets emotion
std::string emotion_to_string(Emotion e);

#endif