// Server AI set AI network flag, save script anim state, set activity sequence, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct NPC
{
    struct Methods
    {
        void* slots[449];
        void (*Update)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x234 - 0x5a];
    int flags;
    byte pad3[0x3a4 - 0x238];
    int collisionGroup;
    byte pad4[0xcf6 - 0x3a8];
    bool looping;
    byte pad5[0xfe0 - 0xcf7];
    int sequence;
    float cycle;
    byte pad6[0xff4 - 0xfe8];
    float playbackRate;
    bool frozen;
    byte pad7[0x15bc - 0xff9];
    float endTime;
    byte pad8[0x5bfc - 0x15c0];
    int capabilities;
    byte pad9[0x5cb4 - 0x5c00];
    int savedCollisionGroup, savedFlags;
    byte pad10[0x5d38 - 0x5cbc];
    float deadline;
    byte pad11[0x5d4c - 0x5d3c];
    bool active;
    byte pad12[0x648c - 0x5d4d];
    float freezeTime, savedCycle, savedPlaybackRate;
    byte pad13[0x64a8 - 0x6498];
    unsigned networkFlags;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
    template <class T> __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};
extern "C" void InvalidatePhysics_140B5DFD0(NPC*, int);
extern "C" void InvalidateBoneCache_140CCCCA0(NPC*);
extern "C" void SetSequence_140B4E7C0(NPC*, int);
extern "C" void ResetSequenceInfo_140B4E700(NPC*);
extern "C" void ResetSequence_140B488B0(NPC*, int);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140e813c0 symbol=SetAINetworkFlag_140E813C0 status=cleaned name=SetAINetworkFlag subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAINetworkFlag_140E813C0(NPC* npc, unsigned mask, bool enabled)
{
    if (enabled)
        npc->Set(npc->networkFlags, npc->networkFlags | mask);
    else
        npc->Set(npc->networkFlags, npc->networkFlags & ~mask);
}

// @decomp va=0x140eb9370 symbol=SaveScriptAnimState_140EB9370 status=cleaned name=SaveScriptAnimState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveScriptAnimState_140EB9370(NPC* npc)
{
    npc->savedCollisionGroup = npc->collisionGroup;
    npc->savedFlags = npc->flags;
    npc->Set(npc->networkFlags, npc->networkFlags | 0x100u);
}

// @decomp va=0x140e975d0 symbol=SetActivitySequence_140E975D0 status=cleaned name=SetActivitySequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetActivitySequence_140E975D0(NPC* npc, int sequence)
{
    if (sequence > -1)
    {
        if ((npc->sequence != sequence || !npc->looping) && npc->cycle != 0)
        {
            npc->cycle = 0;
            InvalidatePhysics_140B5DFD0(npc, 8);
            InvalidateBoneCache_140CCCCA0(npc);
        }
        SetSequence_140B4E7C0(npc, sequence);
        npc->Set(npc->playbackRate, 1.0f);
        InvalidateBoneCache_140CCCCA0(npc);
        ResetSequenceInfo_140B4E700(npc);
    }
    else
        ResetSequence_140B488B0(npc, 0);
}

// @decomp va=0x140e99940 symbol=ExtendDeadline_140E99940 status=cleaned name=ExtendDeadline subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ExtendDeadline_140E99940(NPC* npc, float duration)
{
    Globals* clock = gpGlobals_14D4EC368;
    float next = clock->curtime + duration;
    if (next > npc->deadline)
        npc->deadline = next;
    if (npc->active && npc->deadline > clock->curtime)
    {
        npc->methods->Update(npc);
        npc->Set(npc->endTime, npc->deadline);
    }
}
