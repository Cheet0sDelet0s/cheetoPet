#include "GeneralPC.h"

#include <chrono>
#include <thread>

namespace general {

void GeneralPC::delay(int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

}