#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client dispatch helpers: rope keyframe position copy and flag/query slots.
// ---------------------------------------------------------------------------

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
    return reinterpret_cast<Method>(obj->methods[slot])(obj, args...);
}
}

extern byte g_Object_1422D0710[];

// @decomp va=0x1406c4730 symbol=RopeKeyframe_CopyPosition status=cleaned name=C_RopeKeyframe::vfunc_78 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* RopeKeyframe_CopyPosition(Interface* self, Vector* __restrict out)
{
    const Vector value = *Invoke<const Vector*>(self, 8);
    *out = value;
    return out;
}

// @decomp va=0x14067b7c0 symbol=Client_SetFlagSlot58 status=cleaned name=Client_SetFlagSlot58 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetFlagSlot58()
{
    Invoke<void>(reinterpret_cast<Interface*>(g_Object_1422D0710), 58, 0);
}

// @decomp va=0x14067b7e0 symbol=Client_SetFlagSlot59 status=cleaned name=Client_SetFlagSlot59 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetFlagSlot59()
{
    Invoke<void>(reinterpret_cast<Interface*>(g_Object_1422D0710), 59, 0);
}

// @decomp va=0x14083f9b0 symbol=ParticleSystemQuery_GetPair_14083F9B0 status=cleaned name=C_ParticleSystemQuery::vfunc_28 subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleSystemQuery_GetPair_14083F9B0(const byte* self, int& x, int& y)
{
    x = *reinterpret_cast<const int*>(self + 0x90);
    y = *reinterpret_cast<const int*>(self + 0x94);
}
