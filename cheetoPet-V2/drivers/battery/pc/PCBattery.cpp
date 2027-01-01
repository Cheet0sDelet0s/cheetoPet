#include "PCBattery.h"

namespace battery {

long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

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
    if (killBat) {
        percentage = 2.00;
    }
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

    return map(PCBattery::percentage, 5, 100, 0, 100);
}

float PCBattery::getActualPercentage()
{
    if (killBat) {
        return 2.00;
    }
    return PCBattery::percentage;
}

int PCBattery::getMinutesTillEmpty()
{
    return 120; // return placeholder
}

} // namespace battery