// CLegacyParticleEffectBinding virtual call forwarder
#include "tier0/platform.h"

namespace
{
// Forward the three integer argument registers unchanged. The concrete
// method signatures depend on the interface implementation.
struct VirtualObject
{
    using Method = u64 (*)(VirtualObject*, u64, u64, u64);
    const Method* methods;
};
}

// @decomp va=0x14072cb40 symbol=CLegacyParticleEffectBinding_Forward_14072CB40 status=cleaned name=CLegacyParticleEffectBinding::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 CLegacyParticleEffectBinding_Forward_14072CB40(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x90);
    return self->methods[7](self, arg1, arg2, arg3);
}
