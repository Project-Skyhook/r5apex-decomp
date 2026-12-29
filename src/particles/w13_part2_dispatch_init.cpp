// Side A particles: 11x11 symmetric dispatch table initializer

#include <string.h>
#include "tier0/platform.h"

namespace ParticleDispatchInit_W13
{
struct DispatchEntry
{
    void* fn;
    u16 flipped;
    u16 kind;
    u32 pad;
};
static_assert(sizeof(DispatchEntry) == 16, "DispatchEntry size");

extern "C" s32 g_DispatchInitFlag_14D4ED1CC;
extern "C" DispatchEntry g_DispatchTable_169587690[11][11];

extern "C" void Fn_140A81BD0();
extern "C" void Fn_140A81C00();
extern "C" void Fn_140A82050();
extern "C" void Fn_140A82150();
extern "C" void Fn_140A82220();
extern "C" void Fn_140A82AC0();
extern "C" void Fn_140A82BC0();
extern "C" void Fn_140A837A0();
extern "C" void Fn_140A83C80();
extern "C" void Fn_140A92580();
extern "C" void Fn_140A97460();
extern "C" void Fn_140A921A0();
extern "C" void Fn_140A9A680();
extern "C" void Fn_140A92F80();
extern "C" void Fn_140F679D0();
extern "C" void Fn_140F67B00();
extern "C" void Fn_140A907C0();
extern "C" void Fn_140F67CE0();
extern "C" void Fn_140F67F10();
extern "C" void Fn_140F68130();

static FORCEINLINE void Register(int a, int b, void* fn, u16 kind)
{
    if (!g_DispatchTable_169587690[a][b].fn)
    {
        g_DispatchTable_169587690[a][b].fn = fn;
        g_DispatchTable_169587690[a][b].flipped = 0;
        g_DispatchTable_169587690[a][b].kind = kind;
    }
    if (a != b && !g_DispatchTable_169587690[b][a].fn)
    {
        g_DispatchTable_169587690[b][a].fn = fn;
        g_DispatchTable_169587690[b][a].flipped = 1;
        g_DispatchTable_169587690[b][a].kind = kind;
    }
}

} // namespace ParticleDispatchInit_W13

using namespace ParticleDispatchInit_W13;

// @decomp va=0x140f5b780 symbol=InitDispatchTable_140F5B780 status=cleaned name=sub_140f5b780 subsys=particles
extern "C" DECOMP_NOINLINE void InitDispatchTable_140F5B780()
{
    if (g_DispatchInitFlag_14D4ED1CC)
        return;

    g_DispatchInitFlag_14D4ED1CC = 1;
    memset(g_DispatchTable_169587690, 0, sizeof(g_DispatchTable_169587690));

    g_DispatchTable_169587690[0][0].fn = reinterpret_cast<void*>(&Fn_140A81BD0);
    g_DispatchTable_169587690[0][0].flipped = 0;
    g_DispatchTable_169587690[0][0].kind = 1;

    Register(0, 1, reinterpret_cast<void*>(&Fn_140A81C00), 1);
    Register(0, 5, reinterpret_cast<void*>(&Fn_140A82050), 1);
    Register(1, 1, reinterpret_cast<void*>(&Fn_140A82150), 5);
    Register(1, 5, reinterpret_cast<void*>(&Fn_140A82220), 3);
    Register(2, 0, reinterpret_cast<void*>(&Fn_140A82AC0), 1);
    Register(2, 1, reinterpret_cast<void*>(&Fn_140A82BC0), 2);
    Register(2, 2, reinterpret_cast<void*>(&Fn_140A837A0), 2);
    Register(2, 5, reinterpret_cast<void*>(&Fn_140A83C80), 2);
    Register(3, 5, reinterpret_cast<void*>(&Fn_140A92580), 3);
    Register(3, 1, reinterpret_cast<void*>(&Fn_140A97460), 9);
    Register(3, 0, reinterpret_cast<void*>(&Fn_140A921A0), 1);
    Register(3, 3, reinterpret_cast<void*>(&Fn_140A9A680), 5);
    Register(3, 2, reinterpret_cast<void*>(&Fn_140A92F80), 2);
    Register(4, 5, reinterpret_cast<void*>(&Fn_140F679D0), 5);
    Register(4, 1, reinterpret_cast<void*>(&Fn_140F67B00), 5);
    Register(4, 0, reinterpret_cast<void*>(&Fn_140A907C0), 1);
    Register(4, 3, reinterpret_cast<void*>(&Fn_140F67CE0), 5);
    Register(4, 2, reinterpret_cast<void*>(&Fn_140F67F10), 2);
    Register(4, 4, reinterpret_cast<void*>(&Fn_140F68130), 5);
}
