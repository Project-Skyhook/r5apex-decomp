// @decomp-flags /volatile:iso
// CEntityFactory creation thunks for derived server entity classes with custom vtables.
#include <intrin.h>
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

// Keep the allocation and the object pointer distinct across the constructor.
static FORCEINLINE Entity* AsEntity(void* storage)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}

extern "C" Entity* ConstructEntity_140B6E4F0(void*);
extern "C" Entity* ConstructEntity_140C21900(void*);
extern "C" Entity* ConstructEntity_140C31900(void*);
extern "C" Entity* ConstructEntity_140C81E60(void*);
extern "C" Entity* ConstructEntity_140CC4A10(void*);
extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
extern "C" Entity* ConstructEntity_140D03E00(void*);
extern "C" Entity* ConstructEntity_140D2C680(void*);
extern "C" Entity* ConstructEntity_140D61B70(void*);
extern "C" Entity* ConstructEntity_140D858C0(void*);
extern "C" Entity* ConstructEntity_140D8F1B0(void*);
extern "C" Entity* ConstructEntity_140DF8510(void*);
extern "C" Entity* ConstructEntity_140E07BD0(void*);
extern "C" Entity* ConstructEntity_140E0D910(void*);
extern "C" Entity* ConstructEntity_140E0D9C0(void*);
extern "C" Entity* ConstructEntity_140E269A0(void*);
extern "C" Entity* ConstructEntity_140E31A20(void*);
extern "C" Entity* ConstructEntity_140EB7120(void*);
extern "C" Entity* ConstructEntity_140EC3380(void*);
extern "C" Entity* ConstructEntity_140EF2F20(void*);
extern "C" Entity* ConstructEntity_140FA9F40(void*);
extern "C" Entity::Methods g_methods_1414D63B8;
extern "C" Entity::Methods g_methods_1414D6570;
extern "C" Entity::Methods g_methods_1414D6E68;
extern "C" Entity::Methods g_methods_1414D7820;
extern "C" Entity::Methods g_methods_1414D8A18;
extern "C" Entity::Methods g_methods_1414DA970;
extern "C" Entity::Methods g_methods_1414EB410;
extern "C" Entity::Methods g_methods_1414EC0D8;
extern "C" Entity::Methods g_methods_1414EDEB0;
extern "C" Entity::Methods g_methods_1414EFA50;
extern "C" Entity::Methods g_methods_1414F0450;
extern "C" Entity::Methods g_methods_1414F1898;
extern "C" Entity::Methods g_methods_1414F2C08;
extern "C" Entity::Methods g_methods_1414F3DC0;
extern "C" Entity::Methods g_methods_1414F46E0;
extern "C" Entity::Methods g_methods_1414F5A68;
extern "C" Entity::Methods g_methods_1414F7820;
extern "C" Entity::Methods g_methods_1414F80C0;
extern "C" Entity::Methods g_methods_1415166A0;
extern "C" Entity::Methods g_methods_141517948;
extern "C" Entity::Methods g_methods_1415183B0;
extern "C" Entity::Methods g_methods_141518D30;
extern "C" Entity::Methods g_methods_141518D70;
extern "C" Entity::Methods g_methods_14151A0B0;
extern "C" Entity::Methods g_methods_14151AAB8;
extern "C" Entity::Methods g_methods_14151B4C8;
extern "C" Entity::Methods g_methods_14151B4F8;
extern "C" Entity::Methods g_methods_14151CD38;
extern "C" Entity::Methods g_methods_14151D6F0;
extern "C" Entity::Methods g_methods_14151E048;
extern "C" Entity::Methods g_methods_14151E988;
extern "C" Entity::Methods g_methods_14151FAF0;
extern "C" Entity::Methods g_methods_141520458;
extern "C" Entity::Methods g_methods_141520EA8;
extern "C" Entity::Methods g_methods_141520F20;
extern "C" Entity::Methods g_methods_141521828;
extern "C" Entity::Methods g_methods_141522338;
extern "C" Entity::Methods g_methods_141522750;
extern "C" Entity::Methods g_methods_1415227A0;
extern "C" Entity::Methods g_methods_1415227F0;
extern "C" Entity::Methods g_methods_1415230E0;
extern "C" Entity::Methods g_methods_141524080;
extern "C" Entity::Methods g_methods_141524C08;
extern "C" Entity::Methods g_methods_1415254E0;
extern "C" Entity::Methods g_methods_141525530;
extern "C" Entity::Methods g_methods_141525DD0;
extern "C" Entity::Methods g_methods_141526670;
extern "C" Entity::Methods g_methods_141526F10;
extern "C" Entity::Methods g_methods_141526F30;
extern "C" Entity::Methods g_methods_141527F38;
extern "C" Entity::Methods g_methods_1415287F0;
extern "C" Entity::Methods g_methods_141528820;
extern "C" Entity::Methods g_methods_141529A20;
extern "C" Entity::Methods g_methods_14152B2C0;
extern "C" Entity::Methods g_methods_14152D960;
extern "C" Entity::Methods g_methods_14152E200;
extern "C" Entity::Methods g_methods_14152F100;
extern "C" Entity::Methods g_methods_14152F200;
extern "C" Entity::Methods g_methods_141531E08;
extern "C" Entity::Methods g_methods_1415326A8;
extern "C" Entity::Methods g_methods_141532F48;
extern "C" Entity::Methods g_methods_141532FA0;
extern "C" Entity::Methods g_methods_1415347C0;
extern "C" Entity::Methods g_methods_141535928;
extern "C" Entity::Methods g_methods_141536228;
extern "C" Entity::Methods g_methods_141536BD8;
extern "C" Entity::Methods g_methods_141538940;
extern "C" Entity::Methods g_methods_14153B080;
extern "C" Entity::Methods g_methods_14153C3F8;
extern "C" Entity::Methods g_methods_14153CE68;
extern "C" Entity::Methods g_methods_14153D788;
extern "C" Entity::Methods g_methods_14153D828;
extern "C" Entity::Methods g_methods_14153E278;
extern "C" Entity::Methods g_methods_14153F898;
extern "C" Entity::Methods g_methods_141540268;
extern "C" Entity::Methods g_methods_141540B90;
extern "C" Entity::Methods g_methods_141541F50;
extern "C" Entity::Methods g_methods_141542820;
extern "C" Entity::Methods g_methods_141543190;
extern "C" Entity::Methods g_methods_141543B08;
extern "C" Entity::Methods g_methods_141544E18;
extern "C" Entity::Methods g_methods_1415457A8;
extern "C" Entity::Methods g_methods_141547288;
extern "C" Entity::Methods g_methods_141548598;
extern "C" Entity::Methods g_methods_141548EA0;
extern "C" Entity::Methods g_methods_141549860;
extern "C" Entity::Methods g_methods_141549988;
extern "C" Entity::Methods g_methods_14154A280;
extern "C" Entity::Methods g_methods_14154B3E0;
extern "C" Entity::Methods g_methods_14154C578;
extern "C" Entity::Methods g_methods_14154E338;
extern "C" Entity::Methods g_methods_14154EBD8;
extern "C" Entity::Methods g_methods_141551048;
extern "C" Entity::Methods g_methods_1415518E8;
extern "C" Entity::Methods g_methods_141553DF0;
extern "C" Entity::Methods g_methods_1415547A0;
extern "C" Entity::Methods g_methods_141555080;
extern "C" Entity::Methods g_methods_141555990;
extern "C" Entity::Methods g_methods_141556C38;
extern "C" Entity::Methods g_methods_141557DD8;
extern "C" Entity::Methods g_methods_141558678;
extern "C" Entity::Methods g_methods_14155A1A8;
extern "C" Entity::Methods g_methods_14155C840;
extern "C" Entity::Methods g_methods_14155D1C8;
extern "C" Entity::Methods g_methods_14155DB98;
extern "C" Entity::Methods g_methods_14155E468;
extern "C" Entity::Methods g_methods_14155ED10;
extern "C" Entity::Methods g_methods_14155F6A0;
extern "C" Entity::Methods g_methods_14155FF80;
extern "C" Entity::Methods g_methods_141561A38;
extern "C" Entity::Methods g_methods_141562C90;
extern "C" Entity::Methods g_methods_141563578;
extern "C" Entity::Methods g_methods_1415649B0;
extern "C" Entity::Methods g_methods_141565260;
extern "C" Entity::Methods g_methods_141592858;
extern "C" Entity::Methods g_methods_141593268;
extern "C" Entity::Methods g_methods_141593B08;
extern "C" Entity::Methods g_methods_1415963A8;
extern "C" Entity::Methods g_methods_141596518;
extern "C" Entity::Methods g_methods_141596E20;
extern "C" Entity::Methods g_methods_141597050;
extern "C" Entity::Methods g_methods_14159A518;
extern "C" Entity::Methods g_methods_1415A1130;
extern "C" Entity::Methods g_methods_1415A3FF8;
extern "C" Entity::Methods g_methods_1415A55C8;
extern "C" Entity::Methods g_methods_1415A5FC0;
extern "C" Entity::Methods g_methods_1415A73E0;
extern "C" Entity::Methods g_methods_1415A8650;
extern "C" Entity::Methods g_methods_1415AC420;
extern "C" Entity::Methods g_methods_1415AC470;
extern "C" Entity::Methods g_methods_1415AD370;
extern "C" Entity::Methods g_methods_1415AD3C0;
extern "C" Entity::Methods g_methods_1415AD438;
extern "C" Entity::Methods g_methods_1415AE338;
extern "C" Entity::Methods g_methods_1415AF238;
extern "C" Entity::Methods g_methods_1415AF268;
extern "C" Entity::Methods g_methods_1415AF298;

