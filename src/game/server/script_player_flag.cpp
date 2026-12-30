#include "vscript/script_numeric.h"

namespace PlayerFlagQuery
{
using SQVM = ScriptNumeric::VM;
using SQVal = ScriptNumeric::Value;

struct EntVtbl
{
    u8 pad00[0x2e8];
    bool (*IsPlayer)(void*);
};

struct PlayerFlagEnt
{
    EntVtbl* vtbl;
    u8 pad08[0x5ee5 - 0x08];
    bool awardHappyHourBonus;
};

extern "C"
{
    extern u8 g_EntClass_1423a29d0[];
    PlayerFlagEnt* ResolveEntity_141056980(SQVM*, SQVal*, void*);
    void sq_pushbool_141061CD0(SQVM*, s32);
    void sq_error_cb_141055B50(void*, SQVM*);
}

static FORCEINLINE s32 SQFinish(SQVM* vm, s32 ret)
{
    if (!vm->shared->hasError)
        return ret;
    sq_error_cb_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
} // namespace PlayerFlagQuery

using namespace PlayerFlagQuery;

// @decomp va=0x140e62960 symbol=SQ_ShouldAwardHappyHourBonus size=149 status=cleaned name=ShouldAwardHappyHourBonus subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ShouldAwardHappyHourBonus(SQVM* vm)
{
    SQVal arg = vm->args[1];
    PlayerFlagEnt* ent = ResolveEntity_141056980(vm, &arg, &g_EntClass_1423a29d0);
    bool value = [ent]() -> bool
    {
        PlayerFlagEnt* player = reinterpret_cast<PlayerFlagEnt*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(ent))));

        if (!ent || !player->vtbl->IsPlayer(ent))
            return false;
        return ent->awardHappyHourBonus;
    }();
    sq_pushbool_141061CD0(vm, value);
    return SQFinish(vm, 1);
}
