// @decomp-ltcg
// @decomp-remove-flags /Ob2
// @decomp-flags /Ob1 /fp:precise
#include "tier0/pointer_bits.h"

extern "C" u8 g_StringPool_1657893A8[];
extern "C" bool g_bBreakSkip_14D4EBF4D;
extern "C" u8* g_pParticleMgr_14D4ECBF8;
extern "C" const char* LookupString_14047BDA0(u8* table, const char* key);
extern "C" u16 PrecacheModel_140CFDCC0(const char* name);
extern "C" s32 LoadBreakGibs_140E00CF0(const char* model);

// @decomp va=0x140dfebe0 symbol=CPhysicsProp_Precache_140DFEBE0 status=cleaned name=CPhysicsProp::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsProp_Precache_140DFEBE0(u8* self)
{
    const char* mdl = *reinterpret_cast<const char**>(self + 0x68);
    if (!mdl)
        return;
    PrecacheModel_140CFDCC0(mdl);
    if (!g_bBreakSkip_14D4EBF4D)
    {
        (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u8*)>(*reinterpret_cast<u8**>(g_pParticleMgr_14D4ECBF8) + 0x40))(
            g_pParticleMgr_14D4ECBF8, true, "PlayParticlesBreakEffect", -1, nullptr);
    }
    *reinterpret_cast<s32*>(self + 0x12dc) = LoadBreakGibs_140E00CF0(*reinterpret_cast<const char**>(self + 0x68));
    if (!g_bBreakSkip_14D4EBF4D)
    {
        const char* cur = *reinterpret_cast<const char**>(self + 0x68);
        if (!cur)
        {
            const char* found = LookupString_14047BDA0(g_StringPool_1657893A8, "mdl/error.rmdl");
            cur = (found && found[0] != '\0') ? found : nullptr;
            *reinterpret_cast<const char**>(self + 0x68) = cur;
        }
        PrecacheModel_140CFDCC0(cur ? PointerOps::ThroughCarry(cur) : "");
    }
}
