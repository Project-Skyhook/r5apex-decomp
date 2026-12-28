// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace
{
struct ServerService { const void* const* methods; };
}

// @decomp va=0x140d7a860 symbol=ServerService_DispatchPair_D7A860 status=matched name=sub_140d7a860 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerService_DispatchPair_D7A860(ServerService* service, void* first, void* second)
{
    using Dispatch = void (*)(ServerService*, void*);
    reinterpret_cast<Dispatch>(service->methods[49])(service, first);
    reinterpret_cast<Dispatch>(service->methods[51])(service, second);
}

extern "C" u64 ConvertModifier_14033E200(void* modifier);

// @decomp va=0x140d8f8a0 symbol=PilotClassActivityModifier_Save status=matched name=PilotClassActivityModifierSaveRestoreDataOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PilotClassActivityModifier_Save(void*, void** field, ServerService* writer)
{
    using Write = void (*)(ServerService*, u64);
    const auto* methods = writer->methods;
    u64 value = ConvertModifier_14033E200(*field);
    reinterpret_cast<Write>(methods[22])(writer, value);
}
