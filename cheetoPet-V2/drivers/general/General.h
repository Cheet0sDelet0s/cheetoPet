/* cross-platform helpful functions, such as delay()
    some of these have platform-specific methods, some don't
    basically acts as <Arduino.h>
*/

#pragma once
#include <cstdint>
#include <random>

namespace general {

class General
{
public:
    virtual void delay(int milliseconds) = 0;
    virtual unsigned long millis() = 0;
    virtual void lightSleep() = 0;
    virtual void deepSleep() = 0;
};

int constrain(int value, int min, int max);
int randint(int min, int max);
}