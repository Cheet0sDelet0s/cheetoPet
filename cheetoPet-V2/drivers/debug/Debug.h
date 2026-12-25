/* cross-platform method of debug printing
   eg. for esp32 uses Serial, for PC uses iostream/std::cout
*/
#pragma once

#include <string>

namespace debug {

class Debug
{
public:
    virtual bool begin() = 0;
    virtual void stop() = 0;

    virtual void print(const char* text) = 0;
    virtual void print(std::string text) = 0;
    virtual void print(bool text) = 0;
    virtual void print(int text) = 0;
    
    virtual void println(const char* text) = 0;
    virtual void println(std::string text) = 0;
    virtual void println(bool text) = 0;
    virtual void println(int text) = 0;

};

}