#pragma once

#include "tier0/platform.h"

namespace MemoryReport
{
struct Output
{
    void* stream;
    bool reserved;
    bool echo;
};
extern "C" void Output_Print_14045E9A0(Output*, const char*, ...);
}
