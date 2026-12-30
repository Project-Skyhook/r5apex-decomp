#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerEntityIteration
{
struct CEntInfo48
{
    u8* m_pEntity;
    u32 serial;
    u32 reserved;
    CEntInfo48* previous;
    CEntInfo48* m_pNext;
    u64 reserved20;
    const char* className;
};
static_assert(sizeof(CEntInfo48) == 48, "Server entity list stride");
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pFirstEnt_14271F1A8;

struct Entity
{
    void* methods;
    u32 handle;
    u8 reserved[0x5e0 - 12];
    u32 flags;
};

static FORCEINLINE CEntInfo48* SlotFor(u8* startEnt)
{
    const auto& h = reinterpret_cast<Entity*>(startEnt)->handle;
    int idx = h == ~0u ? 65535 : int(h & 65535);
    // Form the slot address before testing the current link.
    u64 address;
    _addcarry_u64(0, sizeof(CEntInfo48) * idx, reinterpret_cast<u64>(g_EntList_14241F1A8), &address);
    auto* cur = reinterpret_cast<CEntInfo48*>(address);
    return cur;
}
}
