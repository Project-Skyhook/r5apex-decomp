// Server entity factory instantiation (Output).
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140E5A8B0
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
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
    byte pad1[0x2c];
    int handles[2];
    float radius, reserved, speed, scale;
    Output first, second;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xbb0, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E0D910(Entity*);
extern Entity::Methods methods_14154D010;
}
using namespace EntityFactory_140E5A8B0;

// @decomp va=0x140e5a8b0 symbol=CreateServerEntity_140E5A8B0 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A8B0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xbb0);
    Clear_14119FFD0(storage, 0, 0xbb0);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E0D910(entity);
        entity->methods = &methods_14154D010;
        entity->handles[0] = entity->handles[1] = -1;
        entity->first.Init();
        entity->second.Init();
        entity->scale = 1.0f;
        entity->radius = 500.0f;
        entity->speed = 102.3f;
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
