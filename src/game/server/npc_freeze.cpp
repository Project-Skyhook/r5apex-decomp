// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

#include "vscript/script_diagnostics.h"
extern "C" void sub_140B4E700(void* self);
extern "C" void sub_140CCCCA0(void* self);

namespace
{

struct CGlobalVars_NPC
{
    u8 _pad0[0x10];
    float curtime; // 0x10 (16)
    u8 _pad14[0x78 - 0x14];
    u8* pEdicts;   // 0x78 (120)
};

struct CAI_BaseNPC_FreezeState
{
    u8 _pad0[0x58];
    short m_edictIndex;         // 0x0058
    u8 _pad5A[0xFE4 - 0x5A];
    float m_flCycle;              // 0x0FE4
    u8 _padFE8[0xFF4 - 0xFE8];
    float m_animPlaybackRate;   // 0x0FF4
    u8 m_animFrozen;            // 0x0FF8
    u8 _padFF9[0x5BFC - 0xFF9];
    u32 m_flags;                // 0x5BFC
    u8 _pad5C00[0x648C - 0x5C00];
    float m_freezeTime;           // 0x648C
    float m_freezeCycle;          // 0x6490
    float m_freezePlaybackRate;   // 0x6494
};

extern "C" CGlobalVars_NPC* g_Global_14D4EC368;
}

// @decomp va=0x140eb6e50 symbol=CAI_BaseNPC_Freeze status=cleaned name=CAI_BaseNPC::Freeze subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_Freeze(CAI_BaseNPC_FreezeState* self)
{
    if (self->m_animFrozen)
    {
        const short index = self->m_edictIndex;
        int npcIndex = 0;
        if (index != -1)
            npcIndex = index;
        DevWarning_8ddb70("Freeze(): Trying to freeze NPC %d, but it is already frozen.\n", npcIndex);
        return;
    }

    self->m_flags |= 0x20u;
    CGlobalVars_NPC* gp = g_Global_14D4EC368;
    self->m_freezeTime = gp->curtime;
    self->m_freezeCycle = self->m_flCycle;
    self->m_freezePlaybackRate = self->m_animPlaybackRate;

    short edictIdx = self->m_edictIndex;
    if (edictIdx != -1)
    {
        _InterlockedOr16(reinterpret_cast<volatile short*>(gp->pEdicts + 2LL * edictIdx + 64), 0x200);
        gp = g_Global_14D4EC368;
    }
    self->m_animFrozen = 1;
    const float rate = _mm_cvtss_f32(_mm_load_ss(&self->m_animPlaybackRate));
    const float zero = _mm_cvtss_f32(_mm_setzero_ps());
    _ReadWriteBarrier();
    if (rate != zero)
    {
        short edictIdx2 = self->m_edictIndex;
        if (edictIdx2 != -1)
            _InterlockedOr16(reinterpret_cast<volatile short*>(gp->pEdicts + 2LL * edictIdx2 + 64), 0x200);
        self->m_animPlaybackRate = 0.0f;
    }

    sub_140CCCCA0(self);
    sub_140B4E700(self);
}
