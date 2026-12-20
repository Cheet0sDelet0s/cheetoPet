/* cross-platform helpful functions, such as delay()
    some of these have platform-specific methods, some don't
    basically acts as <Arduino.h>
*/

#pragma once

namespace general {

class General
{
public:
    virtual void delay(int milliseconds) = 0;
};

int constrain(int value, int min, int max);

}