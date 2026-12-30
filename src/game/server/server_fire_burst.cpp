// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Actor
{
    struct Methods
    {
        void* pad[0xa58 / 8];
        u32* (*GetWeapons)(Actor*);
    }* methods;
    byte pad[0x5a34 - 8];
    u32 flags;
    byte pad2[0x6a90 - 0x5a38];
    float lastTime;
    byte remaining;
};

struct RandomStream
{
    struct Methods
    {
        void* pad[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;
extern "C" float* g_Globals_14D4EC368;
extern "C" int* g_Chance_1427D51E8;

}

// @decomp va=0x14102d250 size=294 symbol=UpdateFireBurst_14102D250 status=cleaned name=sub_14102d250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool UpdateFireBurst_14102D250(Actor* actor)
{
    float last = actor->lastTime;
    actor->lastTime = g_Globals_14D4EC368[4];
    if (!(byte(actor->flags >> 20) & 1) || (byte(actor->flags >> 3) & 1))
        return false;
    if (actor->remaining)
        return --actor->remaining != 0;

    if (g_Globals_14D4EC368[4] - last > 10.f)
    {
        auto& rng = g_Random_14241D000;
        const int chance = g_Chance_1427D51E8[0x6c / 4];
        if (rng.methods->RandomInt(&rng, 0, 100) < chance)
        {
            Entity* weapon = Resolve(actor->methods->GetWeapons(actor)[0x44 / 4]);
            if (weapon)
            {
                int capacity = reinterpret_cast<int*>(weapon)[0x1ac8 / 4];
                if ((capacity <= 0 ? 0 : capacity) == 1)
                {
                    actor->remaining = 1;
                    return true;
                }
            }
            actor->remaining = byte(rng.methods->RandomInt(&rng, 2, 3));
            return true;
        }
    }
    return false;
}
