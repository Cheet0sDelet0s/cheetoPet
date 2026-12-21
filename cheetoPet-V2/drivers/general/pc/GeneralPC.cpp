#include "GeneralPC.h"

#include <chrono>
#include <thread>

namespace general {

void GeneralPC::delay(int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

unsigned long GeneralPC::millis()
{
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    auto elapsed = duration_cast<milliseconds>(steady_clock::now() - start).count();
    return static_cast<unsigned long>(elapsed);
}

}