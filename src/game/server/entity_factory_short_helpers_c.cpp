// @decomp-flags /d2ssa-cfg-question- /d2build-cmov-
#include "tier0/platform.h"

extern "C" u8* CreateEntity_140C81A00();

// @decomp va=0x140c7b900 symbol=EntityFactory_Create_C7B900 status=matched name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_C7B900(void* factory)
{
    u8* entity = CreateEntity_140C81A00();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}

extern "C" u8* CreateEntity_140C81C00();

// @decomp va=0x140c7bb10 symbol=EntityFactory_Create_C7BB10 status=matched name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_C7BB10(void* factory)
{
    u8* entity = CreateEntity_140C81C00();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}

extern "C" u8* CreateEntity_140D12100();

// @decomp va=0x140d0ff20 symbol=EntityFactory_Create_D0FF20 status=matched name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_D0FF20(void* factory)
{
    u8* entity = CreateEntity_140D12100();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}

extern "C" u8* CreateEntity_140D122B0();

// @decomp va=0x140d0ff50 symbol=EntityFactory_Create_D0FF50 status=matched name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_D0FF50(void* factory)
{
    u8* entity = CreateEntity_140D122B0();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}

extern "C" u8* CreateEntity_140E60260();

// @decomp va=0x140e58eb0 symbol=EntityFactory_Create_E58EB0 status=matched name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_E58EB0(void* factory)
{
    u8* entity = CreateEntity_140E60260();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}

extern "C" u8* CreateEntity_140F37AA0();

// @decomp va=0x140f34fd0 symbol=EntityFactory_Create_F34FD0 status=matched name=CEntityFactory::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_F34FD0(void* factory)
{
    u8* entity = CreateEntity_140F37AA0();
    if (!entity)
        return nullptr;
    return entity + 0x40;
}
