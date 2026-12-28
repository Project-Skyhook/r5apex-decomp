// @decomp-flags /EHa /d2FH4- /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" const char VTable_1412FBE10[];
extern "C" const char VTable_141324A78[];
extern "C" void SizedDelete_14117FCF0(void*, size_t);

namespace
{
template<const char* Table>
struct InterfaceBase
{
    const char* methods;

    ~InterfaceBase() { methods = Table; }
};

struct CEngineConsoleLoggingListener : InterfaceBase<VTable_1412FBE10> {};
struct IEngineAPI : InterfaceBase<VTable_141324A78> {};
struct CBaseAppSystem : IEngineAPI {};
struct CTier0AppSystem : CBaseAppSystem {};
struct CTier1AppSystem : CTier0AppSystem {};
struct CEngineAPI : CTier1AppSystem
{
    u8 state[0x330];
};
static_assert(sizeof(CEngineAPI) == 0x338, "Engine API size");

template<class T>
static FORCEINLINE void* Destroy(T* self, u32 flags)
{
    self->~T();
    if (flags & 1)
    {
        SizedDelete_14117FCF0(self, sizeof(T));
        _ReadWriteBarrier();
    }
    return self;
}
}

// @decomp va=0x140342500 symbol=CEngineConsoleLoggingListener_ReleaseStorage status=matched name=CEngineConsoleLoggingListener::`scalar deleting destructor' subsys=network
extern "C" DECOMP_NOINLINE void* CEngineConsoleLoggingListener_ReleaseStorage(CEngineConsoleLoggingListener* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x1403429d0 symbol=CEngineAPI_ReleaseStorage status=matched name=CEngineAPI::`vector deleting destructor' subsys=network
extern "C" DECOMP_NOINLINE void* CEngineAPI_ReleaseStorage(CEngineAPI* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342a30 symbol=CTier1AppSystem_ReleaseStorage status=matched name=CTier1AppSystem::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* CTier1AppSystem_ReleaseStorage(CTier1AppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342a90 symbol=CTier0AppSystem_ReleaseStorage status=matched name=CTier0AppSystem::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* CTier0AppSystem_ReleaseStorage(CTier0AppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342af0 symbol=CBaseAppSystem_ReleaseStorage status=matched name=CBaseAppSystem::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* CBaseAppSystem_ReleaseStorage(CBaseAppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342b50 symbol=IEngineAPI_ReleaseStorage status=matched name=IEngineAPI::`vector deleting destructor' subsys=network
extern "C" DECOMP_NOINLINE void* IEngineAPI_ReleaseStorage(IEngineAPI* self, u32 flags)
{
    return Destroy(self, flags);
}


extern "C" const char VTable_14134DF38[];
extern "C" void DestroyBaseGroup_1401B34D0(void*);

namespace
{
struct AppSystemGroup
{
    const char* methods;
    u8 state[0xa8];

    ~AppSystemGroup()
    {
        methods = VTable_14134DF38;
        DestroyBaseGroup_1401B34D0(this);
    }
};

struct CModAppSystemGroup : AppSystemGroup {};
}

// @decomp va=0x140342300 symbol=ModAppGroup_Destroy status=matched name=sub_140342300 subsys=network
extern "C" DECOMP_NOINLINE void ModAppGroup_Destroy(CModAppSystemGroup* self)
{
    self->~CModAppSystemGroup();
}

// @decomp va=0x140342330 symbol=ModAppGroup_ReleaseStorage status=matched name=CModAppSystemGroup::`scalar deleting destructor' subsys=network
extern "C" DECOMP_NOINLINE void* ModAppGroup_ReleaseStorage(CModAppSystemGroup* self, u32 flags)
{
    self->~CModAppSystemGroup();
    _ReadWriteBarrier();
    if (flags & 1)
    {
        SizedDelete_14117FCF0(self, sizeof(CModAppSystemGroup));
        _ReadWriteBarrier();
    }
    return self;
}

// @decomp va=0x140342a10 symbol=CTier1AppSystem_DestroyBase status=matched name=sub_140342a10 subsys=network
extern "C" DECOMP_NOINLINE void CTier1AppSystem_DestroyBase(CTier1AppSystem* self)
{
    self->~CTier1AppSystem();
}

// @decomp va=0x140342a70 symbol=CTier0AppSystem_DestroyBase status=matched name=sub_140342a70 subsys=network
extern "C" DECOMP_NOINLINE void CTier0AppSystem_DestroyBase(CTier0AppSystem* self)
{
    self->~CTier0AppSystem();
}

// @decomp va=0x140342ad0 symbol=CBaseAppSystem_DestroyBase status=matched name=sub_140342ad0 subsys=network
extern "C" DECOMP_NOINLINE void CBaseAppSystem_DestroyBase(CBaseAppSystem* self)
{
    self->~CBaseAppSystem();
}

// @decomp va=0x140342b30 symbol=IEngineAPI_DestroyBase status=matched name=sub_140342b30 subsys=network
extern "C" DECOMP_NOINLINE void IEngineAPI_DestroyBase(IEngineAPI* self)
{
    self->~IEngineAPI();
}
