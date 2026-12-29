// Server AI remember unreachable.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    __forceinline void Assign(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Entity
{
    void* methods;
    unsigned handle;
    byte pad[0x230 - 12];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;

    __forceinline const Vector& GetAbsOrigin();
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" void CalculateAbsPosition_140D00790(Entity*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;

__forceinline const Vector& Entity::GetAbsOrigin()
{
    if (static_cast<byte>(flags >> 11) & 1)
        CalculateAbsPosition_140D00790(this);
    return origin;
}

struct Unreachable
{
    unsigned handle;
    float expires;
    Vector pos;

    __forceinline Entity* Get() const
    {
        unsigned h = handle;
        if (h != ~0u)
        {
            unsigned index = static_cast<unsigned short>(h);
            unsigned serial = h >> 16;
            if (g_Entities_14241F1A8[index].serial == serial)
                return g_Entities_14241F1A8[index].entity;
        }
        return nullptr;
    }
};
struct List
{
    Unreachable* data;
    long long capacity, growSize;
    int count;

    __forceinline void Remove(int i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                data[i] = data[count - 1];
            --count;
        }
    }
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5bec - 8];
    int enemiesSerial;
    byte pad2[0x5c08 - 0x5bf0];
    List unreachable;
};
extern "C" void Grow_140F3E810(List*, int);

__forceinline void Update(NPC* npc, int i, Entity* enemy, float duration)
{
    npc->unreachable.data[i].expires = gpGlobals_14D4EC368->curtime + duration;
    const Vector& pos = enemy->GetAbsOrigin();
    npc->unreachable.data[i].pos.Assign(pos);
}
}

// @decomp va=0x140e9a170 symbol=RememberUnreachable_140E9A170 status=cleaned name=RememberUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RememberUnreachable_140E9A170(NPC* npc, Entity* enemy, float duration)
{
    if (enemy == npc->methods->GetEnemy(npc))
        npc->enemiesSerial = -1;
    for (int i = npc->unreachable.count - 1; i >= 0; --i)
    {
        if (enemy == npc->unreachable.data[i].Get())
        {
            Update(npc, i, enemy, duration);
            return;
        }
    }
    List& list = npc->unreachable;
    int index = list.count;
    Grow_140F3E810(&list, 1);
    list.data[index].handle = ~0u;
    unsigned& handle = list.data[index].handle;
    handle = enemy ? enemy->handle : ~0u;
    list.data[index].expires = gpGlobals_14D4EC368->curtime + duration;
    const Vector& pos = enemy->GetAbsOrigin();
    list.data[index].pos.Assign(pos);
}
