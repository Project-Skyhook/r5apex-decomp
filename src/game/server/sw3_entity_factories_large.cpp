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
extern "C" Entity* ConstructEntity_140E82410(void*);
extern "C" Entity::Methods g_methods_1414DA970;
extern "C" Entity::Methods g_methods_141518290;
extern "C" Entity::Methods g_methods_141519758;
extern "C" Entity::Methods g_methods_14151A0E0;
extern "C" Entity::Methods g_methods_14151A9C0;
extern "C" Entity::Methods g_methods_141520E20;
extern "C" Entity::Methods g_methods_141529180;
extern "C" Entity::Methods g_methods_14152B210;
extern "C" Entity::Methods g_methods_14152BB60;
extern "C" Entity::Methods g_methods_14152CA60;
extern "C" Entity::Methods g_methods_14152FAA0;
extern "C" Entity::Methods g_methods_141535060;
extern "C" int g_Count_14D4ECC1C;
extern "C" void Init_140B87100(void*);
extern "C" void Init_140EDFC40(void*);
extern "C" void Init_140EE1C50(void*);

// @decomp va=0x140d82ea0 symbol=CreateEntity_140D82EA0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D82EA0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        ++g_Count_14D4ECC1C;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151A0E0;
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

// @decomp va=0x140d83550 symbol=CreateEntity_140D83550 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83550(void*, const char* name)
{
    void* storage = Allocate(0x69d0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E82410(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152CA60;
        Field<Entity::Methods*>(entity, 0x5960) = &g_methods_141520E20;
        Field<Entity::Methods*>(entity, 0x5968) = &g_methods_14151A9C0;
        Init_140EDFC40(reinterpret_cast<byte*>(entity) + 0x6790);
        Init_140EE1C50(reinterpret_cast<byte*>(entity) + 0x6878);
        Field<int>(entity, 0x69b8) = -1;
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

// @decomp va=0x140d83650 symbol=CreateEntity_140D83650 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83650(void*, const char* name)
{
    void* storage = Allocate(0x69b0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E82410(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152BB60;
        Field<Entity::Methods*>(entity, 0x5960) = &g_methods_141519758;
        Field<Entity::Methods*>(entity, 0x5968) = &g_methods_141518290;
        Init_140EDFC40(reinterpret_cast<byte*>(entity) + 0x6790);
        Init_140EE1C50(reinterpret_cast<byte*>(entity) + 0x6878);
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

// @decomp va=0x140d85080 symbol=CreateEntity_140D85080 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D85080(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141535060;
        Init_140B87100(reinterpret_cast<byte*>(entity) + 0xb10);
        Field<Entity::Methods*>(entity, 0xb10) = &g_methods_14152B210;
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

// @decomp va=0x140d83bd0 symbol=CreateEntity_140D83BD0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83BD0(void*, const char* name)
{
    void* storage = Allocate(0xb90);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141529180;
        Field<int>(entity, 0xb18) = 0;
        Field<int>(entity, 0xb28) = -1;
        Field<int>(entity, 0xb2c) = 0;
        Field<Entity::Methods*>(entity, 0xb10) = &g_methods_1414DA970;
        Field<int>(entity, 0xb40) = 0;
        Field<int>(entity, 0xb50) = -1;
        Field<int>(entity, 0xb54) = 0;
        Field<Entity::Methods*>(entity, 0xb38) = &g_methods_1414DA970;
        Field<int>(entity, 0xb68) = 0;
        Field<int>(entity, 0xb78) = -1;
        Field<int>(entity, 0xb7c) = 0;
        Field<Entity::Methods*>(entity, 0xb60) = &g_methods_1414DA970;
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

// @decomp va=0x140d84670 symbol=CreateEntity_140D84670 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D84670(void*, const char* name)
{
    void* storage = Allocate(0xc20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        Field<int>(entity, 0xb60) = -1;
        Field<u64>(entity, 0xb68) = 0;
        Field<int>(entity, 0xb64) = 0;
        Field<int>(entity, 0xb80) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152FAA0;
        Field<int>(entity, 0xbd0) = 0;
        Field<int>(entity, 0xbe0) = -1;
        Field<int>(entity, 0xbe4) = 0;
        Field<Entity::Methods*>(entity, 0xbc8) = &g_methods_1414DA970;
        Field<int>(entity, 0xbf8) = 0;
        Field<int>(entity, 0xc08) = -1;
        Field<int>(entity, 0xc0c) = 0;
        Field<Entity::Methods*>(entity, 0xbf0) = &g_methods_1414DA970;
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
