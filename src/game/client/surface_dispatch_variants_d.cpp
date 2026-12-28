#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Interface
{
    const void* const* methods;
};

template<class Result, class... Args>
static FORCEINLINE Result Invoke(Interface* obj, size_t slot, Args... args)
{
    using Method = Result (*)(Interface*, Args...);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(obj), 0, &address);
    _ReadWriteBarrier();
    return reinterpret_cast<Method>(obj->methods[slot])(reinterpret_cast<Interface*>(address), args...);
}
}

extern byte g_Object_1422D0710[];
extern byte g_Surface_141F0B080[];

// @decomp va=0x140548970 symbol=MatSystemSurface_ForwardSlot13 status=matched name=CMatSystemSurface::vfunc_210 subsys=physics
extern "C" DECOMP_NOINLINE void MatSystemSurface_ForwardSlot13(void*)
{
    Invoke<void>(reinterpret_cast<Interface*>(g_Surface_141F0B080), 13);
}

// @decomp va=0x140548990 symbol=MatSystemSurface_ForwardSlot15 status=matched name=CMatSystemSurface::vfunc_184 subsys=physics
extern "C" DECOMP_NOINLINE void MatSystemSurface_ForwardSlot15(void*)
{
    Invoke<void>(reinterpret_cast<Interface*>(g_Surface_141F0B080), 15);
}

// @decomp va=0x1405bb060 symbol=CHLClient_ForwardSlot6 status=matched name=CHLClient::vfunc_30 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_ForwardSlot6(void*)
{
    Invoke<void>(reinterpret_cast<Interface*>(g_Object_1422D0710), 6);
}
