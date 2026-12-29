// Source Engine: Forwards CBSPPack virtual dispatch (vfunc_3) to its backend interface.
#include "tier0/platform.h"

struct BspPackBackend
{
    virtual void Reserved() = 0;
    virtual void Dispatch(void*, void*) = 0;
};
extern BspPackBackend* g_packBackend;
extern "C" BspPackBackend* CreatePackBackend(void*, int);

// @decomp va=0x1401e0760 symbol=BSPPack_Dispatch status=cleaned name=CBSPPack::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPack_Dispatch(void* self, void* a, void* b)
{
    if (!g_packBackend)
        g_packBackend = CreatePackBackend(self, 0);
    g_packBackend->Dispatch(a, b);
}
