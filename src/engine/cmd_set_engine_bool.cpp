#include "tier0/platform.h"
#include <intrin.h>
struct CCommand23c
{
    u32 pad00;
    s32 argc;          // +0x04
    u8  pad08[0x410];
    const char* arg1;  // +0x418
};

struct IEngineState23c
{
    u8 pad00[0x148];
    void (__fastcall *SetState)(void* self, bool on);
};

struct EngineState23c { IEngineState23c* vtbl; };
extern "C" EngineState23c g_EngineState_141741310; // 0x141741310
extern "C" const char g_Empty_141324120[]; // 0x141324120

// @decomp va=0x14023c920 symbol=Cmd_SetEngineBool23c status=cleaned name=sub_14023c920 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall Cmd_SetEngineBool23c(const CCommand23c* cmd)
{
    const s32 argc = cmd->argc;
    if (argc < 2)
        return;
    const char* a0Input = (argc > 1) ? cmd->arg1 : g_Empty_141324120;
    const u32 value = (u8)a0Input[0];
    if ((u8)value != '0')
    {
        if (argc <= 1 || (u8)value != '1')
            return;
    }
    const char* a1 = (argc > 1) ? cmd->arg1 : g_Empty_141324120;
    if (a1[1] != '\0')
        return;

    const u32 fallback = (u8)g_Empty_141324120[0];
    _ReadWriteBarrier();
    const u32 a2 = (argc <= 1) ? fallback : value;
    _ReadWriteBarrier();
    auto methods = g_EngineState_141741310.vtbl;
    methods->SetState(&g_EngineState_141741310, (u8)a2 == '1');
}
