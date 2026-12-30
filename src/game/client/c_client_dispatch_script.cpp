// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct EngineVtbl
{
    u8 m_pad00[0x78];
    bool (*CheckFlag)(void* self, s32 idx);
    u8 m_pad80[0x5A8];
    bool (*IsActive)(void* self);
    u8 m_pad630[0x70];
    bool (*IsReady)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};
extern "C" void* g_pScriptFn_1417204C8;
extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" void* volatile g_pScriptCtx_14D4151F0;
extern "C" void DispatchScript(void*, void*, int, int, int);

static DECOMP_NOINLINE void Script_Call3Ints_1407A67D0(void* ctx, void* fn, void*, void*, void*, int a, int b, int c)
{
    DispatchScript(ctx, fn, a, b, c);
}
}

// @decomp va=0x140787bf0 symbol=DispatchScriptIfReady_140787BF0 status=cleaned name=DispatchScriptIfReady subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchScriptIfReady_140787BF0(s32 v0, s32 v1, s32 v2)
{
    void* fn = g_pScriptFn_1417204C8;
    if (!fn)
        return;
    if (!g_pEngineClient_14D415040->vtbl->IsActive(g_pEngineClient_14D415040))
        return;
    if (!g_pEngineClient_14D415040->vtbl->IsReady(g_pEngineClient_14D415040))
        return;
    Script_Call3Ints_1407A67D0(g_pScriptCtx_14D4151F0, fn, nullptr, nullptr, nullptr, v0, v1, v2);
}
