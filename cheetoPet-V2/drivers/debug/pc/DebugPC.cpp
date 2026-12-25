#include "DebugPC.h"

#include <string>
#include <iostream>

namespace debug {

bool PCDebug::begin()
{
    std::cout << "\n--- initialised debug\n";
    active_ = true;
    return true; // on esp32, this will initialise serial, which may fail.
}                // in our / pc case, there's nothing to initialise, so we just print a little debug message and return true.

void PCDebug::stop()
{   
    std::cout << "\n--- program closed debug. it will stay on anyway.\n";
    active_ = false;
}

void PCDebug::print(const char* text)
{
    std::cout << text;
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::print(std::string text)
{
    std::cout << text;
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::print(bool text)
{
    if (text) std::cout << "true";
    else std::cout << "false";
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::print(int text)
{
    std::cout << std::to_string(text);
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::println(const char* text)
{
    std::cout << text << "\n";
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::println(std::string text)
{
    std::cout << text + "\n";
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::println(bool text)
{
    if (text) std::cout << "true\n";
    else std::cout << "false\n";
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

void PCDebug::println(int text)
{
    std::cout << std::to_string(text) + "\n";
    if (!active_) std::cout << "\n--- warning! debug is supposed to be off here!\n";
}

}