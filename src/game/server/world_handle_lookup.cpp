#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEntity;
struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad0c;
    u8 pad10[0x08];
    CBaseEntity** m_ppHandleRef; // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(EntInfo) == 0x30, "EntInfo stride");

struct ArraySlot1A80
{
    u32 hEnt;
    u8 pad04[0x1a7c];
};
static_assert(sizeof(ArraySlot1A80) == 0x1a80, "ArraySlot1A80 stride");

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern u32 g_nArr1A80Count_165D2CB84;
    extern ArraySlot1A80 g_Arr1A80_165C5A580[];
}

static FORCEINLINE CBaseEntity* ResolveTargetHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_14241F1A8[(h & 0xffffu)];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

static FORCEINLINE CBaseEntity* ResolveStoredHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_14241F1A8[_mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(h)))];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

}

// @decomp va=0x140e216f0 size=176 symbol=World_FindInArray1A80_140E216F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 World_FindInArray1A80_140E216F0(const u32* pHandle)
{
    u32 count = g_nArr1A80Count_165D2CB84;
    for (u32 i = 0; i < count; ++i)
    {
        CBaseEntity* targetInput = ResolveTargetHandle(*pHandle);
        u64 targetBits;
        _addcarry_u64(0, reinterpret_cast<u64>(targetInput), 0, &targetBits);
        CBaseEntity* target = reinterpret_cast<CBaseEntity*>(targetBits);
        CBaseEntity* item = ResolveStoredHandle(g_Arr1A80_165C5A580[i].hEnt);
        if (item == target)
            return static_cast<s32>(i);
    }
    return -1;
}
