#include "tier0/platform.h"

namespace
{
struct SQVal
{
    union
    {
        u64   u;
        void* p;
        s32   i;
    };
    u32 pad_08;
    u32 type;
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");
} // namespace

extern "C" {
extern void* volatile g_pScriptVM_14D4EA680;
int ScriptCall_141055BF0(void* vm, void* cb, SQVal* args, s32 nargs, void* ret, void* receiver);
}

// @decomp va=0x140e5ccf0 size=132 symbol=ScriptCallEntityThreeInts_140E5CCF0 status=cleaned name=ScriptCallEntityThreeInts_140E5CCF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptCallEntityThreeInts_140E5CCF0(
    void*, void* cb, void*, void*, void*,
    void* scriptEnt, s32 a, s32 b, s32 c)
{
    void* vm = g_pScriptVM_14D4EA680;
    SQVal args[4];
    args[0].type = 0x230000u;
    args[0].u = 0;
    args[1].type = 0x50000u;
    args[1].u = 0;
    args[2].type = 0x50000u;
    args[2].u = 0;
    args[3].type = 0x50000u;
    args[3].u = 0;
    args[0].p = scriptEnt;
    args[1].i = a;
    args[2].i = b;
    args[3].i = c;
    ScriptCall_141055BF0(vm, cb, args, 4, nullptr, nullptr);
}
