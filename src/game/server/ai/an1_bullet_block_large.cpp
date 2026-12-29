// Server AI reset ground check, compare score, and can block bullets.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x19a0];
    float dodgeDelay;
    int maxDodges;
    byte pad2[4];
    int blockBullets;
    byte pad3[0x1e10 - 0x19b0];
};
struct NPC
{
    struct Methods
    {
        void* slots[218];
        bool (*IsBusy)(NPC*, bool);
    }* methods;
    byte pad[0x1688 - 8];
    byte inventory[0x5a38 - 0x1688];
    unsigned flags;
    byte pad2[0x5b40 - 0x5a3c];
    int settings;
    byte pad3[0x5c68 - 0x5b44];
    float checkOnGroundTimer;
    byte pad4[0x63f6 - 0x5c6c];
    bool allowBlockBullets;
    byte pad5[0x6580 - 0x63f7];
    bool tethered;
    byte pad6[0x65d8 - 0x6581];
    float lastDodgeTime;
    int dodgeCount;
};
struct Candidate
{
    byte pad[20];
    float score;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CheckOnGround_140E902D0(NPC*);
}

// @decomp va=0x140e902b0 symbol=ResetGroundCheck_140E902B0 status=cleaned name=ResetGroundCheck subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetGroundCheck_140E902B0(NPC* npc)
{
    npc->checkOnGroundTimer = -1.0f;
    _ReadWriteBarrier();
    npc->flags &= ~0x4000000u;
    CheckOnGround_140E902D0(npc);
}

// @decomp va=0x140e91530 symbol=CompareScore_140E91530 status=cleaned name=CompareScore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CompareScore_140E91530(const Candidate* a, const Candidate* b)
{
    return b->score > a->score;
}

// @decomp va=0x140e91600 symbol=CanBlockBullets_140E91600 status=cleaned name=CanBlockBullets subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanBlockBullets_140E91600(NPC* npc)
{
    return npc->allowBlockBullets && g_Settings_165E4B850[npc->settings].blockBullets > 0
        && !npc->methods->IsBusy(npc, false);
}
