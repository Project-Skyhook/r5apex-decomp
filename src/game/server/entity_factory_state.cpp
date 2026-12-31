// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/memalloc.h"
#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace FactoryEntity
{
struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xB18 - 0x5A];
    bool active;
    byte padB19[3];
    struct { u32 low, high; } data;
    byte padB24[8];
    int state;
    byte padB30[4];
    volatile u32 handle;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xB40, "Entity layout");
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Construct_140CE3770(Entity*, int);
extern "C" Entity::Methods g_Methods_141553550;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern "C" EntityList* g_EntityList_14D4EC368;

static FORCEINLINE void MarkChanged(Entity* entity, short mask)
{
    short index = entity->index;
    if (index != -1)
        _InterlockedOr16(g_EntityList_14D4EC368->changeFlags + 32 + index, mask);
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        const auto& e = ServerHandles::g_EntInfoList_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(h)))];
        if (e.serial == (h >> 16))
            return e.entity;
    }
    return nullptr;
}
} // namespace FactoryEntity

using namespace FactoryEntity;

// @decomp va=0x140e570e0 size=357 symbol=CreateServerEntity_140E570E0 status=cleaned name=CreateServerEntity_140E570E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E570E0(void*, const char* name)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* storage = g_pMemAlloc_14D40B538->AllocImpl(0xB40);
    Clear_14119FFD0(storage, 0, 0xB40);
    auto entity = PointerOps::ThroughSimd(static_cast<Entity*>(storage));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        short mask = static_cast<short>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(0x200)));
        entity->methods = &g_Methods_141553550;
        _ReadBarrier();
        entity->data.low = 0;
        entity->data.high = 0;
        entity->handle = 0xFFFFFFFFu;
        _ReadBarrier();
        if (entity->state != 0x3FF)
        {
            MarkChanged(entity, mask);
            entity->state = 0x3FF;
        }
        if (ResolveHandle(entity->handle))
        {
            MarkChanged(entity, mask);
            entity->handle = 0xFFFFFFFFu;
        }
        entity->active = false;
    }
    else
    {
        entity = nullptr;
    }
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
