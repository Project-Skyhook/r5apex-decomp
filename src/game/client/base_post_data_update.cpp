#include "tier0/index_bits.h"
#include <cassert>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AnimationState
{
    u32 firstWords[2];
    float timestamp, cycle, rate;
    bool frozen;
    byte beforeSequence[7];
    int sequence, cycleGeneration;
    byte overlay[96];
    byte teleport;
    byte beforeBounds[3];
    u32 bounds[3];
};

struct NetworkEntry
{
    byte prefix[96];
    int revision;
    byte beforeAnimation[28];
    const AnimationState* animation;
};

struct PropertyBlock
{
    u32 word[4];
};

struct NetworkProperties
{
    u32 first[6];
    PropertyBlock blockA;
    u32 second[3];
    PropertyBlock blockB;
    u32 third[3];
    PropertyBlock blockC;
    u32 last[4];
    byte flag;
    byte padding[3];
    u32 tail;

    FORCEINLINE void CopyFrom(const NetworkProperties& source)
    {
        first[0] = source.first[0];
        first[1] = source.first[1];
        first[2] = source.first[2];
        first[3] = source.first[3];
        first[4] = source.first[4];
        first[5] = source.first[5];
        blockA = source.blockA;
        second[0] = source.second[0];
        second[1] = source.second[1];
        second[2] = source.second[2];
        blockB = source.blockB;
        third[0] = source.third[0];
        third[1] = source.third[1];
        third[2] = source.third[2];
        blockC = source.blockC;
        last[0] = source.last[0];
        last[1] = source.last[1];
        last[2] = source.last[2];
        last[3] = source.last[3];
        flag = source.flag;
        tail = source.tail;
    }
};

struct Renderable
{
    struct Table
    {
        void* prefix[13];
        int (*Revision)(Renderable*);
    }* table;
};

struct ModelState { byte data[424]; };

struct Networkable
{
    void* table;
    byte beforeTeleport[170 - 32];
    bool teleport;
    byte beforeBounds;
    u32 bounds[3];
    byte beforeCycle[196 - 184];
    float cycle;
    byte beforeSnapshots[216 - 200];
    const NetworkEntry* previous;
    const NetworkEntry* current;
    const NetworkEntry* peer;
    byte beforeNetworkState[1008 - 240];
    u32 networkState;
    byte beforeTime[1108 - 1012];
    float sampleTime;
    byte beforeQueueSlot[2270 - 1112];
    u16 queueSlot;
    byte beforeDirty[2596 - 2272];
    bool animationDirty, cycleDirty;
    byte beforeProperties[2612 - 2598];
    NetworkProperties pendingProperties;
    NetworkProperties properties;
    byte beforeModelState[3008 - 2852];
    ModelState modelState;
    const void* modelHeader;
    byte beforeAnimation[3856 - 3440];
    AnimationState animation;
    byte beforeLocalAnimation[4080 - 4004];
    bool useLocalAnimation;
    byte beforeLocalCycle[4148 - 4081];
    float localCycle;
    byte beforeUpdateFlags[4162 - 4152];
    byte updateFlags;
    byte beforeSeenState[4168 - 4163];
    u32 seenState;
    int seenRevision;
};

struct Entity
{
    struct Table
    {
        void* prefix[42];
        bool (*SkipSnapshot)(Entity*);
    }* table;
    byte beforeRenderable[8];
    Renderable renderable;
    Networkable networkable;
};

struct StudioModel { void* methods; const void* header; };
struct ConsoleVar { byte prefix[108]; int enabled; };

static_assert(offsetof(NetworkEntry, animation) == 128, "Network entry layout");
static_assert(offsetof(AnimationState, bounds) == 136 && sizeof(AnimationState) == 148, "Snapshot layout");
static_assert(sizeof(NetworkProperties) == 120, "Network property layout");
static_assert(offsetof(Networkable, pendingProperties) == 2588 && offsetof(Networkable, properties) == 2708, "Property offsets");
static_assert(offsetof(Networkable, modelHeader) == 3408 && offsetof(Networkable, animation) == 3832, "Cached animation state");
static_assert(offsetof(Networkable, localCycle) == 4124 && offsetof(Networkable, seenRevision) == 4148, "Local animation state");

static_assert(offsetof(Entity, networkable) == 0x18 && offsetof(Entity, renderable) == 0x10, "Entity interfaces");

constexpr long QueueCapacity = 0x8000;
extern "C" ConsoleVar* g_animInterpolation_141F26958;
extern "C" Entity** g_animationEntities_16434DC40;
extern "C" int g_animationEntityCount_16434DC58;
struct AnimationQueue
{
    byte reserved[0xc0018];
    volatile long count;
    long freed;
    Entity* items[QueueCapacity];
};
static_assert(offsetof(AnimationQueue, items) == 0xc0020, "Animation queue");
extern "C" AnimationQueue g_AnimationQueue_167F60940;
extern "C" void UpdateNetworkable_14061B960(Networkable*, int, float, float);
extern "C" const StudioModel* GetClientStudioResource_1405A7500(Entity*);
extern "C" float EvaluateAnimationCycle_1407CA060(Entity*, float, float, float, float, int, bool);
extern "C" void InvalidateTransform_1407D7E40(Entity*, int);
extern "C" void SetAnimationSequence_1407C9A70(Entity*, int);
extern "C" void RegisterAnimatingUpdate_1405FB900(Entity*);
extern "C" void FastRemoveItem_1405FBAA0(Entity*);
extern "C" void ResetCachedModel_140898F30(ModelState*);

