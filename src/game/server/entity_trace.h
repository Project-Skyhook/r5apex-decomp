#pragma once
#include "mathlib/vector.h"

namespace ServerTrace
{
struct Surface
{
    const char* name;
    int props, flags;
};

struct alignas(16) Trace
{
    byte pad00[0x10];
    Vector end;
    u32 reserved;
    byte pad20[0x10];
    float fraction;
    byte pad34[4];
    bool allSolid, startSolid;
    byte pad3a[6];
    Surface surface;
    union
    {
        float value;
        u32 valueBits;
    };
    byte pad54[0x12c];
};

static_assert(offsetof(Trace, surface) == 0x40, "Trace surface offset");
static_assert(sizeof(Trace) == 0x180, "Trace size");

extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}
