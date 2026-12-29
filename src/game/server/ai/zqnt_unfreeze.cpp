// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Animation
{
    virtual void Changed(float*);
    byte pad[0x68 - 8];
    float start, end;
};
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0xdc0 - 0x5a];
    bool animating;
    byte pad3[0xe38 - 0xdc1];
    Animation animation;
    byte pad4[0xfe4 - 0xea8];
    float cycle;
    byte pad5[4];
    float startTime;
    byte pad6[4];
    float playbackRate;
    bool frozen;
    byte pad7[0x5bfc - 0xff9];
    unsigned flags;
    byte pad8[0x648c - 0x5c00];
    float freezeTime, savedCycle, savedPlaybackRate;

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
extern "C" void ResetSequenceInfo_140B4E700(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140eb6f30 symbol=Unfreeze_140EB6F30 status=cleaned name=Unfreeze subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Unfreeze_140EB6F30(NPC* npc)
{
    if (!npc->frozen)
    {
        Error_1408DDB70("Unfreeze(): Trying to unfreeze NPC %d, but it is not frozen.\n",
                         npc->index != -1 ? int(npc->index) : 0);
        return;
    }
    npc->flags &= ~0x20u;
    if (npc->animating)
    {
        float elapsed = gpGlobals_14D4EC368->curtime - npc->freezeTime;
        float startTime = npc->startTime;
        float delta = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(elapsed)));
        npc->Set(npc->startTime, startTime + delta);
        {
            float* start = &npc->animation.start;
            float value = *start + delta;
            if (*start != value)
            {
                npc->animation.Changed(start);
                *start = value;
            }
        }
        {
            float* end = &npc->animation.end;
            float value = *end + delta;
            if (*end != value)
            {
                npc->animation.Changed(end);
                *end = value;
            }
        }
    }
    if (npc->cycle != npc->savedCycle)
    {
        npc->cycle = npc->savedCycle;
        InvalidatePhysics_140B5DFD0(npc, 8);
        InvalidateBoneCache_140CCCCA0(npc);
    }
    npc->Set(npc->playbackRate, npc->savedPlaybackRate);
    InvalidateBoneCache_140CCCCA0(npc);
    npc->Set(npc->frozen, false);
    ResetSequenceInfo_140B4E700(npc);
}

