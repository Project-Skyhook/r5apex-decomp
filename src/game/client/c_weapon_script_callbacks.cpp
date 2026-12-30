#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct WeaponCallbackState
{
    u8 pad[0x1768];
    void* cliCb1768;
    u8 pad1770[8];
    void* cliCb1778;
};

struct ProfileSys
{
    void** vtable;
};

struct ScriptArgument
{
    void* volatile pVal;
    u32 pad08;
    u32 type;
};
}

extern "C" s32 g_ProfIdx_14171fb20;
extern "C" s32 g_ProfLine46b_141723ff4;
extern "C" s32 g_ProfLine4c4_141723fc4;
extern "C" ProfileSys* g_pProfSys_14d415020;
extern "C" void* g_pCliSQVM_14d4d9700;
extern "C" s32 ScriptCall_141055BF0(void* sqvm, void* closure, ScriptArgument* args, s32 nargs, void* retOut, u64 zero);
extern "C" s32 HashThreeWords_140C40FC0(s32 idx, s32 line, s32 zero);
extern "C" void* T13_7D9330(void* self);

// @decomp va=0x140a46b10 size=148 symbol=ClientWeapon_InvokeScriptCallback_140a46b10 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_InvokeScriptCallback_140a46b10(WeaponCallbackState* self)
{
    if (!self->cliCb1778)
        return;
    if (g_ProfIdx_14171fb20 != -1)
    {
        ProfileSys* ps = g_pProfSys_14d415020;
        typedef void (*ProfFn)(ProfileSys*, s32);
        reinterpret_cast<ProfFn>(ps->vtable[0])(ps, HashThreeWords_140C40FC0(g_ProfIdx_14171fb20, g_ProfLine46b_141723ff4, 0));
    }
    void* inst = T13_7D9330(self);
    void* vm = g_pCliSQVM_14d4d9700;
    ScriptArgument arg;
    const s64 zero = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
    arg.type = 0x00230000u;
    arg.pVal = inst;
    void* cb = self->cliCb1778;
    ScriptCall_141055BF0(vm, cb, &arg, 1, reinterpret_cast<void*>(zero), zero);
}

// @decomp va=0x140a4c450 size=148 symbol=ClientWeapon_InvokeScriptCallback_140a4c450 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_InvokeScriptCallback_140a4c450(WeaponCallbackState* self)
{
    if (!self->cliCb1768)
        return;
    if (g_ProfIdx_14171fb20 != -1)
    {
        ProfileSys* ps = g_pProfSys_14d415020;
        typedef void (*ProfFn)(ProfileSys*, s32);
        reinterpret_cast<ProfFn>(ps->vtable[0])(ps, HashThreeWords_140C40FC0(g_ProfIdx_14171fb20, g_ProfLine4c4_141723fc4, 0));
    }
    void* inst = T13_7D9330(self);
    void* vm = g_pCliSQVM_14d4d9700;
    ScriptArgument arg;
    const s64 zero = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
    arg.type = 0x00230000u;
    arg.pVal = inst;
    void* cb = self->cliCb1768;
    ScriptCall_141055BF0(vm, cb, &arg, 1, reinterpret_cast<void*>(zero), zero);
}
