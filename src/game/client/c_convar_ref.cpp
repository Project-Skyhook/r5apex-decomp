// @decomp-ltcg
// ConVarRef split-screen initialization.
#include "tier0/platform.h"


namespace ConVarRefInit
{
struct IConVar { void** methods; };
struct ConCommandBase
{
    u8 m_pad00[0x40];
};

struct ConVarBase : ConCommandBase, IConVar {};
struct ConVarRef
{
    IConVar* m_pConVarState;  // +0x00
    ConVarBase* m_pConVar;       // +0x08
};

struct ICvarVtbl
{
    u8 m_pad00[0x80];
    ConVarBase* (*FindVar)(void* self, const char* name);
};

struct ICvar
{
    ICvarVtbl* vtbl;
};

extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" ICvar* g_pCVar_14D40B348;
extern "C" ConVarBase g_FallbackConVar_142332380;
extern "C" bool g_bCVarWarningFlag_1427D7D70;
extern "C" ptrdiff_t Format_14047CBE0(char* dest, ptrdiff_t size, const char* fmt, ...);
} // namespace ConVarRefInit

using namespace ConVarRefInit;

// @decomp va=0x140925080 symbol=ConVarRef_Init_140925080 status=cleaned name=ConVarRef::Init subsys=client_entities
extern "C" DECOMP_NOINLINE void ConVarRef_Init_140925080(ConVarRef* self, const char* name)
{
    const int maxSplitScreenPlayers = 1;
    for (s32 i = 0; i < maxSplitScreenPlayers; ++i)
    {
        ConVarRef& slot = self[i];
        char buf[256];
        if (i != 0)
        {
            Format_14047CBE0(buf, sizeof(buf), "%s%d", name, i + 1);
        }
        else
        {
            CopyString_1411BD6D0(buf, name, sizeof(buf));
            buf[sizeof(buf) - 1] = 0;
        }

        ConVarBase* var = g_pCVar_14D40B348 ? g_pCVar_14D40B348->vtbl->FindVar(g_pCVar_14D40B348, buf) : &g_FallbackConVar_142332380;
        IConVar* state = var;
        slot.m_pConVarState = state;
        if (!state)
        {
            state = static_cast<IConVar*>(&g_FallbackConVar_142332380);
            slot.m_pConVarState = state;
            if (i > 0)
            {
                state = self[0].m_pConVarState;
                slot.m_pConVarState = state;
            }
        }
        slot.m_pConVar = static_cast<ConVarBase*>(state);
    }

    if (self[0].m_pConVarState == static_cast<IConVar*>(&g_FallbackConVar_142332380))
    {
        if (g_pCVar_14D40B348 || g_bCVarWarningFlag_1427D7D70)
            g_bCVarWarningFlag_1427D7D70 = false;
    }
}
