// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "tier1/stricmp.h"

namespace
{
struct ConVarMgr
{
    void** vtbl;
    const char* GetString(u8 flag, const char* name, bool def)
    {
        using Fn = const char* (*)(ConVarMgr*, u8, const char*, bool);
        return reinterpret_cast<Fn>(vtbl[0x310 / 8])(this, flag, name, def);
    }
};

struct HybridBtn
{
    u8 pad00[0x494];
    s32 m_nType;                                     // +0x494
    u8 pad498[0x80];
    void* m_pConVar;                                 // +0x518
    const char* m_pszConVar;                         // +0x520
    u8 pad528[0x10];
    s64 m_nConVarLen;                                // +0x538
    u8 m_bConVarFlag;                                // +0x540
};

extern "C" ConVarMgr* g_EngineConsole_14D415040;
extern "C" s32 g_LocalSplitIndex_14D4DCF8C;
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// @decomp va=0x140946b10 size=223 status=cleaned name=HybridButton_CheckConVar subsys=hud_and_rui symbol=HybridButton_CheckConVar_140946B10
extern "C" DECOMP_NOINLINE bool HybridButton_CheckConVar_140946B10(HybridBtn* self)
{
    if (self->m_nType != 3)
        return false;
    if (self->m_pConVar)
    {
        s64* base = static_cast<s64*>(self->m_pConVar);
        auto* parent = PointerOps::ThroughCarry(reinterpret_cast<u8*>(base[static_cast<s64>(g_LocalSplitIndex_14D4DCF8C) * 2 + 1]));
        auto* defaultBase = PointerOps::ThroughCarry(reinterpret_cast<u8*>(base[1]));
        const char* val = *reinterpret_cast<const char**>(parent + 0x58);
        const char* def = *reinterpret_cast<const char**>(PointerOps::ThroughCarry(*reinterpret_cast<u8**>(defaultBase + 0x48)) + 0x50);
        if (Compare_140466D30(def, val) != 0)
            return true;
    }
    s64 len = self->m_nConVarLen;
    if (len != 0)
    {
        len -= 1;
        if (len != 0)
        {
            const char* a = g_EngineConsole_14D415040->GetString(self->m_bConVarFlag, self->m_pszConVar, false);
            const char* name = "";
            if (self->m_nConVarLen)
                name = self->m_pszConVar;
            auto* cvar = g_EngineConsole_14D415040;
            const char* b = cvar->GetString(PointerOps::ThroughSimd(self)->m_bConVarFlag, name, true);
            if (Compare_140466D30(a, b) != 0)
                return true;
        }
    }
    return false;
}
