// Server entity factory instantiation (Output).
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140E58510
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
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
    byte pad1[0x1d8];
    float radius;
    byte pad2[0x14];
    Output first, second;
    void* pointers[3];
    int count, reserved, flags, handle;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xd80, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern Entity::Methods methods_141560848;
}
using namespace EntityFactory_140E58510;

// @decomp va=0x140e58510 symbol=CreateServerEntity_140E58510 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58510(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd80);
    Clear_14119FFD0(storage, 0, 0xd80);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->methods = &methods_141560848;
        entity->first.Init();
        entity->second.Init();
        entity->pointers[2] = entity->pointers[1] = entity->pointers[0] = nullptr;
        entity->flags = entity->count = 0;
        entity->handle = -1;
        entity->radius = 20.0f;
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
