// CEntityFactory allocation and initialization thunks for server entities.
#include "tier0/platform.h"

namespace ServerFactory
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

using namespace ServerFactory;
extern "C" Entity* ConstructEntity_140BC3AE0(void*);
extern "C" Entity* ConstructEntity_140B6E4F0(void*);
extern "C" Entity* ConstructEntity_140C31900(void*);
extern "C" Entity* ConstructEntity_140C1EEC0(void*);
extern "C" Entity* ConstructEntity_140C21900(void*);
extern "C" Entity* ConstructEntity_140C81E60(void*);
extern "C" Entity* ConstructEntity_140CC4A10(void*);
extern "C" Entity* ConstructEntity_140D73C40(void*);
extern "C" Entity* ConstructEntity_140D61B70(void*);
extern "C" Entity* ConstructEntity_140D858C0(void*);
extern "C" Entity* ConstructEntity_140D45E80(void*);
extern "C" Entity* ConstructEntity_140D35AA0(void*);
extern "C" Entity* ConstructEntity_140D324F0(void*);
extern "C" Entity* ConstructEntity_140E32F80(void*);
extern "C" Entity* ConstructEntity_140E31A20(void*);
extern "C" Entity* ConstructEntity_140E269A0(void*);
extern "C" Entity* ConstructEntity_140D8F1B0(void*);
extern "C" Entity* ConstructEntity_140E0D9C0(void*);
extern "C" Entity* ConstructEntity_140E0AB50(void*);
extern "C" Entity* ConstructEntity_140E07BD0(void*);
extern "C" Entity* ConstructEntity_140E03030(void*);
extern "C" Entity* ConstructEntity_140DFE030(void*);
extern "C" Entity* ConstructEntity_140E0D910(void*);
extern "C" Entity* ConstructEntity_140DFB330(void*);
extern "C" Entity* ConstructEntity_140C10CD0(void*);
extern "C" Entity* ConstructEntity_140DF8510(void*);
extern "C" Entity* ConstructEntity_140EB7120(void*);
extern "C" Entity* ConstructEntity_140F503F0(void*);
extern "C" Entity* ConstructEntity_140FD18C0(void*);
extern "C" Entity* ConstructEntity_140FBF470(void*);
extern "C" Entity* ConstructEntity_140FB17F0(void*);
extern "C" Entity* ConstructEntity_14103A250(void*);

