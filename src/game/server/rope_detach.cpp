// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

namespace RopeLinks
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList_14D4EC368; // 0x14d4ec368

struct Rope;
struct Entity;
struct Methods
{
    void* reserved[52];
    Rope* (*AsRope)(Entity*);
};
struct Entity
{
    Methods* methods;
    u32 handle;
    byte reserved[0x58 - 0xc];
    u16 edict;
};
struct Rope
{
    Entity base;
    byte pad[0x238 - sizeof(Entity)];
    const char* name;
    byte pad2[0xac0 - 0x240];
    u32 firstLink;
    byte pad3[0xb18 - 0xac4];
    const char* target;
    byte pad4[0xb5c - 0xb20];
    int lockedPoints;
};
static_assert(offsetof(Rope, lockedPoints) == 0xb5c, "Rope lock mask");

static FORCEINLINE void NetworkStateChanged(Rope* rope)
{
    int index = rope->base.edict;
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Slot
{
    Entity* entity;
    u32 serial;
    byte pad[12];
    Slot* next;
    byte reserved[16];
};
extern Slot slots_14241F1A8[];
extern Slot* head_14271F1A8;
struct World;
extern World* pages_14D4ECEF8;
extern byte base_142895798;
extern byte ropeClass_14289AA08;
extern Rope* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
struct Handle
{
    unsigned value;
    size_t index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct World
{
    byte pad[0xb80];
    Handle links[64];
};
struct Entries
{
    byte pad[0xb14];
    unsigned next[256];
    Handle target[256];
};

static FORCEINLINE Entity* Next(Entity* entity)
{
    Slot* slot = slots_14241F1A8 + Handle{entity->handle}.index();
    return slot && slot->next ? slot->next->entity : nullptr;
}

static FORCEINLINE Rope* NextRope(Entity* entity)
{
    for (entity = entity ? Next(entity) : (head_14271F1A8 ? head_14271F1A8->entity : nullptr); entity; entity = Next(entity))
    {
        if (Rope* rope = DynamicCast_14119FA5C(entity, 0, &base_142895798, &ropeClass_14289AA08, 0))
            return rope;
    }
    return nullptr;
}

static DECOMP_NOINLINE Rope* FindRope_140E5D010(Slot*, Entity* entity)
{
    return NextRope(entity);
}

__declspec(dllexport) Rope* FindNextRope(Entity* entity)
{
    return FindRope_140E5D010(slots_14241F1A8, entity);
}

static FORCEINLINE void Unlock(Rope* rope, int bit)
{
    const int next = rope->lockedPoints & ~bit;
    if (rope->lockedPoints != next)
    {
        NetworkStateChanged(rope);
        rope->lockedPoints = next;
    }
}
}
using namespace RopeLinks;

// @decomp va=0x140e04e70 size=677 symbol=DetachRope_140E04E70 status=cleaned name=DetachRope subsys=server_and_world
extern "C" DECOMP_NOINLINE bool DetachRope_140E04E70(Rope* self)
{
    Unlock(self, 1);
    const char* target = self->target;
    if (target && *target)
    {
        for (Rope* p = FindRope_140E5D010(slots_14241F1A8, nullptr); p; p = NextRope(&p->base))
        {
            if (!Compare_140466D30(p->target ? p->target : "",
                                  self->name ? self->name : ""))
                Unlock(p, 2);
        }
    }

    unsigned index = self->firstLink;
    while (index != 0x3fff)
    {
        int offset = index & 255;
        size_t page = index >> 8;
        if (Entity* entries = pages_14D4ECEF8->links[page].Get())
        {
            if (Entity* entity = reinterpret_cast<Entries*>(entries)->target[offset].Get())
            {
                if (Rope* rope = entity->methods->AsRope(entity))
                    Unlock(rope, 2);
            }
        }
        Entity* entries = pages_14D4ECEF8->links[page].Get();
        if (!entries)
            break;
        index = reinterpret_cast<Entries*>(entries)->next[offset];
    }
    return true;
}
