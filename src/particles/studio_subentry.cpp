#include "tier0/platform.h"

extern "C" void* g_pModelInfo_14d4ec360;

// @decomp va=0x140b47a30 symbol=Studio_GetSubEntry_140B47A30 status=cleaned name=sub_140b47a30 subsys=particles
extern "C" DECOMP_NOINLINE void* Studio_GetSubEntry_140B47A30(u8* self, s32 idx)
{
    u8* base = *reinterpret_cast<u8**>(self + 0x08);
    s16 entryIdx = *reinterpret_cast<s16*>(base + static_cast<s64>(idx) * 2 + 0x14);
    void* res;
    if (entryIdx >= 0)
    {
        u16 off = *reinterpret_cast<u16*>(base + 0x0e);
        res = base + static_cast<s64>(entryIdx) * 0x30 + off;
    }
    else
        res = nullptr;

    if (!res && g_pModelInfo_14d4ec360)
    {
        using GetFn = void* (*)(void*, s32);
        using TouchFn = void (*)(void*, void*);
        u8* owner = *reinterpret_cast<u8**>(self);
        s32 modelIdx = *reinterpret_cast<s16*>(owner + 0xde);
        void* info = reinterpret_cast<GetFn>((*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, modelIdx);
        if (info)
        {
            owner = *reinterpret_cast<u8**>(self);
            modelIdx = *reinterpret_cast<s16*>(owner + 0xde);
            info = reinterpret_cast<GetFn>((*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, modelIdx);
            reinterpret_cast<TouchFn>((*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[3])(g_pModelInfo_14d4ec360, info);
        }
    }
    return res;
}
