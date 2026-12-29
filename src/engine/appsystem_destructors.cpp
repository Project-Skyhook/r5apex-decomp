// @decomp-flags /EHa /fp:precise
// Source Engine: Base destructors and scalar/vector deleting destructors for AppSystem and EngineAPI classes.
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
        __nop();
    }
    return self;
}
}

// @decomp va=0x140342500 symbol=CEngineConsoleLoggingListener_ReleaseStorage status=cleaned name=CEngineConsoleLoggingListener::ScalarDeletingDestructor subsys=network
extern "C" DECOMP_NOINLINE void* CEngineConsoleLoggingListener_ReleaseStorage(CEngineConsoleLoggingListener* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x1403429d0 symbol=CEngineAPI_ReleaseStorage status=cleaned name=CEngineAPI::VectorDeletingDestructor subsys=network
extern "C" DECOMP_NOINLINE void* CEngineAPI_ReleaseStorage(CEngineAPI* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342a30 symbol=CTier1AppSystem_ReleaseStorage status=cleaned name=CTier1AppSystem::ReleaseStorage subsys=network
extern "C" DECOMP_NOINLINE void* CTier1AppSystem_ReleaseStorage(CTier1AppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342a90 symbol=CTier0AppSystem_ReleaseStorage status=cleaned name=CTier0AppSystem::ReleaseStorage subsys=network
extern "C" DECOMP_NOINLINE void* CTier0AppSystem_ReleaseStorage(CTier0AppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342af0 symbol=CBaseAppSystem_ReleaseStorage status=cleaned name=CBaseAppSystem::ReleaseStorage subsys=network
extern "C" DECOMP_NOINLINE void* CBaseAppSystem_ReleaseStorage(CBaseAppSystem* self, u32 flags)
{
    return Destroy(self, flags);
}

// @decomp va=0x140342b50 symbol=IEngineAPI_ReleaseStorage status=cleaned name=IEngineAPI::VectorDeletingDestructor subsys=network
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

// @decomp va=0x140342300 symbol=ModAppGroup_Destroy status=cleaned name=CModAppSystemGroup::Destroy subsys=network
extern "C" DECOMP_NOINLINE void ModAppGroup_Destroy(CModAppSystemGroup* self)
{
    self->~CModAppSystemGroup();
}

// @decomp va=0x140342330 symbol=ModAppGroup_ReleaseStorage status=cleaned name=CModAppSystemGroup::ScalarDeletingDestructor subsys=network
extern "C" DECOMP_NOINLINE void* ModAppGroup_ReleaseStorage(CModAppSystemGroup* self, u32 flags)
{
    self->~CModAppSystemGroup();
    __nop();
    if (flags & 1)
    {
        SizedDelete_14117FCF0(self, sizeof(CModAppSystemGroup));
        __nop();
    }
    return self;
}

// @decomp va=0x140342a10 symbol=CTier1AppSystem_DestroyBase status=cleaned name=CTier1AppSystem::DestroyBase subsys=network
extern "C" DECOMP_NOINLINE void CTier1AppSystem_DestroyBase(CTier1AppSystem* self)
{
    self->~CTier1AppSystem();
}

// @decomp va=0x140342a70 symbol=CTier0AppSystem_DestroyBase status=cleaned name=CTier0AppSystem::DestroyBase subsys=network
extern "C" DECOMP_NOINLINE void CTier0AppSystem_DestroyBase(CTier0AppSystem* self)
{
    self->~CTier0AppSystem();
}

// @decomp va=0x140342ad0 symbol=CBaseAppSystem_DestroyBase status=cleaned name=CBaseAppSystem::DestroyBase subsys=network
extern "C" DECOMP_NOINLINE void CBaseAppSystem_DestroyBase(CBaseAppSystem* self)
{
    self->~CBaseAppSystem();
}

// @decomp va=0x140342b30 symbol=IEngineAPI_DestroyBase status=cleaned name=IEngineAPI::DestroyBase subsys=network
extern "C" DECOMP_NOINLINE void IEngineAPI_DestroyBase(IEngineAPI* self)
{
    self->~IEngineAPI();
}
