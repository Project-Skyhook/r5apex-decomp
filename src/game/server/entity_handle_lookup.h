#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerHandles
{
struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
static_assert(sizeof(Entry) == 0x30, "Server entity slot stride");
extern "C" Entry g_EntInfoList_14241F1A8[];

// Keep the original handle intact for the slot and serial lookup.
static FORCEINLINE bool IsAssigned(u32 handle)
{
    return u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))) != ~0u;
}
}
