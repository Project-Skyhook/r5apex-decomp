// Server entity factory instantiation (EntityList).
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140E59F30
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
    volatile short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x6e0];
    void** secondary;
    byte pad2[0x138];
    volatile bool active;
    byte tail[15];
};
static_assert(sizeof(Entity) == 0x1340, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140DF8510(Entity*);
extern void* secondary_14154D8B0;
extern Entity::Methods methods_14155B430;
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
using namespace EntityFactory_140E59F30;

// @decomp va=0x140e59f30 symbol=CreateServerEntity_140E59F30 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59F30(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x1340);
    Clear_14119FFD0(storage, 0, 0x1340);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140DF8510(entity);
        entity->methods = &methods_14155B430;
        entity->secondary = &secondary_14154D8B0;
        entity->active = false;
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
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
