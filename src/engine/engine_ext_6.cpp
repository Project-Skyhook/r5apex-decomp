// Source Engine engine: CStaticPropMgr__Shutdown implementation.
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

namespace
{
struct StaticPropManager
{
    byte pad[0x10];
    void* handle;
    byte state[0x54];
    bool initialized;
    bool active;
};
}
extern "C" void (*ShutdownProps_14C1DF330)(StaticPropManager*);
extern "C" byte g_PropOwner_14171C180[];
extern "C" void (*ReleaseProps_14171C188)(void*, void*);
extern "C" void* g_PropData_1666EDE88;
extern "C" u16 g_PropFlags_16705B930;
extern "C" int g_PropCount_1666ED2DC;
extern "C" void* g_PropData_16705B9E0;
extern "C" int g_PropCount_16705B934;
extern "C" void* g_PropData_16705B990;
extern "C" int g_PropCount_16705B9EC;
extern "C" void* g_PropData_1666EDE38;
extern "C" void* g_PropData_1666ED408;
extern "C" void* g_AlignedProps_1666EDE90;

// @decomp va=0x14028fda0 symbol=StaticPropMgr_Shutdown status=cleaned name=CStaticPropMgr__Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void StaticPropMgr_Shutdown(StaticPropManager* m)
{
    if (!m->initialized)
        return;
    ShutdownProps_14C1DF330(m);
    if (m->active)
        m->active = false;
    m->initialized = false;
    if (m->handle)
        ReleaseProps_14171C188(g_PropOwner_14171C180, m->handle);

    VecAllocEC3()->Free(g_PropData_1666EDE88);
    g_PropData_1666EDE88 = nullptr;
    g_PropFlags_16705B930 = 0;
    g_PropCount_1666ED2DC = 0;
    VecAllocEC3()->Free(g_PropData_16705B9E0);
    g_PropData_16705B9E0 = nullptr;
    g_PropCount_16705B934 = 0;
    VecAllocEC3()->Free(g_PropData_16705B990);
    g_PropData_16705B990 = nullptr;
    g_PropCount_16705B9EC = 0;
    VecAllocEC3()->Free(g_PropData_1666EDE38);
    g_PropData_1666EDE38 = nullptr;
    VecAllocEC3()->Free(g_PropData_1666ED408);
    g_PropData_1666ED408 = nullptr;
    if (g_AlignedProps_1666EDE90)
    {
        void* base = reinterpret_cast<void**>(uintptr_t(g_AlignedProps_1666EDE90) & ~uintptr_t(7))[-1];
        VecAllocEC3()->Free(base);
    }
    g_AlignedProps_1666EDE90 = nullptr;
}
