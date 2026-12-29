// Start a synchronized sequence when both actors have room for the transition.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

#include <intrin.h>
namespace ActorSequence
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}


struct Vector
{
    float x, y, z;
};

struct Actor;

struct Sequence
{
    byte pad[0x1e0];
    int index;
};

struct TimeState
{
    byte pad[0x10];
    float now;
};

struct RecentSequence
{
    int index;
    float expires;
};

struct Actor
{
    void** methods;
    int handle;
    byte pad[0x5a34 - 0xc];
    unsigned sequenceFlags;
    byte pad2[0x5d70 - 0x5a38];
    Sequence* pendingSequence;
    float pendingYaw;
    int partner;
    byte state, ready;
    byte pad3[6];
    RecentSequence recent[5];
    ptrdiff_t recentCount;
    byte pad4[0x63a0 - 0x5db8];
    byte syncState[1];
};

extern "C" TimeState* g_ServerGlobals_14D4EC368;
extern "C" void BuildSequencePosition_140F85020(Actor*, float, Sequence*, Vector*, Vector*, Vector*);
extern "C" bool CanStartSequence_140EDA930(Vector*, Vector*, void*, Actor*);
extern "C" void PlaySyncedSequence_140EB9EA0(Actor*, void*, Vector*, Vector*, float);
extern "C" void LinkSyncedActors_140D0D600(void*, Actor*, Actor*, float);
extern "C" void SetSchedule_140E8F860(Actor*, int);

static DECOMP_NOINLINE void RefreshSequenceFlags_140E8E130(Actor* actor)
{
    if (actor->sequenceFlags & 0x2c00000)
        actor->sequenceFlags |= 0x4000000;
    else
        actor->sequenceFlags &= ~0x4000000u;
}

extern "C" void AddRecentSequence_140EDADC0(Actor*, Sequence*);

// The partner call preserves the sequence pointer for playback.
static DECOMP_NOINLINE void RememberPartnerSequence_140EDADC0(Actor* actor, Sequence* sequence)
{
    if (actor->recentCount == 5)
    {
        ptrdiff_t oldest = 0;
        float earliest = actor->recent[0].expires;
        for (int i = 1; i < actor->recentCount; ++i)
        {
            const float expires = actor->recent[i].expires;
            if (earliest > expires)
            {
                earliest = expires;
                oldest = i;
            }
        }
        const ptrdiff_t last = actor->recentCount - 1;
        if (oldest != last)
            actor->recent[oldest] = actor->recent[last];
        --actor->recentCount;
    }
    RecentSequence entry;
    entry.index = sequence->index;
    entry.expires = g_ServerGlobals_14D4EC368->now + 10.0f;
    actor->recent[actor->recentCount++] = entry;
}
extern "C" __declspec(dllexport) void KeepRecentSequence(Actor* actor, Sequence* sequence)
{
    RememberPartnerSequence_140EDADC0(actor, sequence);
}

// @decomp va=0x140edae90 symbol=BeginSyncedActorSequence_140EDAE90 status=cleaned name=BeginSyncedActorSequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int BeginSyncedActorSequence_140EDAE90(Actor* actor)
{
    using GetPartner = Actor* (*)(Actor*);
    using IsReady = bool (*)(Actor*);
    if (!(static_cast<unsigned char>(actor->sequenceFlags >> 25) & 1))
        return 0;
    Sequence* sequence = actor->pendingSequence;
    if (!sequence)
        return 0;

    AddRecentSequence_140EDADC0(actor, sequence);
    actor->sequenceFlags &= ~0x2000000u;
    RefreshSequenceFlags_140E8E130(actor);
    Actor* raw = reinterpret_cast<GetPartner>(actor->methods[0x3f8 / 8])(actor);
    Actor* partner = reinterpret_cast<Actor*>(ByteOffset(u64(raw)));
    Vector origin, angles, offset;
    if (!partner)
        return 0;
    if (!reinterpret_cast<IsReady>(partner->methods[0x230 / 8])(partner))
        return 0;
    BuildSequencePosition_140F85020(partner, actor->pendingYaw, sequence, &offset, &origin, &angles);
    if (!CanStartSequence_140EDA930(&origin, &angles, sequence, actor))
        return 0;
    void* partnerSequence = reinterpret_cast<byte*>(sequence) + 0xe4;
    if (!CanStartSequence_140EDA930(&origin, &angles, partnerSequence, partner))
        return 0;
    RememberPartnerSequence_140EDADC0(partner, sequence);
    offset.x = angles.x;
    offset.y = angles.y;
    offset.z = angles.z;
    PlaySyncedSequence_140EB9EA0(actor, sequence, &origin, &offset, 0.5f);
    PlaySyncedSequence_140EB9EA0(partner, partnerSequence, &origin, &offset, 0.5f);
    actor->partner = partner->handle;
    partner->partner = actor->handle;
    actor->state = 0;
    actor->ready = 0;
    partner->state = 0;
    partner->ready = 0;
    LinkSyncedActors_140D0D600(actor->syncState, partner, actor, 0.0f);
    LinkSyncedActors_140D0D600(partner->syncState, actor, partner, 0.0f);
    SetSchedule_140E8F860(actor, 6);
    return 0x41;
}

}