// @decomp va=0x140bc18f0 symbol=CreateServerEntity_140BC18F0 status=cleaned name=CEntityFactory::CreateEntity_140BC18F0 subsys=particles
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140BC18F0(void*, const char* name)
{
    void* storage = Allocate(0x1310);
    Entity* entity = storage ? ConstructEntity_140BC3AE0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140bc1ca0 symbol=CreateServerEntity_140BC1CA0 status=cleaned name=CEntityFactory::CreateEntity_140BC1CA0 subsys=particles
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140BC1CA0(void*, const char* name)
{
    void* storage = Allocate(0xbc0);
    Entity* entity = storage ? ConstructEntity_140B6E4F0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140c7af70 symbol=CreateServerEntity_140C7AF70 status=cleaned name=CEntityFactory::CreateEntity_140C7AF70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7AF70(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = storage ? ConstructEntity_140C31900(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140c7b1d0 symbol=CreateServerEntity_140C7B1D0 status=cleaned name=CEntityFactory::CreateEntity_140C7B1D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7B1D0(void*, const char* name)
{
    void* storage = Allocate(0x1620);
    Entity* entity = storage ? ConstructEntity_140C1EEC0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140c7b280 symbol=CreateServerEntity_140C7B280 status=cleaned name=CEntityFactory::CreateEntity_140C7B280 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7B280(void*, const char* name)
{
    void* storage = Allocate(0x15e0);
    Entity* entity = storage ? ConstructEntity_140C21900(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140c7b730 symbol=CreateServerEntity_140C7B730 status=cleaned name=CEntityFactory::CreateEntity_140C7B730 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7B730(void*, const char* name)
{
    void* storage = Allocate(0xc20);
    Entity* entity = storage ? ConstructEntity_140C81E60(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d0fe80 symbol=CreateServerEntity_140D0FE80 status=cleaned name=CEntityFactory::CreateEntity_140D0FE80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D0FE80(void*, const char* name)
{
    void* storage = Allocate(0x11f0);
    Entity* entity = storage ? ConstructEntity_140CC4A10(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d833b0 symbol=CreateServerEntity_140D833B0 status=cleaned name=CEntityFactory::CreateEntity_140D833B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D833B0(void*, const char* name)
{
    void* storage = Allocate(0xbe0);
    Entity* entity = storage ? ConstructEntity_140D73C40(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d845d0 symbol=CreateServerEntity_140D845D0 status=cleaned name=CEntityFactory::CreateEntity_140D845D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D845D0(void*, const char* name)
{
    void* storage = Allocate(0x11f0);
    Entity* entity = storage ? ConstructEntity_140D61B70(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d84a30 symbol=CreateServerEntity_140D84A30 status=cleaned name=CEntityFactory::CreateEntity_140D84A30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D84A30(void*, const char* name)
{
    void* storage = Allocate(0xc10);
    Entity* entity = storage ? ConstructEntity_140D858C0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d84cb0 symbol=CreateServerEntity_140D84CB0 status=cleaned name=CEntityFactory::CreateEntity_140D84CB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D84CB0(void*, const char* name)
{
    void* storage = Allocate(0xc50);
    Entity* entity = storage ? ConstructEntity_140D45E80(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d84fd0 symbol=CreateServerEntity_140D84FD0 status=cleaned name=CEntityFactory::CreateEntity_140D84FD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D84FD0(void*, const char* name)
{
    void* storage = Allocate(0xb50);
    Entity* entity = storage ? ConstructEntity_140D35AA0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d85220 symbol=CreateServerEntity_140D85220 status=cleaned name=CEntityFactory::CreateEntity_140D85220 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D85220(void*, const char* name)
{
    void* storage = Allocate(0xc50);
    Entity* entity = storage ? ConstructEntity_140D324F0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e57450 symbol=CreateServerEntity_140E57450 status=cleaned name=CEntityFactory::CreateEntity_140E57450 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E57450(void*, const char* name)
{
    void* storage = Allocate(0xd70);
    Entity* entity = storage ? ConstructEntity_140E32F80(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e574f0 symbol=CreateServerEntity_140E574F0 status=cleaned name=CEntityFactory::CreateEntity_140E574F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E574F0(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = storage ? ConstructEntity_140E31A20(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e58720 symbol=CreateServerEntity_140E58720 status=cleaned name=CEntityFactory::CreateEntity_140E58720 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58720(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = storage ? ConstructEntity_140E269A0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e58e00 symbol=CreateServerEntity_140E58E00 status=cleaned name=CEntityFactory::CreateEntity_140E58E00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58E00(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = storage ? ConstructEntity_140D8F1B0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e58f90 symbol=CreateServerEntity_140E58F90 status=cleaned name=CEntityFactory::CreateEntity_140E58F90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58F90(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = storage ? ConstructEntity_140E0D9C0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e593d0 symbol=CreateServerEntity_140E593D0 status=cleaned name=CEntityFactory::CreateEntity_140E593D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E593D0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = storage ? ConstructEntity_140E0AB50(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e59740 symbol=CreateServerEntity_140E59740 status=cleaned name=CEntityFactory::CreateEntity_140E59740 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59740(void*, const char* name)
{
    void* storage = Allocate(0xba0);
    Entity* entity = storage ? ConstructEntity_140E07BD0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e59c10 symbol=CreateServerEntity_140E59C10 status=cleaned name=CEntityFactory::CreateEntity_140E59C10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59C10(void*, const char* name)
{
    void* storage = Allocate(0xcc0);
    Entity* entity = storage ? ConstructEntity_140E03030(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e59cc0 symbol=CreateServerEntity_140E59CC0 status=cleaned name=CEntityFactory::CreateEntity_140E59CC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59CC0(void*, const char* name)
{
    void* storage = Allocate(0x1450);
    Entity* entity = storage ? ConstructEntity_140DFE030(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e59e80 symbol=CreateServerEntity_140E59E80 status=cleaned name=CEntityFactory::CreateEntity_140E59E80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59E80(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = storage ? ConstructEntity_140E0D910(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e5a0f0 symbol=CreateServerEntity_140E5A0F0 status=cleaned name=CEntityFactory::CreateEntity_140E5A0F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A0F0(void*, const char* name)
{
    void* storage = Allocate(0x13b0);
    Entity* entity = storage ? ConstructEntity_140DFB330(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e5a190 symbol=CreateServerEntity_140E5A190 status=cleaned name=CEntityFactory::CreateEntity_140E5A190 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A190(void*, const char* name)
{
    void* storage = Allocate(0x1210);
    Entity* entity = storage ? ConstructEntity_140C10CD0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e5a300 symbol=CreateServerEntity_140E5A300 status=cleaned name=CEntityFactory::CreateEntity_140E5A300 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A300(void*, const char* name)
{
    void* storage = Allocate(0x1330);
    Entity* entity = storage ? ConstructEntity_140DF8510(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140f35710 symbol=CreateServerEntity_140F35710 status=cleaned name=CEntityFactory::CreateEntity_140F35710 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140F35710(void*, const char* name)
{
    void* storage = Allocate(0x6650);
    Entity* entity = storage ? ConstructEntity_140EB7120(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140f51860 symbol=CreateServerEntity_140F51860 status=cleaned name=CEntityFactory::CreateEntity_140F51860 subsys=particles
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140F51860(void*, const char* name)
{
    void* storage = Allocate(0x66b0);
    Entity* entity = storage ? ConstructEntity_140F503F0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140fdf140 symbol=CreateServerEntity_140FDF140 status=cleaned name=CEntityFactory::CreateEntity_140FDF140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140FDF140(void*, const char* name)
{
    void* storage = Allocate(0x1160);
    Entity* entity = storage ? ConstructEntity_140FD18C0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140fdf560 symbol=CreateServerEntity_140FDF560 status=cleaned name=CEntityFactory::CreateEntity_140FDF560 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140FDF560(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = storage ? ConstructEntity_140FBF470(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140fdf6c0 symbol=CreateServerEntity_140FDF6C0 status=cleaned name=CEntityFactory::CreateEntity_140FDF6C0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140FDF6C0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = storage ? ConstructEntity_140FB17F0(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x14103d070 symbol=CreateServerEntity_14103D070 status=cleaned name=CEntityFactory::CreateEntity_14103D070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateServerEntity_14103D070(void*, const char* name)
{
    void* storage = Allocate(0x6730);
    Entity* entity = storage ? ConstructEntity_14103A250(storage) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
