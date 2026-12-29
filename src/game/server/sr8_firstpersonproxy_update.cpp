#include "tier0/platform.h"
#include <intrin.h>

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x64];
    DirtyTable* m_pDirtyTbl;
};

extern "C" u8** g_pEnts_1423A2F20;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8 g_bDeferred_168590DFF;
extern "C" volatile long g_nDeferredCount_16951B2A0;
extern "C" s32 g_DeferredList_16951B2C0[];
extern "C" void sub_140C2F740(void* proxy);
extern "C" void sub_140C2F1F0(void* proxy, s32 seq, s32 a3);
extern "C" void sub_140C2F830(void* proxy, float curTime, s32 a3);

// @decomp va=0x140ccb820 symbol=Func_140CCB820 status=cleaned name=sub_140ccb820 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140CCB820(s32 index)
{
    u8* ent = g_pEnts_1423A2F20[index];
    u8* proxy = ent + 2912;
    if (ent[3768])
    {
        sub_140C2F740(proxy);
        return;
    }

    if (u8(*reinterpret_cast<u32*>(ent + 200) >> 15) & 1)
    {
        sub_140C2F740(proxy);
        u32 flags = *reinterpret_cast<u32*>(ent + 200);
        if (flags & 0x8000)
        {
            u32 newFlags = flags & ~0x8000u;
            if (flags != newFlags)
            {
                s16 slot = *reinterpret_cast<s16*>(ent + 88);
                if (slot != -1)
                    _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slot], 0x200);
                *reinterpret_cast<u32*>(ent + 200) = newFlags;
            }
        }
    }
    else
    {
        sub_140C2F1F0(proxy, *reinterpret_cast<s32*>(ent + 4064), *reinterpret_cast<s32*>(ent + 3492));
    }

    if (g_bDeferred_168590DFF)
    {
        if (*reinterpret_cast<u32*>(ent + 3264) > 0)
        {
            long pos = _InterlockedExchangeAdd(&g_nDeferredCount_16951B2A0, 1);
            g_DeferredList_16951B2C0[pos] = index;
        }
        else
        {
            sub_140C2F830(proxy, gpGlobals_14D4EC368->m_flCurTime, *reinterpret_cast<s32*>(ent + 3492));
        }
    }
}
