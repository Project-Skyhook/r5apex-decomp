#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientHandles
{
struct Entry
{
    u8* entity;
    u32 serial;
    byte reserved[0x14];
};
static_assert(sizeof(Entry) == 0x20, "Client entity slot stride");
extern "C" Entry g_ClientEntList_141F33F58[];

static FORCEINLINE u8* ResolveByIndex(u32 handle)
{
    u32 index;
    _addcarry_u32(0, handle, 0, &index);
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntList_141F33F58[u16(index)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}
