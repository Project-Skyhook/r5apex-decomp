#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, u32);
extern "C" void Phys_ArenaAllocFn_1401F9930(); // 0x1401f9930
extern "C" void Phys_ArenaFreeFn_14047F000();  // 0x14047f000

struct PhysBufSub
{
    u8 pad00[0x30];
    u64 f30;
    u64 f38;
    u64 f40;
    u64 f48;
    u64 f50;
    u16 f58;
    u16 pad5a;
    u32 f5c;
    u64 f60;
    u64 f68;
    void (*allocFn)(void);
    void (*freeFn)(void);
    u32 flags;
};
}

// @decomp va=0x1405a8a10 symbol=InitPhysicsBuffer_1405A8A10 status=cleaned name=sub_1405a8a10 subsys=physics
extern "C" DECOMP_NOINLINE u8* InitPhysicsBuffer_1405A8A10(u8* self)
{
    InitializeCriticalSectionAndSpinCount(self + 0x100, 0xfa0);
    auto* s = reinterpret_cast<PhysBufSub*>(self + 0x100);
    s->f30 = 0;
    s->f38 = 0;
    s->f40 = 0;
    s->f58 = 0;
    _ReadBarrier();
    s->flags &= ~3u;
    s->f48 = 0;
    s->f50 = 0;
    s->f5c = 0;
    s->f68 = 0;
    s->f60 = 0;
    s->allocFn = Phys_ArenaAllocFn_1401F9930;
    s->freeFn = Phys_ArenaFreeFn_14047F000;
    return self;
}
