// @decomp-flags /fp:precise
// Source Engine: AI NPC special ability cooldown and readiness check.
#include "tier0/platform.h"

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern GlobalVars* gpGlobals; // 0x14d4ec368

struct NPCClassEntry
{
    u8 pad00[0x19a0];
    f32 cooldown; // +0x19a0
    s32 maxCount; // +0x19a4
    u8 pad19A8[0x468];
}; // size 0x1e10

extern NPCClassEntry* g_pNPCClassTable; // 0x165e4b850

struct AINpcState
{
    u8 pad00[0x5b40];
    s32 classIdx;     // +0x5b40
    u8 pad5B44[0xa3c];
    u8 flag6580;      // +0x6580
    u8 pad6581[0x57];
    f32 lastTime65D8; // +0x65d8
    s32 count65DC;    // +0x65dc
};

extern "C" f32 __fastcall AI_ComputeReadyWeight(AINpcState* self); // 0x140c36d10

// @decomp va=0x140e91650 symbol=CAI_BaseNPC_CanPerformSpecial status=cleaned name=CAI_BaseNPC__CanPerformSpecial subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_CanPerformSpecial(AINpcState* self)
{
    NPCClassEntry* entry = &g_pNPCClassTable[self->classIdx];
    if (self->count65DC >= entry->maxCount)
        return false;
    if (entry->cooldown > gpGlobals->curtime - self->lastTime65D8)
        return false;
    if (self->flag6580 != 0)
        return false;
    if (AI_ComputeReadyWeight(self) > 0.0f)
        return false;
    return true;
}
