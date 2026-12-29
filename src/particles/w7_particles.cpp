// Particle-subsystem singleton entity destructors.

#include "tier0/platform.h"

struct IMemAllocP
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocP* g_pMemAlloc;
extern "C" IMemAllocP* CreateGlobalMemAlloc();
extern "C" void EntityBase_Dtor(void* self);
extern "C" void operator_delete_sized(void* ptr, size_t sz);

extern "C" void* g_pVTable_CGameRulesProxy;
extern "C" void* g_pGameRulesProxySingleton;

// Scalar deleting destructor for CGameRulesProxy; clears singleton pointer if matching and frees memory (sized delete 0xB10 if flag 4 set).
// @decomp va=0x140bb2ab0 symbol=CGameRulesProxy_ScalarDtor status=cleaned name=CGameRulesProxy::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameRulesProxy_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CGameRulesProxy;
    if (g_pGameRulesProxySingleton == self)
        g_pGameRulesProxySingleton = NULL;
    EntityBase_Dtor(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            operator_delete_sized(self, 0xb10);
        }
    }
    return self;
}
