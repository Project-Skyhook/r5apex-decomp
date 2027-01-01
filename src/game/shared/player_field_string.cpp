#include <string.h>
#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

extern "C" u32 g_FieldOffset_1423884FC;
extern "C" u32 g_StringOffset_142387D90;

namespace
{
template <size_t Offset>
static FORCEINLINE bool HasString(const byte* source)
{
    struct FieldBlock { const byte* pointer; };
    static_assert(sizeof(FieldBlock) == sizeof(const byte*), "Field pointer size");
    FieldBlock data;
    memcpy(&data, source + Offset, sizeof(data));
    _ReadBarrier();
    u32 offset = g_FieldOffset_1423884FC;
    u64 location;
    if (s32(offset) < 0)
    {
        u32 indirect;
        memcpy(&indirect, data.pointer + (offset & 0x7fffffffu) + 4, sizeof(indirect));
        location = indirect;
    }
    else
        location = static_cast<u32>(offset);
    const char* value;
    memcpy(&value, data.pointer + location + g_StringOffset_142387D90, sizeof(value));
    return *value != 0;
}
}

// @decomp va=0x140bf29b0 symbol=HasFieldString_140BF29B0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool HasFieldString_140BF29B0(const byte* source)
{ return HasString<0x5f08>(source); }

// @decomp va=0x140868240 symbol=C_Player_vfunc133_140868240 status=cleaned name=C_Player::vfunc_133 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_Player_vfunc133_140868240(const byte* source)
{ return HasString<0x2240>(source); }
