#pragma once

#include "../Debug.h"

namespace debug {

class PCDebug : public Debug
{
public:
    bool begin() override;
    void stop() override;

    void print(const char* text) override;
    void print(std::string text) override;
    void print(bool text) override;
    void print(int text) override;
    
    void println(const char* text) override;
    void println(std::string text) override;
    void println(bool text) override;
    void println(int text) override;
private:
    bool active_ = false;
};

}