#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include "tier0/pointer_bits.h"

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

// @decomp va=0x1405a8970 symbol=InitPhysicsBufferWithLock_1405A8970 status=cleaned name=sub_1405a8970 subsys=physics
extern "C" DECOMP_NOINLINE u8* InitPhysicsBufferWithLock_1405A8970(u8* self)
{
    auto* buffer = reinterpret_cast<PhysBufSub*>(self + 8);
    buffer->f30 = 0;
    buffer->f38 = 0;
    buffer->f40 = 0;
    buffer->f58 = 0;
    self = PointerOps::ThroughSimd(self);
    buffer = reinterpret_cast<PhysBufSub*>(self + 8);
    buffer->flags &= ~3u;
    buffer->allocFn = Phys_ArenaAllocFn_1401F9930;
    buffer->freeFn = Phys_ArenaFreeFn_14047F000;
    buffer->f48 = 0;
    buffer->f50 = 0;
    buffer->f5c = 0;
    buffer->f68 = 0;
    buffer->f60 = 0;
    InitializeCriticalSectionAndSpinCount(self + 0x90, 0xfa0);
    auto* result = PointerOps::ThroughSimd(self);
    result[0x00] = 1;
    _ReadWriteBarrier();
    *(u32*)(self + 0x04) = 0;
    const u32 zero = 0;
    memcpy(self + 0x0d, &zero, sizeof(zero));
    self[0x0c] = 1;
    *(s32*)(self + 0x28) = -1;
    *(u64*)(self + 0x18) = 0;
    *(u64*)(self + 0x20) = 4;
    *(u64*)(self + 0x30) = 0;
    return result;
}
