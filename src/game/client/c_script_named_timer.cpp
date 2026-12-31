// @decomp-ltcg
#include "tier1/stricmp.h"
#include "vscript/script_numeric.h"

namespace
{
struct Timer
{
    char name[0x324];
    float endTime;
    float duration;
    int reserved;
};

struct Globals
{
    byte pad[0x28];
    float time;
};

extern "C" Timer g_NamedTimers_1655B7EC0[3];
extern "C" Globals* g_pGlobals_14171F448;
extern "C" bool CSquirrelVM_PopPendingError(void*, ScriptNumeric::VM*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

static FORCEINLINE int UpdateNamedTimer(ScriptNumeric::VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    int i = 0;
    do
    {
        if (!Compare_140466D30(name, g_NamedTimers_1655B7EC0[i].name))
        {
            _ReadBarrier();
            g_NamedTimers_1655B7EC0[i].endTime = g_NamedTimers_1655B7EC0[i].duration + g_pGlobals_14171F448->time;
            break;
        }
    } while (++i < 3);
    auto shared = vm->shared;
    if (!shared->hasError)
        return 0;
    CSquirrelVM_PopPendingError(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x1409b9f70 symbol=Sq_UpdateNamedTimer status=cleaned name=Sq_UpdateNamedTimer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Sq_UpdateNamedTimer(ScriptNumeric::VM* vm)
{
    return UpdateNamedTimer(vm);
}
