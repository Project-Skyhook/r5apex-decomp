// Particle script instance binding appliers
#include "vscript/script_numeric.h"

extern "C" const u8 g_instanceType_1423A29D0;
extern "C" void InstanceMethod_140B7E3B0(void*, void*);
extern "C" void InstanceMethod_140B7E520(void*, void*);

// @decomp va=0x140bc9910 symbol=SQ_ApplyInstance_140BC9910 status=cleaned name=SQ_ApplyParticleInstance subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140BC9910(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140B7E520);
}

// @decomp va=0x140bc9990 symbol=SQ_ApplyInstance_140BC9990 status=cleaned name=SQ_ApplyParticleInstance_2 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140BC9990(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140B7E3B0);
}
