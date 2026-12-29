#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Behavior;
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
    byte pad[0x554 - 8];
    Vector position;
    byte gap[0x5e88 - 0x560];
    Target* target;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x68]; Member* first; };
struct Item { Member* member; float distanceSqr; };
struct Array { Item* data; size_t capacity; ptrdiff_t grow; int count; };
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" char behaviorType_142897D80[];
extern "C" char followType_14289DB98[];
extern "C" Behavior* DynamicCast_14119FA5C(Behavior*, int, void*, void*, int);
extern "C" bool InPosition_140EE7F80(Behavior*, Vector*);
extern "C" void UtlVec16_AddToTail_140481800(Array*);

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
        u64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(handle)));
        Entry& entry = g_Entities_14241F1A8[index];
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

static FORCEINLINE void Insert(Array* out, const Item& item)
{
    if (out->count > 0)
    {
        for (int j = 0; j < out->count; ++j)
        {
            if (item.distanceSqr > out->data[j].distanceSqr)
            {
                UtlVec16_AddToTail_140481800(out);
                ptrdiff_t move = out->count - j - 1;
                if (move > 0)
                    memmove(out->data + (j + 1), out->data + j, move * sizeof(Item));
                out->data[j] = item;
                return;
            }
        }
    }
    int tail = out->count;
    UtlVec16_AddToTail_140481800(out);
    out->data[tail] = item;
}
}

// @decomp va=0x140ee8fb0 symbol=SortFollowers_140EE8FB0 status=cleaned name=SortFollowers subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SortFollowers_140EE8FB0(Group* group, const Vector* origin, Array* out)
{
    for (Member* member = group->first; member; member = member->next)
    {
        NPC* npc = Resolve(member->handle);
        Behavior* behavior = Follow(npc);
        if (behavior && npc->target && ResolveOwner(npc->target->owner) == npc &&
            InPosition_140EE7F80(behavior, &npc->target->position))
            continue;
        Item item;
        item.member = member;
        const Vector& pos = Resolve(member->handle)->position;
        float x = pos.x - origin->x;
        float y = pos.y - origin->y;
        float z = pos.z - origin->z;
        item.distanceSqr = x*x + y*y + z*z;
        Insert(out, item);
    }
}

