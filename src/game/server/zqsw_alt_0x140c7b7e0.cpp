// Server: CEntityFactory entity allocation and construction helper.
// @decomp-ltcg
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFactory_140C7B7E0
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
    void* data[3];
    int sequence, first, last;
    void* owner;
    int padb40;
    int handles[2];
};
static_assert(sizeof(Entity) == 0xb50, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity::Methods methods_1414F0D70;
extern Entity* g_Instance_14D4EA688;
}
using namespace EntityFactory_140C7B7E0;

// @decomp va=0x140c7b7e0 symbol=CreateServerEntity_140C7B7E0 status=cleaned name=CEntityFactory::CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7B7E0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb50);
    Clear_14119FFD0(storage, 0, 0xb50);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        auto table = &methods_1414F0D70;
        g_Instance_14D4EA688 = entity;
        entity->methods = table;
        entity->data[0] = nullptr;
        entity->data[1] = nullptr;
        entity->data[2] = nullptr;
        entity->last = 0xffff0000;
        entity->sequence = -1;
        entity->first = 0xffff;
        entity->owner = nullptr;
        entity->handles[0] = -1;
        entity->handles[1] = -1;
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
