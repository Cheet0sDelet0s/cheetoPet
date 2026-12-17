#pragma once

#include "../Debug.h"

namespace debug {

class PCDebug : public Debug
{
public:
    bool begin() override;
    void stop() override;

    void print(std::string text) override;
    void println(std::string text) override;
private:
    bool active_ = false;
};

}