// @decomp va=0x140bc1ac0 symbol=ServerFactory_CreateDerived_140BC1AC0 status=cleaned name=CEntityFactory::CreateDerived_140BC1AC0 subsys=particles
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140BC1AC0(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414D8A18;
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

// @decomp va=0x140bc1b90 symbol=ServerFactory_CreateDerived_140BC1B90 status=cleaned name=CEntityFactory::CreateDerived_140BC1B90 subsys=particles
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140BC1B90(void*, const char* name)
{
    void* storage = Allocate(0x13e0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140DF8510(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414D6E68;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = &g_methods_1414D63B8;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1360) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1368) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x1370) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x1378) = -1;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x13c8) = -1;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x13d4) = -1;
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

// @decomp va=0x140bc1d40 symbol=ServerFactory_CreateDerived_140BC1D40 status=cleaned name=CEntityFactory::CreateDerived_140BC1D40 subsys=particles
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140BC1D40(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414D7820;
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

// @decomp va=0x140bc1e00 symbol=ServerFactory_CreateDerived_140BC1E00 status=cleaned name=CEntityFactory::CreateDerived_140BC1E00 subsys=particles
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140BC1E00(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414D6570;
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

// @decomp va=0x140c7aeb0 symbol=ServerFactory_CreateDerived_140C7AEB0 status=cleaned name=CEntityFactory::CreateDerived_140C7AEB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7AEB0(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140C31900(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414EDEB0;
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

// @decomp va=0x140c7b020 symbol=ServerFactory_CreateDerived_140C7B020 status=cleaned name=CEntityFactory::CreateDerived_140C7B020 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B020(void*, const char* name)
{
    void* storage = Allocate(0x1130);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F2C08;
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

// @decomp va=0x140c7b0f0 symbol=ServerFactory_CreateDerived_140C7B0F0 status=cleaned name=CEntityFactory::CreateDerived_140C7B0F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B0F0(void*, const char* name)
{
    void* storage = Allocate(0x15f0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140C21900(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414EC0D8;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = &g_methods_1414F5A68;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x13b0) = &g_methods_1414EB410;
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

// @decomp va=0x140c7b330 symbol=ServerFactory_CreateDerived_140C7B330 status=cleaned name=CEntityFactory::CreateDerived_140C7B330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B330(void*, const char* name)
{
    void* storage = Allocate(0xc20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140C81E60(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F46E0;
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

// @decomp va=0x140c7b3f0 symbol=ServerFactory_CreateDerived_140C7B3F0 status=cleaned name=CEntityFactory::CreateDerived_140C7B3F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B3F0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F0450;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb3c) = -1;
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

// @decomp va=0x140c7b4b0 symbol=ServerFactory_CreateDerived_140C7B4B0 status=cleaned name=CEntityFactory::CreateDerived_140C7B4B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B4B0(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414EFA50;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb60) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb68) = -1;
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

// @decomp va=0x140c7b580 symbol=ServerFactory_CreateDerived_140C7B580 status=cleaned name=CEntityFactory::CreateDerived_140C7B580 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B580(void*, const char* name)
{
    void* storage = Allocate(0xbc0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F3DC0;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xba0) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xba8) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbb0) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbb8) = -1;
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

// @decomp va=0x140c7b660 symbol=ServerFactory_CreateDerived_140C7B660 status=cleaned name=CEntityFactory::CreateDerived_140C7B660 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C7B660(void*, const char* name)
{
    void* storage = Allocate(0xbc0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F1898;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xba8) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbb0) = -1;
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

// @decomp va=0x140c954e0 symbol=ServerFactory_CreateDerived_140C954E0 status=cleaned name=CEntityFactory::CreateDerived_140C954E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C954E0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        *reinterpret_cast<u8 volatile*>(reinterpret_cast<u8*>(entity) + 0xb30) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F7820;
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

// @decomp va=0x140c955b0 symbol=ServerFactory_CreateDerived_140C955B0 status=cleaned name=CEntityFactory::CreateDerived_140C955B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140C955B0(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1414F80C0;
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

// @decomp va=0x140d82f60 symbol=ServerFactory_CreateDerived_140D82F60 status=cleaned name=CEntityFactory::CreateDerived_140D82F60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D82F60(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415166A0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb48) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb5c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = &g_methods_1414DA970;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb38) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb3c) = 1;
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

// @decomp va=0x140d83060 symbol=ServerFactory_CreateDerived_140D83060 status=cleaned name=CEntityFactory::CreateDerived_140D83060 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83060(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141525DD0;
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

// @decomp va=0x140d83120 symbol=ServerFactory_CreateDerived_140D83120 status=cleaned name=CEntityFactory::CreateDerived_140D83120 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83120(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141527F38;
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

// @decomp va=0x140d831e0 symbol=ServerFactory_CreateDerived_140D831E0 status=cleaned name=CEntityFactory::CreateDerived_140D831E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D831E0(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb48) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb5c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = &g_methods_1414DA970;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415347C0;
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

// @decomp va=0x140d832c0 symbol=ServerFactory_CreateDerived_140D832C0 status=cleaned name=CEntityFactory::CreateDerived_140D832C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D832C0(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152F200;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb48) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb5c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = &g_methods_1414DA970;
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

// @decomp va=0x140d83470 symbol=ServerFactory_CreateDerived_140D83470 status=cleaned name=CEntityFactory::CreateDerived_140D83470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83470(void*, const char* name)
{
    void* storage = Allocate(0x6a90);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EF2F20(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141529A20;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_14151B4C8;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_141521828;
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

// @decomp va=0x140d83750 symbol=ServerFactory_CreateDerived_140D83750 status=cleaned name=CEntityFactory::CreateDerived_140D83750 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83750(void*, const char* name)
{
    void* storage = Allocate(0x6aa0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D2C680(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141526F30;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_14151A0B0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415254E0;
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

// @decomp va=0x140d83830 symbol=ServerFactory_CreateDerived_140D83830 status=cleaned name=CEntityFactory::CreateDerived_140D83830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83830(void*, const char* name)
{
    void* storage = Allocate(0x6a00);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EC3380(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152E200;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_141520F20;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_141520EA8;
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

// @decomp va=0x140d83900 symbol=ServerFactory_CreateDerived_140D83900 status=cleaned name=CEntityFactory::CreateDerived_140D83900 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83900(void*, const char* name)
{
    void* storage = Allocate(0x6aa0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D2C680(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415230E0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_141532F48;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415227A0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x6a90) = -1;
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

// @decomp va=0x140d839e0 symbol=ServerFactory_CreateDerived_140D839E0 status=cleaned name=CEntityFactory::CreateDerived_140D839E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D839E0(void*, const char* name)
{
    void* storage = Allocate(0x6a00);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EC3380(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141532FA0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_1415287F0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_141522750;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x69f4) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x69f8) = -1;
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

// @decomp va=0x140d83cf0 symbol=ServerFactory_CreateDerived_140D83CF0 status=cleaned name=CEntityFactory::CreateDerived_140D83CF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83CF0(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152D960;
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

// @decomp va=0x140d83db0 symbol=ServerFactory_CreateDerived_140D83DB0 status=cleaned name=CEntityFactory::CreateDerived_140D83DB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83DB0(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141517948;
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

// @decomp va=0x140d83e70 symbol=ServerFactory_CreateDerived_140D83E70 status=cleaned name=CEntityFactory::CreateDerived_140D83E70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83E70(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141525530;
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

// @decomp va=0x140d83f30 symbol=ServerFactory_CreateDerived_140D83F30 status=cleaned name=CEntityFactory::CreateDerived_140D83F30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D83F30(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151E988;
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

// @decomp va=0x140d84000 symbol=ServerFactory_CreateDerived_140D84000 status=cleaned name=CEntityFactory::CreateDerived_140D84000 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84000(void*, const char* name)
{
    void* storage = Allocate(0xcb0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415326A8;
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

// @decomp va=0x140d840d0 symbol=ServerFactory_CreateDerived_140D840D0 status=cleaned name=CEntityFactory::CreateDerived_140D840D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D840D0(void*, const char* name)
{
    void* storage = Allocate(0xb60);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141520458;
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

// @decomp va=0x140d841a0 symbol=ServerFactory_CreateDerived_140D841A0 status=cleaned name=CEntityFactory::CreateDerived_140D841A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D841A0(void*, const char* name)
{
    void* storage = Allocate(0x1200);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141518D70;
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

// @decomp va=0x140d84260 symbol=ServerFactory_CreateDerived_140D84260 status=cleaned name=CEntityFactory::CreateDerived_140D84260 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84260(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151D6F0;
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

// @decomp va=0x140d84450 symbol=ServerFactory_CreateDerived_140D84450 status=cleaned name=CEntityFactory::CreateDerived_140D84450 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84450(void*, const char* name)
{
    void* storage = Allocate(0x1210);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415183B0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x1200) = -1;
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

// @decomp va=0x140d84510 symbol=ServerFactory_CreateDerived_140D84510 status=cleaned name=CEntityFactory::CreateDerived_140D84510 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84510(void*, const char* name)
{
    void* storage = Allocate(0x1200);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D61B70(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141524080;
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

// @decomp va=0x140d847a0 symbol=ServerFactory_CreateDerived_140D847A0 status=cleaned name=CEntityFactory::CreateDerived_140D847A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D847A0(void*, const char* name)
{
    void* storage = Allocate(0x11c0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D858C0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141524C08;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = &g_methods_14152F100;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xc18) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xc24) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc20) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xc30) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc2c) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xc3c) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc38) = 0;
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

// @decomp va=0x140d848a0 symbol=ServerFactory_CreateDerived_140D848A0 status=cleaned name=CEntityFactory::CreateDerived_140D848A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D848A0(void*, const char* name)
{
    void* storage = Allocate(0x11f0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151AAB8;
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

// @decomp va=0x140d84970 symbol=ServerFactory_CreateDerived_140D84970 status=cleaned name=CEntityFactory::CreateDerived_140D84970 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84970(void*, const char* name)
{
    void* storage = Allocate(0xc10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D858C0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151FAF0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = &g_methods_141522338;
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

// @decomp va=0x140d84be0 symbol=ServerFactory_CreateDerived_140D84BE0 status=cleaned name=CEntityFactory::CreateDerived_140D84BE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84BE0(void*, const char* name)
{
    void* storage = Allocate(0xb60);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141531E08;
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

// @decomp va=0x140d84d50 symbol=ServerFactory_CreateDerived_140D84D50 status=cleaned name=CEntityFactory::CreateDerived_140D84D50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84D50(void*, const char* name)
{
    void* storage = Allocate(0xb60);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141528820;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = &g_methods_141518D30;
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

// @decomp va=0x140d84e10 symbol=ServerFactory_CreateDerived_140D84E10 status=cleaned name=CEntityFactory::CreateDerived_140D84E10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84E10(void*, const char* name)
{
    void* storage = Allocate(0xc10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140B6E4F0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415227F0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xbf0) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc00) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc04) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xbe8) = &g_methods_1414DA970;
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

// @decomp va=0x140d84ef0 symbol=ServerFactory_CreateDerived_140D84EF0 status=cleaned name=CEntityFactory::CreateDerived_140D84EF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D84EF0(void*, const char* name)
{
    void* storage = Allocate(0xc50);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140B6E4F0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151E048;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc28) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc38) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xc3c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xc20) = &g_methods_1414DA970;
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

// @decomp va=0x140d85150 symbol=ServerFactory_CreateDerived_140D85150 status=cleaned name=CEntityFactory::CreateDerived_140D85150 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D85150(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151B4F8;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb14) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb1c) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb24) = 0;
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

// @decomp va=0x140d852c0 symbol=ServerFactory_CreateDerived_140D852C0 status=cleaned name=CEntityFactory::CreateDerived_140D852C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D852C0(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141526670;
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

// @decomp va=0x140d85380 symbol=ServerFactory_CreateDerived_140D85380 status=cleaned name=CEntityFactory::CreateDerived_140D85380 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D85380(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152B2C0;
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

// @decomp va=0x140d85440 symbol=ServerFactory_CreateDerived_140D85440 status=cleaned name=CEntityFactory::CreateDerived_140D85440 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140D85440(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151CD38;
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

// @decomp va=0x140e57260 symbol=ServerFactory_CreateDerived_140E57260 status=cleaned name=CEntityFactory::CreateDerived_140E57260 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57260(void*, const char* name)
{
    void* storage = Allocate(0x1290);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153D828;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f4) = 0;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f8) = -1;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1200) = -1;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1218) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1220) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0x1268) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x1270) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x1284) = -1;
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

// @decomp va=0x140e57370 symbol=ServerFactory_CreateDerived_140E57370 status=cleaned name=CEntityFactory::CreateDerived_140E57370 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57370(void*, const char* name)
{
    void* storage = Allocate(0xd40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E31A20(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155A1A8;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd20) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd28) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd30) = 0;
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

// @decomp va=0x140e57590 symbol=ServerFactory_CreateDerived_140E57590 status=cleaned name=CEntityFactory::CreateDerived_140E57590 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57590(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141556C38;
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

// @decomp va=0x140e57650 symbol=ServerFactory_CreateDerived_140E57650 status=cleaned name=CEntityFactory::CreateDerived_140E57650 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57650(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153C3F8;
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

// @decomp va=0x140e57710 symbol=ServerFactory_CreateDerived_140E57710 status=cleaned name=CEntityFactory::CreateDerived_140E57710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57710(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcfc) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = &g_methods_1414DA970;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141544E18;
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

// @decomp va=0x140e577f0 symbol=ServerFactory_CreateDerived_140E577F0 status=cleaned name=CEntityFactory::CreateDerived_140E577F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E577F0(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcfc) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = &g_methods_1414DA970;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141555080;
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

// @decomp va=0x140e578d0 symbol=ServerFactory_CreateDerived_140E578D0 status=cleaned name=CEntityFactory::CreateDerived_140E578D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E578D0(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14154C578;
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

// @decomp va=0x140e57990 symbol=ServerFactory_CreateDerived_140E57990 status=cleaned name=CEntityFactory::CreateDerived_140E57990 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57990(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155ED10;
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

// @decomp va=0x140e57b60 symbol=ServerFactory_CreateDerived_140E57B60 status=cleaned name=CEntityFactory::CreateDerived_140E57B60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57B60(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb18) = 0x718c7;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14154A280;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = &g_methods_14153D788;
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

// @decomp va=0x140e57c30 symbol=ServerFactory_CreateDerived_140E57C30 status=cleaned name=CEntityFactory::CreateDerived_140E57C30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57C30(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141540B90;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xd00) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xd10) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xd14) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = &g_methods_141526F10;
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

// @decomp va=0x140e57d20 symbol=ServerFactory_CreateDerived_140E57D20 status=cleaned name=CEntityFactory::CreateDerived_140E57D20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57D20(void*, const char* name)
{
    void* storage = Allocate(0xb90);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155FF80;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = -1;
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

// @decomp va=0x140e57df0 symbol=ServerFactory_CreateDerived_140E57DF0 status=cleaned name=CEntityFactory::CreateDerived_140E57DF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57DF0(void*, const char* name)
{
    void* storage = Allocate(0xbb0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141553DF0;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb90) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xba0) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xba4) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb88) = &g_methods_1414DA970;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = 0x42b40000;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb5c) = 0x3f800000;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb60) = 0x42200000;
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

// @decomp va=0x140e57f00 symbol=ServerFactory_CreateDerived_140E57F00 status=cleaned name=CEntityFactory::CreateDerived_140E57F00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57F00(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141557DD8;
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

// @decomp va=0x140e57fc0 symbol=ServerFactory_CreateDerived_140E57FC0 status=cleaned name=CEntityFactory::CreateDerived_140E57FC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E57FC0(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141542820;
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

// @decomp va=0x140e58090 symbol=ServerFactory_CreateDerived_140E58090 status=cleaned name=CEntityFactory::CreateDerived_140E58090 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58090(void*, const char* name)
{
    void* storage = Allocate(0xcf0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141535928;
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

// @decomp va=0x140e58150 symbol=ServerFactory_CreateDerived_140E58150 status=cleaned name=CEntityFactory::CreateDerived_140E58150 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58150(void*, const char* name)
{
    void* storage = Allocate(0xd00);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153E278;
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

// @decomp va=0x140e58340 symbol=ServerFactory_CreateDerived_140E58340 status=cleaned name=CEntityFactory::CreateDerived_140E58340 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58340(void*, const char* name)
{
    void* storage = Allocate(0xd10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcfc) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = &g_methods_1414DA970;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415457A8;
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

// @decomp va=0x140e58420 symbol=ServerFactory_CreateDerived_140E58420 status=cleaned name=CEntityFactory::CreateDerived_140E58420 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58420(void*, const char* name)
{
    void* storage = Allocate(0xd10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415518E8;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcfc) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = &g_methods_1414DA970;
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

// @decomp va=0x140e58640 symbol=ServerFactory_CreateDerived_140E58640 status=cleaned name=CEntityFactory::CreateDerived_140E58640 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58640(void*, const char* name)
{
    void* storage = Allocate(0xd10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141540268;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xcfc) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = &g_methods_1414DA970;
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

// @decomp va=0x140e587d0 symbol=ServerFactory_CreateDerived_140E587D0 status=cleaned name=CEntityFactory::CreateDerived_140E587D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E587D0(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153CE68;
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

// @decomp va=0x140e58890 symbol=ServerFactory_CreateDerived_140E58890 status=cleaned name=CEntityFactory::CreateDerived_140E58890 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58890(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141548EA0;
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

// @decomp va=0x140e58950 symbol=ServerFactory_CreateDerived_140E58950 status=cleaned name=CEntityFactory::CreateDerived_140E58950 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58950(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155DB98;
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

// @decomp va=0x140e58a10 symbol=ServerFactory_CreateDerived_140E58A10 status=cleaned name=CEntityFactory::CreateDerived_140E58A10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58A10(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141548598;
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

// @decomp va=0x140e58ad0 symbol=ServerFactory_CreateDerived_140E58AD0 status=cleaned name=CEntityFactory::CreateDerived_140E58AD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58AD0(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153F898;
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

// @decomp va=0x140e58b90 symbol=ServerFactory_CreateDerived_140E58B90 status=cleaned name=CEntityFactory::CreateDerived_140E58B90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58B90(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141555990;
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

// @decomp va=0x140e58c50 symbol=ServerFactory_CreateDerived_140E58C50 status=cleaned name=CEntityFactory::CreateDerived_140E58C50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58C50(void*, const char* name)
{
    void* storage = Allocate(0x2350);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141549988;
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

// @decomp va=0x140e58d20 symbol=ServerFactory_CreateDerived_140E58D20 status=cleaned name=CEntityFactory::CreateDerived_140E58D20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58D20(void*, const char* name)
{
    void* storage = Allocate(0x2380);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D8F1B0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141536BD8;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x2358) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x2368) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x236c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x2350) = &g_methods_1414DA970;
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

// @decomp va=0x140e58ed0 symbol=ServerFactory_CreateDerived_140E58ED0 status=cleaned name=CEntityFactory::CreateDerived_140E58ED0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E58ED0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D9C0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14154B3E0;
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

// @decomp va=0x140e59030 symbol=ServerFactory_CreateDerived_140E59030 status=cleaned name=CEntityFactory::CreateDerived_140E59030 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E59030(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155F6A0;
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

// @decomp va=0x140e590f0 symbol=ServerFactory_CreateDerived_140E590F0 status=cleaned name=CEntityFactory::CreateDerived_140E590F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E590F0(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141563578;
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

// @decomp va=0x140e591b0 symbol=ServerFactory_CreateDerived_140E591B0 status=cleaned name=CEntityFactory::CreateDerived_140E591B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E591B0(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14154E338;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = 0;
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

// @decomp va=0x140e59580 symbol=ServerFactory_CreateDerived_140E59580 status=cleaned name=CEntityFactory::CreateDerived_140E59580 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E59580(void*, const char* name)
{
    void* storage = Allocate(0xda0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E269A0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141558678;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xce0) = -1;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xd70) = -1;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd78) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd80) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xd88) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xd90) = 0;
        *reinterpret_cast<u8 volatile*>(reinterpret_cast<u8*>(entity) + 0xcf0) = 0;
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

// @decomp va=0x140e59680 symbol=ServerFactory_CreateDerived_140E59680 status=cleaned name=CEntityFactory::CreateDerived_140E59680 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E59680(void*, const char* name)
{
    void* storage = Allocate(0xba0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E07BD0(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415547A0;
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

// @decomp va=0x140e597e0 symbol=ServerFactory_CreateDerived_140E597E0 status=cleaned name=CEntityFactory::CreateDerived_140E597E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E597E0(void*, const char* name)
{
    void* storage = Allocate(0xbb0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E07BD0(entity);
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xba0) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141562C90;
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

// @decomp va=0x140e59b40 symbol=ServerFactory_CreateDerived_140E59B40 status=cleaned name=CEntityFactory::CreateDerived_140E59B40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E59B40(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D03E00(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141551048;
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

// @decomp va=0x140e5a030 symbol=ServerFactory_CreateDerived_140E5A030 status=cleaned name=CEntityFactory::CreateDerived_140E5A030 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5A030(void*, const char* name)
{
    void* storage = Allocate(0x1370);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140DF8510(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155D1C8;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = &g_methods_141549860;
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

// @decomp va=0x140e5a240 symbol=ServerFactory_CreateDerived_140E5A240 status=cleaned name=CEntityFactory::CreateDerived_140E5A240 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5A240(void*, const char* name)
{
    void* storage = Allocate(0x1330);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140DF8510(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141543B08;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = &g_methods_141565260;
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

// @decomp va=0x140e5a3a0 symbol=ServerFactory_CreateDerived_140E5A3A0 status=cleaned name=CEntityFactory::CreateDerived_140E5A3A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5A3A0(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141538940;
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

// @decomp va=0x140e5a790 symbol=ServerFactory_CreateDerived_140E5A790 status=cleaned name=CEntityFactory::CreateDerived_140E5A790 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5A790(void*, const char* name)
{
    void* storage = Allocate(0xc00);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u8 volatile*>(reinterpret_cast<u8*>(entity) + 0x63c) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155E468;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb90) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb98) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xba0) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xba8) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbb0) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbb8) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xbc0) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xbc8) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xbd8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xbe8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xbec) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xbd0) = &g_methods_1414DA970;
    }
    else
    {
        entity = nullptr;
    }

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140e5a9e0 symbol=ServerFactory_CreateDerived_140E5A9E0 status=cleaned name=CEntityFactory::CreateDerived_140E5A9E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5A9E0(void*, const char* name)
{
    void* storage = Allocate(0xb70);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141536228;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb20) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb28) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb30) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb38) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb48) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb58) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb5c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = &g_methods_1414DA970;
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

// @decomp va=0x140e5ac50 symbol=ServerFactory_CreateDerived_140E5AC50 status=cleaned name=CEntityFactory::CreateDerived_140E5AC50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5AC50(void*, const char* name)
{
    void* storage = Allocate(0x2750);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415649B0;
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

// @decomp va=0x140e5ad10 symbol=ServerFactory_CreateDerived_140E5AD10 status=cleaned name=CEntityFactory::CreateDerived_140E5AD10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5AD10(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14154EBD8;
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

// @decomp va=0x140e5add0 symbol=ServerFactory_CreateDerived_140E5ADD0 status=cleaned name=CEntityFactory::CreateDerived_140E5ADD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5ADD0(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141547288;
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

// @decomp va=0x140e5b0b0 symbol=ServerFactory_CreateDerived_140E5B0B0 status=cleaned name=CEntityFactory::CreateDerived_140E5B0B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5B0B0(void*, const char* name)
{
    void* storage = Allocate(0x11f0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14155C840;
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

// @decomp va=0x140e5b170 symbol=ServerFactory_CreateDerived_140E5B170 status=cleaned name=CEntityFactory::CreateDerived_140E5B170 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5B170(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141543190;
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

// @decomp va=0x140e5b230 symbol=ServerFactory_CreateDerived_140E5B230 status=cleaned name=CEntityFactory::CreateDerived_140E5B230 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5B230(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14153B080;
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

// @decomp va=0x140e5b2f0 symbol=ServerFactory_CreateDerived_140E5B2F0 status=cleaned name=CEntityFactory::CreateDerived_140E5B2F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5B2F0(void*, const char* name)
{
    void* storage = Allocate(0xb60);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E0D910(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141561A38;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb24) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb28) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb38) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb48) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb4c) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0xb30) = &g_methods_1414DA970;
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

// @decomp va=0x140e5b540 symbol=ServerFactory_CreateDerived_140E5B540 status=cleaned name=CEntityFactory::CreateDerived_140E5B540 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140E5B540(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u8*>(reinterpret_cast<u8*>(entity) + 0x63c) = 0;
        entity->methods = &g_methods_141541F50;
        *reinterpret_cast<s64*>(reinterpret_cast<u8*>(entity) + 0xb10) = -1;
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

// @decomp va=0x140f35000 symbol=ServerFactory_CreateDerived_140F35000 status=cleaned name=CEntityFactory::CreateDerived_140F35000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F35000(void*, const char* name)
{
    void* storage = Allocate(0x6660);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EB7120(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141593B08;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_141596E20;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415963A8;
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

// @decomp va=0x140f350d0 symbol=ServerFactory_CreateDerived_140F350D0 status=cleaned name=CEntityFactory::CreateDerived_140F350D0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F350D0(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D03E00(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141592858;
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

// @decomp va=0x140f35190 symbol=ServerFactory_CreateDerived_140F35190 status=cleaned name=CEntityFactory::CreateDerived_140F35190 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F35190(void*, const char* name)
{
    void* storage = Allocate(0xb60);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D03E00(entity);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x5e0) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141593268;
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

// @decomp va=0x140f35390 symbol=ServerFactory_CreateDerived_140F35390 status=cleaned name=CEntityFactory::CreateDerived_140F35390 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F35390(void*, const char* name)
{
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141597050;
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

// @decomp va=0x140f35550 symbol=ServerFactory_CreateDerived_140F35550 status=cleaned name=CEntityFactory::CreateDerived_140F35550 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F35550(void*, const char* name)
{
    void* storage = Allocate(0xb50);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u8 volatile*>(reinterpret_cast<u8*>(entity) + 0x63c) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141596518;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb18) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb20) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb28) = 0;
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

// @decomp va=0x140f35630 symbol=ServerFactory_CreateDerived_140F35630 status=cleaned name=CEntityFactory::CreateDerived_140F35630 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140F35630(void*, const char* name)
{
    void* storage = Allocate(0xb20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140D03E00(entity);
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xb14) = 0;
        entity->methods = &g_methods_14159A518;
        *reinterpret_cast<u8*>(reinterpret_cast<u8*>(entity) + 0x63c) = 0;
        reinterpret_cast<u8*>(entity)[0xb18] = 0;
        reinterpret_cast<u8*>(entity)[0xb19] = 1;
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

// @decomp va=0x140fdf480 symbol=ServerFactory_CreateDerived_140FDF480 status=cleaned name=CEntityFactory::CreateDerived_140FDF480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDF480(void*, const char* name)
{
    void* storage = Allocate(0x2510);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140FA9F40(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A5FC0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x24d8) = 0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x24e8) = -1;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0x24ec) = 0;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x24d0) = &g_methods_1414DA970;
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

// @decomp va=0x140fdf760 symbol=ServerFactory_CreateDerived_140FDF760 status=cleaned name=CEntityFactory::CreateDerived_140FDF760 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDF760(void*, const char* name)
{
    void* storage = Allocate(0x1200);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A3FF8;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = -1;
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

// @decomp va=0x140fdf820 symbol=ServerFactory_CreateDerived_140FDF820 status=cleaned name=CEntityFactory::CreateDerived_140FDF820 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDF820(void*, const char* name)
{
    void* storage = Allocate(0xb50);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = 1;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A8650;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb28) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb30) = 0;
        *reinterpret_cast<u64 volatile*>(reinterpret_cast<u8*>(entity) + 0xb38) = 0;
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb40) = 0;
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

