// Server CEntityFactory helper: create entity.
// @decomp-flags /volatile:iso
#include <intrin.h>
#include "tier0/platform.h"

namespace WorldFactory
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
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace WorldFactory;

// Keep the allocation and the object pointer distinct across the constructor.
static FORCEINLINE Entity* AsEntity(void* storage)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}

template<typename T>
static FORCEINLINE volatile T& Field(Entity* entity, size_t offset)
{
    return *reinterpret_cast<volatile T*>(reinterpret_cast<byte*>(entity) + offset);
}

extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
extern "C" Entity::Methods g_methods_141520F88;

// @decomp va=0x140d83ae0 symbol=CreateEntity_140D83AE0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83AE0(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        Field<byte>(entity, 0xb17) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141520F88;
        u64 zero = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        Field<u64>(entity, 0xb1c) = zero;
        Field<u64>(entity, 0xb24) = zero;
        Field<int>(entity, 0xd14) = -1;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
