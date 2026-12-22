#include "General.h"

namespace general {

int constrain(int value, int min, int max)
{
    if (value > max) value = max;
    if (value < min) value = min;
    return value;
}

int randint(int min, int max) { // generate random int between min (inclusive) and max (inclusive) 
    static thread_local std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

}