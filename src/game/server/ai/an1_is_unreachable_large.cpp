// Server AI is unreachable.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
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
        if (handle == ~0u)
            return nullptr;
        const Entry& entry = g_Entities_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
        return entry.serial == (handle >> 16) ? entry.entity : nullptr;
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
}

// @decomp va=0x140e9a340 symbol=IsUnreachable_140E9A340 status=cleaned name=IsUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsUnreachable_140E9A340(NPC* npc, Entity* enemy)
{
    for (int i = npc->unreachable.count - 1; i >= 0; --i)
    {
        if (!npc->unreachable.data[i].Get())
            npc->unreachable.Remove(i);
        else if (enemy == npc->unreachable.data[i].Get())
        {
            const Unreachable& record = npc->unreachable.data[i];
            if (!(gpGlobals_14D4EC368->curtime > record.expires))
            {
                const Vector& pos = enemy->GetAbsOrigin();
                float x = pos.x - record.pos.x;
                float y = pos.y - record.pos.y;
                float z = pos.z - record.pos.z;
                if (!(y*y + x*x + z*z > 14400.0f))
                    return true;
            }
            npc->unreachable.Remove(i);
            return false;
        }
    }
    return false;
}