static FORCEINLINE void SetCycle(Entity* entity, float cycle)
{
    if (entity->networkable.cycle != cycle)
    {
        entity->networkable.cycle = cycle;
        InvalidateTransform_1407D7E40(entity, 8);
    }
}

static FORCEINLINE void QueueAnimation(Entity* entity)
{
    long idx = _InterlockedExchangeAdd(&g_AnimationQueue_167F60940.count, 1);
    assert(idx >= 0 && idx < QueueCapacity);
    g_AnimationQueue_167F60940.items[IndexOps::ThroughCarry(idx)] = entity;
    entity->networkable.queueSlot = static_cast<u16>(idx);
}
}
// @decomp va=0x1405f5fc0 symbol=BasePostDataUpdate_1405F5FC0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void BasePostDataUpdate_1405F5FC0(Networkable* networkable, int updateType,
                                                           float oldTime, float newTime)
{
    networkable->properties.CopyFrom(networkable->pendingProperties);
    if (networkable->previous->revision != networkable->current->revision)
        networkable->animation.sequence = 0;
    UpdateNetworkable_14061B960(networkable, updateType, oldTime, newTime);
    // The network interface is an embedded subobject of a live client entity.
    auto* entity = reinterpret_cast<Entity*>(reinterpret_cast<uintp>(networkable) - offsetof(Entity, networkable));

    if (!entity->table->SkipSnapshot(entity))
    {
        if (!g_animInterpolation_141F26958->enabled && GetClientStudioResource_1405A7500(entity) &&
            (!networkable->useLocalAnimation || networkable->previous->animation->sequence != networkable->current->animation->sequence))
        {
            const auto* snapshot = networkable->current->animation;
            const bool frozen = snapshot->frozen;
            const float cycle = snapshot->cycle;
            const float timestamp = snapshot->timestamp;
            const float rate = snapshot->rate;
            const int seq = snapshot->sequence;
            const float interpolated = EvaluateAnimationCycle_1407CA060(
                entity, networkable->sampleTime, cycle, timestamp, rate, seq, frozen);
            networkable->animation.rate = rate;
            networkable->animation.cycle = cycle;
            networkable->animation.timestamp = timestamp;
            SetCycle(entity, interpolated);
            SetAnimationSequence_1407C9A70(entity, seq);
            networkable->animation.cycleGeneration = networkable->current->animation->cycleGeneration;
        }
        const auto* peer = networkable->peer;
        networkable->teleport = networkable->current->animation->teleport || peer->animation->teleport;
        const auto& bounds = peer->animation->bounds;
        networkable->bounds[0] = bounds[0];
        networkable->bounds[1] = bounds[1];
        networkable->bounds[2] = bounds[2];
    }

    if (networkable->useLocalAnimation)
    {
        SetCycle(entity, networkable->localCycle);
        RegisterAnimatingUpdate_1405FB900(entity);
    }
    else
    {
        FastRemoveItem_1405FBAA0(entity);
    }
    if (g_animInterpolation_141F26958->enabled)
        return;

    auto* renderable = reinterpret_cast<Renderable*>(reinterpret_cast<uintp>(networkable) - sizeof(Renderable));
    const int revision = renderable->table->Revision(renderable);
    const byte revisionFlag = updateType != 1 && networkable->seenRevision != revision ? 4 : 0;
    networkable->updateFlags = (networkable->updateFlags & 0xfb) | revisionFlag;
    const unsigned newState = updateType != 1 && networkable->networkState != networkable->seenState ? byte(1) : byte(0);
    networkable->updateFlags = (networkable->updateFlags & 0xfe) | newState;
    if (((networkable->updateFlags & 5) || networkable->animationDirty || networkable->cycleDirty) && entity->networkable.queueSlot == 0xffff)
        QueueAnimation(entity);
    networkable->seenState = networkable->networkState;

    int index = -1;
    for (int i = 0; i < g_animationEntityCount_16434DC58; ++i)
        if (g_animationEntities_16434DC40[i] == entity)
        {
            index = i;
            break;
        }
    if (index != -1)
    {
        if (const auto* studio = GetClientStudioResource_1405A7500(entity))
        {
            if (studio->header == networkable->modelHeader)
                return;
            networkable->modelHeader = studio->header;
        }
        else if (!networkable->modelHeader)
        {
            return;
        }
        ResetCachedModel_140898F30(&networkable->modelState);
        return;
    }
}
