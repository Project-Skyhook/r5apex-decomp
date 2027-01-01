// @decomp-flags /fp:precise
// @decomp-ltcg
#include "vscript/script_instance.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace
{
using namespace ScriptBinding;
extern "C" int Compare_140466D30(const char*, const char*);
struct SquadLink
{
    SquadLink* next;
    const char* name;
    u8 reserved[0x170];
    u32 mode;
};
static_assert(offsetof(SquadLink, mode) == 0x180, "Squad mode field");

struct SquadManager { void* reserved; SquadLink* first; };
extern "C" SquadManager g_SquadManager_165C4EEF0;

static DECOMP_NOINLINE SquadLink* FindSquad_140CA3550(void*, const char* name)
{
    for (SquadLink* squad = g_SquadManager_165C4EEF0.first; squad; squad = squad->next)
    {
        if (!Compare_140466D30(name ? name : "", squad->name ? squad->name : ""))
            return squad;
    }
    return nullptr;
}

extern "C" u8 g_StringPool_1657893A8[];
extern "C" const char* LookupStringFast_14047BD30(u8*, const char*);
extern "C" void LogError_1408DDB70(const char*, ...);
}

// @decomp va=0x140d250a0 symbol=Sq_SetSquadMode_140D250A0 status=cleaned name=SetSquadMode subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_SetSquadMode_140D250A0(ScriptBinding::VM* vm)
{
    const auto& arg = vm->args[2];
    u32 mode = arg.type == 0x05000002u ? arg.integer : _mm_cvttss_si32(_mm_set_ss(arg.number));
    const char* name = LookupStringFast_14047BD30(g_StringPool_1657893A8, vm->args[1].stringObject + 0x40);
    if (!name || !*name)
        name = nullptr;
    auto* squad = FindSquad_140CA3550(&g_SquadManager_165C4EEF0, name);
    if (mode <= 2)
    {
        if (squad)
            squad->mode = mode;
    }
    else
        LogError_1408DDB70("Invalid squad mode");

    auto* state = vm->shared;
    if (!state->hasError)
        return 0;
    ScriptBinding::SQ_HandleError_141055B50(state->errorHandler, PointerOps::ThroughSimd(vm));
    return -1;
}
