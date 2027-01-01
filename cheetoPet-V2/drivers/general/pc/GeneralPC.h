#pragma once

#include "../General.h"

namespace general {

class GeneralPC : public General
{
public:
    void delay(int milliseconds) override;
    unsigned long millis() override;
    void lightSleep() override;
    void deepSleep() override;
};

}