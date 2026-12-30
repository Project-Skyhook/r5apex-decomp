#include "tier0/platform.h"

namespace
{
struct CGlobalVarsBase
{
    u8 pad[0x78];
    u8* m_pEdicts;
};
}

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pScriptVM_14D4EA680;
extern "C" u8* g_pScriptFnClient_141729528;
extern "C" u8* GetScriptInstance_140B5EB70(u8*);
extern "C" void ScriptCall_141055BF0(u8* vm, u8* fn, void* args, s32 numArgs, u8* ret, u8* opt);

// @decomp va=0x140d57150 size=140 symbol=CServerGameDLL_NotifyClientScript_140D57150 status=cleaned name=CServerGameDLL::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_NotifyClientScript_140D57150(u8* self, s16 idx)
{
    if (idx == -1)
        return;
    u8* ent = *reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 8 + 0x3c040);
    if (!ent || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        return;
    if (!g_pScriptFnClient_141729528)
        return;
    struct { u8* p; u32 pad; u16 flags; u16 type; } arg;
    u8* instance = GetScriptInstance_140B5EB70(ent);
    u8* vm = g_pScriptVM_14D4EA680;
    arg.flags = 0;
    arg.type = 35;
    arg.p = instance;
    ScriptCall_141055BF0(vm, g_pScriptFnClient_141729528, &arg, 1, nullptr, nullptr);
}
