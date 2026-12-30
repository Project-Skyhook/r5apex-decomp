#include <intrin.h>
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

extern "C" void* g_sqCallback_141725F78;
extern "C" void* GetScriptInstance_140B5EB70(u8*);
extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x140c6fea0 size=143 symbol=DispatchEntityMessage_140C6FEA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEntityMessage_140C6FEA0(u8* entity, const char* message)
{
    void* callback = g_sqCallback_141725F78;
    if (callback)
    {
        SQVal args[2];
        void* instance = entity ? GetScriptInstance_140B5EB70(entity)
                                : reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        args[0].type = 0x230000;
        args[1].type = 0x220000;
        args[0].p = instance;
        args[1].p = const_cast<char*>(message);
        ScriptCall_141055BF0(g_pScriptVM_14D4EA680, callback, args, 2, nullptr, nullptr);
    }
    else
        Error_140464C60(message);
}
