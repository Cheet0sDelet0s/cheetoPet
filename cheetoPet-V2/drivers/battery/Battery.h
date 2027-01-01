#pragma once

#include <cstddef>

namespace battery {

struct VoltageMapping {
    float voltage;
    float percentage;
};

class Battery
{
public:
    float voltage;
    float percentage;

    virtual bool begin() = 0;
    virtual void read() = 0;
    
    virtual bool getChargingState() = 0;

    virtual float getVoltage() = 0;
    virtual float getPercentage() = 0;
    virtual float getActualPercentage() = 0;
    
    virtual int getMinutesTillEmpty() = 0;

    void triggerKillBat();
protected:
    float getBatteryPercentage(float measuredVoltage);
    bool killBat = false;
};

} // namespace battery