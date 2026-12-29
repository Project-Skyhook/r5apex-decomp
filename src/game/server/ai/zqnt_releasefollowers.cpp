// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Behavior
{
    byte pad[0x9c];
    bool active;
    bool pending;
    byte gap[0xcc - 0x9e];
    float nextTime;
    bool delayed;
    byte end[11];
    float lastTime;
};
struct Target
{
    byte pad[0x554];
    Vector position;
    byte gap[0xb68 - 0x560];
    unsigned owner;
};
struct NPC
{
    void** methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte middle[0x450 - 0x234];
    Vector origin;
    byte tail[0x554 - 0x45c];
    Vector position;
    byte gap[0x5e88 - 0x560];
    Target* target;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x40]; unsigned leader; };
struct Item { Member* member; float distanceSqr; };
struct Array { Item* data; size_t capacity; ptrdiff_t grow; int count; };
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" char behaviorType_142897D80[];
extern "C" char followType_14289DB98[];
extern "C" Behavior* DynamicCast_14119FA5C(Behavior*, int, void*, void*, int);
struct Globals { byte pad[16]; float time; };
struct CVar { byte pad[0x68]; float value; };
struct Allocator { void** methods; };
using Free = void (*)(Allocator*, void*);
using Check = bool (*)(NPC*);
extern "C" Globals* g_Globals_14D4EC368;
extern "C" CVar* g_Interval_1427C2768;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void UpdateOrigin_140D00790(NPC*);
extern "C" void ScoreCandidates_140EE8E50(Group*, Vector*, Array*);
extern "C" void ReleaseHint_140EFD7E0(Target*, float);

static FORCEINLINE NPC* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE NPC* ResolveOwner(unsigned handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(handle)))];
        unsigned serial;
        _addcarry_u32(0, 0, handle >> 16, &serial);
        if (entry.serial == serial)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE Behavior* Follow(NPC* npc)
{
    Behavior** list = reinterpret_cast<List>(npc->methods[415])(npc);
    for (int i = 0; i < reinterpret_cast<Count>(npc->methods[416])(npc); ++i)
    {
        Behavior* behavior = DynamicCast_14119FA5C(list[i], 0, behaviorType_142897D80, followType_14289DB98, 0);
        if (behavior)
            return behavior;
    }
    return nullptr;
}

static FORCEINLINE void Release(Item* data)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    reinterpret_cast<Free>(allocator->methods[5])(allocator, data);
}

static FORCEINLINE void Purge(Item*& data)
{
    if (reinterpret_cast<Item*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(data)))))
    {
        Release(data);
        data = nullptr;
    }
}
}

// @decomp va=0x140ee9f50 symbol=ReleaseFollowers_140EE9F50 status=cleaned name=ReleaseFollowers subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ReleaseFollowers_140EE9F50(void*, Group* group)
{
    unsigned handle;
    _addcarry_u32(0, group->leader, 0, &handle);
    Array items;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&items), _mm_setzero_si128());
    items.grow = 0;
    items.count = 0;
    NPC* leader = ResolveOwner(handle);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(leader->flags >> 11)) & 1)
        UpdateOrigin_140D00790(leader);
    ScoreCandidates_140EE8E50(group, &leader->origin, &items);

    Item* data = items.data;
    float delay = 0.0f;
    for (int i = items.count - 1; i >= 0; --i)
    {
        NPC* npc = Resolve(data[i].member->handle);
        Target* target = npc->target;
        if (!target)
            continue;
        if (ResolveOwner(target->owner) == npc)
            ReleaseHint_140EFD7E0(target, 0.0f);
        npc->target = nullptr;
        Behavior* behavior = Follow(npc);
        if (!behavior)
            continue;
        if (behavior->active)
        {
            behavior->active = false;
            behavior->delayed = false;
        }
        behavior->pending = false;
        behavior->lastTime = -1.0f;
        if (!reinterpret_cast<Check>(npc->methods[85])(npc))
        {
            Globals* globals = g_Globals_14D4EC368;
            float remaining = behavior->nextTime - globals->time;
            if (delay > (0.0f > remaining ? 0.0f : remaining) || delay == 0.0f)
            {
                behavior->delayed = true;
                behavior->nextTime = delay + static_cast<volatile Globals*>(globals)->time;
            }
            _ReadWriteBarrier();
            delay += g_Interval_1427C2768->value;
        }
    }
    if (items.grow >= 0)
    {
        Purge(data);
        Purge(data);
    }
}
