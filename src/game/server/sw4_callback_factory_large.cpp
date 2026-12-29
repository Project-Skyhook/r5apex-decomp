// Server entity factory instantiation (EntityList).
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140E59270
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
    void* slots[6];
    void (*callback)();
    void* more[3];
    int indexLimit, handle;
    void* context;
};
static_assert(sizeof(Entity) == 0xb70, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity* entities_165D2D670[];
extern volatile size_t count_165DAD670;
extern void Dispatch_140E0C0C0();
extern Entity::Methods methods_1415460E0;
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
using namespace EntityFactory_140E59270;

// @decomp va=0x140e59270 symbol=CreateServerEntity_140E59270 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59270(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb70);
    Clear_14119FFD0(storage, 0, 0xb70);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_1415460E0;
        entity->slots[0] = nullptr;
        entity->slots[1] = nullptr;
        entity->slots[2] = nullptr;
        entity->slots[3] = nullptr;
        entity->slots[4] = nullptr;
        entity->slots[5] = nullptr;
        entity->callback = nullptr;
        entity->more[0] = nullptr;
        entity->more[1] = nullptr;
        entity->more[2] = nullptr;
        entity->context = nullptr;
        entity->indexLimit = 0xffff;
        entity->handle = -1;
        size_t slot = count_165DAD670;
        count_165DAD670 = slot + 1;
        entities_165D2D670[slot] = entity;
        if (!entity->callback)
            entity->callback = Dispatch_140E0C0C0;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
