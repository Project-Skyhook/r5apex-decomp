#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct JT_Slot
{
    u64 state;
    byte reserved[0x38];
};

extern "C" JT_Slot g_JT_Slots_167EE3E20[4096];
extern "C" u64 g_hSyncJob_1418079F8;
extern "C" u8 g_bSyncPending_14180A1EC;
extern "C" u64 g_SyncValNext_14180A1E4;
extern "C" u64 g_SyncValCur_14180A1DC;
struct NetVtbl { u8 pad00[0x40]; void (__fastcall *fn40)(void* self); };
struct NetObj { NetVtbl* vtbl; };
extern "C" NetObj* g_pNetObj_14B37BCB0;
extern "C" void __fastcall WaitForJob_14045BF20(u32 hJob, u64 a2, u64 a3);
extern "C" bool __fastcall ProcessSignon_1402BBE70(void* msg);
extern "C" void __fastcall SetSignonState_1402D5160(void* base, s32 state, s32 a3, s32 a4);

struct CClientState
{
    u8 pad00[0x88];
    s32 m_nSignonState;     // +0x88
    u8 pad8c[0x0c];
    s32 m_nField98;         // +0x98
    u8 pad9c[0xa0];
    s32 m_nField13c;        // +0x13c
};
struct Msg
{
    u8 pad00[0x2c];
    u8 m_bFlag2c;           // +0x2c
};
}

// @decomp va=0x14028e9c0 symbol=ProcessSignonMessage_14028E9C0 status=cleaned name=CClientState::ProcessSignonMessage subsys=engine_core
extern "C" DECOMP_NOINLINE bool ProcessSignonMessage_14028E9C0(CClientState* self, Msg* msg)
{
    if (self->m_nSignonState < 2)
        return false;
    u64 hJob = g_hSyncJob_1418079F8;
    if (static_cast<u32>(hJob) != 0)
    {
        const u32 generation = static_cast<u32>(g_JT_Slots_167EE3E20[hJob & 0xfff].state >> 32) & 0xffffc000u;
        const u32 current = static_cast<u32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(generation)));
        if (current == (static_cast<u32>(hJob) & 0xffffc000u))
            WaitForJob_14045BF20(static_cast<u32>(hJob), 0, ~0ull);
    }
    if (g_bSyncPending_14180A1EC)
    {
        g_SyncValCur_14180A1DC = g_SyncValNext_14180A1E4;
        g_bSyncPending_14180A1EC = 0;
    }
    if (!msg->m_bFlag2c)
    {
        if (g_pNetObj_14B37BCB0)
            g_pNetObj_14B37BCB0->vtbl->fn40(g_pNetObj_14B37BCB0);
    }
    else if (self->m_nField13c == -1)
    {
        return true;
    }
    if (self->m_nSignonState >= 6)
    {
        if (!ProcessSignon_1402BBE70(msg))
            return false;
        if (self->m_nSignonState < 6)
            return true;
        if (self->m_nSignonState == 6)
        {
            if (msg->m_bFlag2c)
                return false;
            SetSignonState_1402D5160((u8*)self - 0x10, 7, self->m_nField98, 0);
        }
    }
    return true;
}
