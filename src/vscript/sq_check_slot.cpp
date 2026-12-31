#include "tier0/platform.h"
#include <cstring>

namespace
{
struct SQObject
{
    u32 type;
    u32 flags;
    u64 raw;
};
static_assert(sizeof(SQObject) == 16, "SQObject layout");

static FORCEINLINE SQObject ReadSlot(const void* address)
{
    SQObject copy;
    std::memcpy(&copy, address, sizeof(copy));
    return copy;
}
}

// @decomp va=0x140b26a20 symbol=SQCheckSlot_140B26A20 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool SQCheckSlot_140B26A20(u8* self, u64 target)
{
    SQObject out;
    {
        alignas(16) SQObject current = ReadSlot(self + 0xaa8);
        current = current.type == 0x8010000u
            ? ReadSlot(reinterpret_cast<const u8*>(current.raw) + 0x28)
            : current;

        out = ReadSlot(&current);
    }
    if (out.type == 0x1000001u)
        return true;
    return out.raw == target;
}
