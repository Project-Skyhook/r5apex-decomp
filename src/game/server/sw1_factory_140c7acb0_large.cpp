// Server entity factory instantiation helper.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140C7ACB0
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
        void* pad[258];
        void (*Changed)(Entity*, u64*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte gap[0xca9 - 0xb10];
    bool enabled;
    u64 flags;
    byte gap2[0x28];
    int state[5];
    byte tail[12];
};
static_assert(sizeof(Entity) == 0xd00, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern Entity::Methods methods_1414F5068;
}
using namespace EntityFactory_140C7ACB0;

// @decomp va=0x140c7acb0 symbol=CreateServerEntity_140C7ACB0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7ACB0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd00);
    Clear_14119FFD0(storage, 0, 0xd00);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->methods = &methods_1414F5068;
        entity->state[1] = 0;
        entity->state[2] = 0;
        entity->state[0] = 0;
        entity->state[3] = 0;
        entity->state[4] = 0;
        entity->enabled = true;
        _ReadWriteBarrier();
        if (entity->flags != 0x7f807)
        {
            entity->methods->Changed(entity, &entity->flags);
            entity->flags = 0x7f807;
        }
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
