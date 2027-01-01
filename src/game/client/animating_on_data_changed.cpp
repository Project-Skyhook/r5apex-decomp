#include "tier0/index_bits.h"
#include <intrin.h>
#include <stddef.h>

namespace
{
extern "C" void UpdateClientEntity_1405FA4F0(void* ent);
extern "C" void AppearanceChanged_14061A4D0(void* ent);
extern "C" void BaseOnDataChanged_14061DE50(void* net, int updateType);
extern "C" void SetSequence_1407C9A70(void* ent, u32 handle);
extern "C" void SizedDelete_14117FCF0(void* ptr, size_t size);

extern "C" u32* g_Globals_14171F448;
extern "C" u8* g_AnimationSetting_1422B7008;
extern "C" u8* g_UpdateSetting_142302C88;

struct AnimatingNetworkable
{
    byte reserved[0x92];
    u8 active;
    byte reservedab[0x19];
    u32 animationTime;
    byte reservedc8[0x324];
    u32 flags;
    byte reserved3f0[0x4ee];
    u16 listIndex;
    byte reserved8e0[0x2a8];
    void* state;
    byte reservedb90[0x2b4];
    u32 sequence;
    u32 body;
    byte reservede4c[0x3c];
    u8* extra;
    byte reservede90[0x88];
    u32 sequenceTimes[2];
    u32 sequenceProgress;
    byte reservedf24[0x8];
    u32 currentSequence;
    byte reservedf30[0x78];
    u32 pendingSequence;
    byte reservedfac[0x60];
    u8 clientAnimation;
    byte reserved100d[0x34];
    u8 paused;
    byte reserved1042[0xa];
    u32 cachedModel;
    u32 cachedBody;
};
struct ClientAnimating
{
    void** methods;
    byte reserved[8];
    void** modelMethods;
    AnimatingNetworkable networkable;
};
static_assert(offsetof(ClientAnimating, networkable) == 0x18, "Networkable interface");
static_assert(offsetof(AnimatingNetworkable, listIndex) == 0x8de - 0x18, "Queue slot");
static_assert(offsetof(AnimatingNetworkable, state) == 0xb70, "Animation state");
static_assert(offsetof(AnimatingNetworkable, cachedBody) == 0x1038, "Cached body");

struct AnimationQueue
{
    byte reserved[0xc0018];
    volatile long count;
    long freed;
    ClientAnimating* items[0x8000];
};
static_assert(offsetof(AnimationQueue, items) == 0xc0020, "Animation queue");

extern "C" AnimationQueue g_AnimationQueue_167F60940;
}

// @decomp va=0x1405f81d0 symbol=AnimatingOnDataChanged_1405F81D0 status=cleaned name=C_BaseAnimating::OnDataChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void AnimatingOnDataChanged_1405F81D0(u8* self, int updateType)
{
    auto* net = reinterpret_cast<AnimatingNetworkable*>(self);
    if (net->state != 0)
    {
        u32 handle = net->sequence;
        if (net->currentSequence != handle)
        {
            SetSequence_1407C9A70(reinterpret_cast<ClientAnimating*>(self - 0x18), handle);
            u32* g = g_Globals_14171F448;
            net->sequenceProgress = 0;
            u32* times = net->sequenceTimes;
            u32 tick = g[4];
            times[1] = net->animationTime;
            times[0] = tick;
        }
    }

    if (net->state == 0)
    {
        u32 prev = net->pendingSequence;
        if (prev != 0xFFFFFFFFu)
        {
            SetSequence_1407C9A70(reinterpret_cast<ClientAnimating*>(self - 0x18), prev);
            u32* g = g_Globals_14171F448;
            net->pendingSequence = 0xFFFFFFFFu;
            u32 tick = g[4];
            net->sequenceTimes[1] = net->animationTime;
            net->sequenceTimes[0] = tick;
        }
    }

    if (updateType == 1)
    {
        net->sequence = 0xFFFFFFFFu;
        net->pendingSequence = 0xFFFFFFFFu;
        ((void (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x358 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18));
    }

    BaseOnDataChanged_14061DE50(self, updateType);

    u32 modelIndex = ((u32 (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->modelMethods[0x68 / 8])(self - 0x08);
    if (net->cachedModel != modelIndex || net->cachedBody != net->body)
    {
        AppearanceChanged_14061A4D0(reinterpret_cast<ClientAnimating*>(self - 0x18));
    }

    if (net->active != 0)
    {
        if (net->clientAnimation == 0 && net->paused == 0 && *(u32*)(g_AnimationSetting_1422B7008 + 0x6C) == 0)
        {
            if (((u8 (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x500 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18)) == 0)
            {
                ((void (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x770 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18));
            }
        }
        if (net->active != 0 && net->clientAnimation == 1 && net->state == 0)
        {
            u32 flags = net->flags;
            if ((flags & 0x20) == 0 || *(u32*)(g_UpdateSetting_142302C88 + 0x6C) == 0)
            {
                net->flags = flags | 0x20;
                ((void (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x550 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18));
                ((void (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x328 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18));
            }
        }
    }

    void* p = net->state;
    if ((p != 0 && net->active == 0) ||
        (net->active == 0 && net->clientAnimation != 0) ||
        (p != 0 && net->paused != 0))
    {
        net->flags &= ~0x20u;
        ((void (*)(void*))reinterpret_cast<ClientAnimating*>(self - 0x18)->methods[0x328 / 8])(reinterpret_cast<ClientAnimating*>(self - 0x18));
        UpdateClientEntity_1405FA4F0(reinterpret_cast<ClientAnimating*>(self - 0x18));
    }

    u32 dflags = net->flags;
    if ((u8)(dflags >> 3) & 1)
    {
        u8* extra = net->extra;
        if (extra && extra[0] != 0)
        {
            SizedDelete_14117FCF0(extra, 0x1C0C);
            net->extra = 0;
        }
        auto* entity = reinterpret_cast<ClientAnimating*>(self - 0x18);
        if (entity->networkable.listIndex == 0xFFFFu)
        {
            long idx = _InterlockedExchangeAdd(&g_AnimationQueue_167F60940.count, 1);
            g_AnimationQueue_167F60940.items[IndexOps::ThroughCarry(idx)] = entity;
            entity->networkable.listIndex = (u16)idx;
        }
    }
}
