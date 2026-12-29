// Server entity factory instantiation helper.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140C7ADC0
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
    void** secondary;
    int reserved;
    int state[3];
    void** callback;
    byte tail[16];
};
static_assert(sizeof(Entity) == 0xb40, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity::Methods methods_1414ED4A0;
extern void* secondary_1414EFA10;
extern void* callback_1414EB460;
}
using namespace EntityFactory_140C7ADC0;

// @decomp va=0x140c7adc0 symbol=CreateServerEntity_140C7ADC0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7ADC0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb40);
    Clear_14119FFD0(storage, 0, 0xb40);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_1414ED4A0;
        entity->secondary = &secondary_1414EFA10;
        entity->state[0] = 0;
        entity->state[1] = 0;
        entity->state[2] = 0;
        entity->callback = &callback_1414EB460;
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