// @decomp va=0x140fdf900 symbol=ServerFactory_CreateDerived_140FDF900 status=cleaned name=CEntityFactory::CreateDerived_140FDF900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDF900(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u32 volatile*>(reinterpret_cast<u8*>(entity) + 0xb10) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A1130;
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

// @decomp va=0x140fdf9d0 symbol=ServerFactory_CreateDerived_140FDF9D0 status=cleaned name=CEntityFactory::CreateDerived_140FDF9D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDF9D0(void*, const char* name)
{
    void* storage = Allocate(0x1240);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = -1;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A55C8;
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

// @decomp va=0x140fdfaa0 symbol=ServerFactory_CreateDerived_140FDFAA0 status=cleaned name=CEntityFactory::CreateDerived_140FDFAA0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_140FDFAA0(void*, const char* name)
{
    void* storage = Allocate(0x1220);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CC4A10(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415A73E0;
        *reinterpret_cast<s32 volatile*>(reinterpret_cast<u8*>(entity) + 0x11f0) = -1;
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

// @decomp va=0x14102d400 symbol=ServerFactory_CreateDerived_14102D400 status=cleaned name=CEntityFactory::CreateDerived_14102D400 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_14102D400(void*, const char* name)
{
    void* storage = Allocate(0x6aa0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EF2F20(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415AC470;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_1415AF238;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415AC420;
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

// @decomp va=0x14102d4d0 symbol=ServerFactory_CreateDerived_14102D4D0 status=cleaned name=CEntityFactory::CreateDerived_14102D4D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_14102D4D0(void*, const char* name)
{
    void* storage = Allocate(0x6a90);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EF2F20(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415AE338;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_1415AF298;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415AD370;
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

// @decomp va=0x14102d5a0 symbol=ServerFactory_CreateDerived_14102D5A0 status=cleaned name=CEntityFactory::CreateDerived_14102D5A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerFactory_CreateDerived_14102D5A0(void*, const char* name)
{
    void* storage = Allocate(0x6aa0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140EF2F20(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_1415AD438;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5960) = &g_methods_1415AF268;
        *reinterpret_cast<Entity::Methods* volatile*>(reinterpret_cast<u8*>(entity) + 0x5968) = &g_methods_1415AD3C0;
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
