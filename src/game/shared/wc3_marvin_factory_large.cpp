// @decomp-flags /volatile:iso
// Source Engine game/shared: CEntityFactory::CreateMarvin implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace MarvinFactory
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
    byte pad[0x5960 - 8];
    void* secondary;
    void* tertiary;
    byte reserved[0x6790 - 0x5970];
    byte primary[0xe8];
    byte auxiliary[0x138];
    struct Component
    {
        void* methods;
        void* parent;
        void* secondary;
        void* storage;
        size_t capacity;
        size_t grow;
        int count;
        byte unused[12];
        void* owner;
        bool active;
        int mode;
    } components[2];
};
static_assert(sizeof(Entity) == 0x6a50, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E82410(Entity*);
extern void InitPrimary_140EDFC40(void*);
extern void InitAuxiliary_140EE1C50(void*);
extern Entity::Methods methods_1415AB2F8;
extern byte methods_1415AC1F8[], methods_1415AC250[];
extern byte methods_1415993E0[], methods_14159ADB8[];
extern byte methods_141595950[], methods_1415930F8[];

static FORCEINLINE void InitComponent(Entity::Component& c, byte* primary, byte* secondary, int mode)
{
    c.parent = nullptr;
    c.storage = nullptr;
    c.capacity = 0;
    c.grow = 0;
    c.count = 0;
    c.owner = nullptr;
    c.active = false;
    c.methods = primary;
    c.secondary = secondary;
    static_cast<volatile Entity::Component&>(c).mode = mode;
}
}
using namespace MarvinFactory;

// @decomp va=0x14102ceb0 symbol=CreateMarvin_14102CEB0 status=cleaned name=CEntityFactory::CreateMarvin subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateMarvin_14102CEB0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x6a50);
    Clear_14119FFD0(storage, 0, 0x6a50);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E82410(entity);
        entity->methods = &methods_1415AB2F8;
        entity->secondary = methods_1415AC1F8;
        entity->tertiary = methods_1415AC250;
        InitPrimary_140EDFC40(entity->primary);
        InitAuxiliary_140EE1C50(entity->auxiliary);
        InitComponent(entity->components[0], methods_1415993E0, methods_14159ADB8, 3);
        InitComponent(entity->components[1], methods_141595950, methods_1415930F8, 4);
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
