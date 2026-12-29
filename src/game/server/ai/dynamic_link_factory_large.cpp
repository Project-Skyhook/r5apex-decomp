// Server CAI_DynamicLink entity factory creation helper.
// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <intrin.h>

namespace AILinkFactory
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
    byte pad[0x634];
    byte flags;
};
struct Link : Entity
{
    byte pad2[0xb10 - sizeof(Entity)];
    Link* next;
    byte pad3[8];
    s64 handles;
    int state;
    byte pad4[12];
    bool enabled;
    byte pad5;
    byte mask, mask2;
    int mode;
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, bool);
extern Entity::Methods linkMethods_141597A08;
extern Link* links_14D4ECFA8;
}
using namespace AILinkFactory;

// @decomp va=0x140f35450 symbol=AI_CreateDynamicLink_140F35450 status=cleaned name=CEntityFactory::CreateDynamicLink subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_CreateDynamicLink_140F35450(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb50);
    Clear_14119FFD0(storage, 0, 0xb50);
    auto entity = reinterpret_cast<Link*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, true);
        static_cast<volatile Entity*>(entity)->methods = &linkMethods_141597A08;
        entity->flags = 0;
        entity->next = links_14D4ECFA8;
        entity->mask = entity->mask2 = 0;
        entity->handles = -1;
        entity->state = 0;
        entity->mode = 1;
        entity->enabled = false;
        links_14D4ECFA8 = entity;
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
