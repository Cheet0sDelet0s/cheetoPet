#include "General.h"

namespace general {

int constrain(int value, int min, int max)
{
    if (value > max) value = max;
    if (value < min) value = min;
    return value;
}

}