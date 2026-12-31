#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
struct StringAllocator
{
    void* (*Allocate)(StringAllocator*, size_t, unsigned);
};
}

// @decomp va=0x1401dbdc0 symbol=AllocStrDup_1401DBDC0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE char* AllocStrDup_1401DBDC0(const char* source, StringAllocator* allocator)
{
    size_t length = static_cast<size_t>(-1);
    const char* read = PointerOps::ThroughCarry(source);
    while (read[++length] != 0)
    {
    }
    const size_t bytes = length + 1;
    auto* destination = static_cast<char*>(allocator->Allocate(allocator, bytes, 1));
    if (destination)
        memcpy(destination, read, bytes);
    return destination;
}
