// Server entity factory instantiation (EntityList).
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerEntityFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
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
    byte base[0xb10 - 0x5a];
    int state;
    int flags;
    void* data;
    bool active, enabled;
    float timer;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xb30, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern void Finish_140D028A0(Entity*);
extern Entity::Methods methods_14150D1A0;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace ServerEntityFactory;

// @decomp va=0x140d12100 symbol=CreateServerEntity_140D12100 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D12100(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_14150D1A0;
        entity->data = nullptr;
        entity->flags = 0;
        entity->timer = 0.0f;
        Set(entity, entity->state, 0);
        Set(entity, entity->active, true);
        Set(entity, entity->enabled, false);
        Set(entity, entity->timer, 0.0f);
        Finish_140D028A0(entity);
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return entity;
}
