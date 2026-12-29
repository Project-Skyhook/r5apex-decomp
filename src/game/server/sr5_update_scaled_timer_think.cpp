#include "tier0/platform.h"
#include <intrin.h>

extern "C" void sub_140B59DB0(void* self, u32 flags);
extern "C" void sub_140B5CEC0(void* self, float nextThink, s32 context);
extern "C" float sub_141201D94(float x, float y);

extern "C" u8 g_Global_14D4EC368[];

struct CDirtyTable_C321
{
    u8 _pad00[0x40];
    s16 flags[1];
};

struct CGlobalVars_C321
{
    u8 _pad00[0x10];
    float curtime;        // 0x10
    u8 _pad14[0x64];
    CDirtyTable_C321* m_pDirty; // 0x78
};

struct CEntity_C321
{
    u8 _pad00[0x58];
    s16 m_nEdictIndex;    // 0x58
    u8 _pad5A[0x55A];
    u32 m_spawnflags;     // 0x5B4
    u8 _pad5B8[0x560];
    float m_flRate;       // 0xB18
    float m_flTime;       // 0xB1C
    u8 _padB20[0x24];
    float m_flLastUpdate; // 0xB44
    float m_flMaxTime;    // 0xB48
};

#pragma float_control(precise, on, push)
// @decomp va=0x140c321b0 symbol=UpdateScaledTimerThink status=cleaned name=sub_140c321b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateScaledTimerThink(CEntity_C321* self)
{
    CGlobalVars_C321* gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
    float cur = self->m_flTime;
    float next = (gpGlobals->curtime - self->m_flLastUpdate) * self->m_flRate + cur;
    if (cur != next)
    {
        s16 edictIdx = self->m_nEdictIndex;
        if (edictIdx != -1)
        {
            _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
            gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
        }
        self->m_flTime = next;
        cur = next;
    }

    float maxTime = self->m_flMaxTime;
    if (cur > maxTime)
    {
        if (self->m_spawnflags & 2)
        {
            sub_140B59DB0(self, 0x20);
            sub_140B5CEC0(self, -1.0f, 0);
            gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
        }
        else if (maxTime > 0.0f)
        {
            float wrapped = sub_141201D94(cur, maxTime);
            if (cur != wrapped)
            {
                s16 edictIdx = self->m_nEdictIndex;
                if (edictIdx != -1)
                {
                    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
                    gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
                }
                self->m_flTime = wrapped;
            }
        }
    }

    sub_140B5CEC0(self, gpGlobals->curtime, 0);
    self->m_flLastUpdate = (*reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368))->curtime;
}
#pragma float_control(pop)
