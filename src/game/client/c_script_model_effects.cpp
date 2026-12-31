#include <string.h>
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace ClientEffects
{
using namespace ScriptBinding;

extern "C" u8 g_EffectActive_14D415088;
extern "C" void* g_ModelSystem_14D415058;
extern "C" void* g_pModelFxGroup_14D415130;

// @decomp va=0x1407b05f0 symbol=Script_ClearModelEffects status=cleaned subsys=client_entities
extern "C" int Script_ClearModelEffects(VM* vm)
{
    memset(&g_EffectActive_14D415088, 0, sizeof(g_EffectActive_14D415088));
    g_ModelSystem_14D415058 = nullptr;
    g_pModelFxGroup_14D415130 = nullptr;
    return Finish(vm, 0);
}
}
