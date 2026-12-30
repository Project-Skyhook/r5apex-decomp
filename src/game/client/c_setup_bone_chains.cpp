#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Render;
struct Methods { void* pad[16]; bool (*SetupBones)(Render*, void*, int, int, float); };
struct Render { Methods* methods; };
struct Entity
{
    byte pad[16];
    Render render;
    byte gap[0xea0 - 24];
    u64 ticks;
    u64 reserved;
    Entity* next;
    int pad2;
    int flags;
};
}

// @decomp va=0x1405ef210 symbol=SetupBoneChains_1405EF210 status=cleaned name=SetupBoneChains subsys=client_entities
extern "C" DECOMP_NOINLINE void SetupBoneChains_1405EF210(void*, Entity** roots, size_t count)
{
    _ReadWriteBarrier();
    for (size_t i = 0; i < count; ++i)
    {
        Entity* root = roots[i];
        u64 entityBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(root)));
        Entity* entity = reinterpret_cast<Entity*>(entityBits);
        while (entity)
        {
            Entity* next = entity->next;
            u64 startInput = __rdtsc();
            u64 startBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(startInput)));
            u64 start = static_cast<u64>(startBits);
            entity->render.methods->SetupBones(&entity->render, nullptr, -1, entity->flags | 0x40000, 0.0f);
            u64 ticks = __rdtsc() - start;
            entity->ticks = ticks;
            for (Entity* parent = root; parent != entity; parent = parent->next)
                parent->ticks += ticks;
            entity = next;
        }
        while (root)
        {
            Entity* next = root->next;
            root->next = nullptr;
            root = next;
        }
    }
}
