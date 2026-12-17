#include "PCBattery.h"

namespace battery {

bool PCBattery::begin()
{
    PCBattery::voltage = 3.75;
    PCBattery::percentage = 50.0f;

    return true;
}

void PCBattery::read()
{
    PCBattery::voltage += 0.01;

    if (PCBattery::voltage > 4.20) PCBattery::voltage = 3.40;

    PCBattery::percentage = getBatteryPercentage(PCBattery::voltage); // this will not happen on esp32 side driver.
}                                                                     // the fuel gauge chip will handle this for us wheyy

bool PCBattery::getChargingState()
{
    return false;
}

float PCBattery::getVoltage()
{
    return PCBattery::voltage;
}

float PCBattery::getPercentage()
{
    return PCBattery::percentage;
}

int PCBattery::getMinutesTillEmpty()
{
    return 120; // return some bullshit value so program doesnt bitch
}

} // namespace battery