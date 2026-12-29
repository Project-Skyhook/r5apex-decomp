// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server weapon keyfield asset getters and entity dissolve precache.
#include "tier0/platform.h"

namespace AgW2EWeaponAndPrecache {

struct WeaponFieldResult {
    const char* m_pszValue;
    u8 pad08[0x06];
    u16 m_nType;
};

struct ConVarPtr {
    u8 pad00[0x6C];
    s32 m_nVal;
};

extern "C" {
extern void* g_pEngineServer_14D4EC388;
extern u8 g_bAllowPrecache_14D4E6F1B;
extern ConVarPtr* g_pPrecacheCvar_14231B898;
extern u32 g_dwMainThread_1641E443C;

WeaponFieldResult* __fastcall sub_140c47e90(WeaponFieldResult* out, const char* weapon, const void* mods, const char* field);
void Warning_1408DDB70(const char* fmt, ...);
u32 (__stdcall* __imp_GetCurrentThreadId_141296978)();
s32 __fastcall PrecacheModel_140cfdcc0(const char* name);
void __fastcall PrecacheModelPost_140CFD4C0(s32 idx);
}

// @decomp va=0x140c482a0 size=111 status=cleaned symbol=sub_140c482a0
extern "C" DECOMP_NOINLINE const char** sub_140c482a0(const char** out, const char* weapon, const void* mods, const char* field) {
    WeaponFieldResult res;
    sub_140c47e90(&res, weapon, mods, field);
    if (res.m_nType == 0) {
        *out = "";
        return out;
    }
    if (res.m_nType != 0x22) {
        Warning_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_WithMods_Global", field, weapon);
        *out = "";
        return out;
    }
    *out = res.m_pszValue;
    return out;
}

// @decomp va=0x140c48220 size=117 status=cleaned symbol=sub_140c48220
extern "C" DECOMP_NOINLINE const char** sub_140c48220(const char** out, const char* weapon, const char* field) {
    WeaponFieldResult res;
    sub_140c47e90(&res, weapon, nullptr, field);
    if (res.m_nType == 0) {
        *out = "";
        return out;
    }
    if (res.m_nType != 0x22) {
        Warning_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_Global", field, weapon);
        *out = "";
        return out;
    }
    *out = res.m_pszValue;
    return out;
}

// @decomp va=0x140d360c0 size=159 status=cleaned symbol=CEntityDissolve_vfunc_24
extern "C" DECOMP_NOINLINE void CEntityDissolve_vfunc_24(u8* self) {
    const char* model = *reinterpret_cast<const char**>(self + 0x68);
    if (!model) {
        const char* name = "sprites/blueglow1.vmt";
        using IsPrecachedFn = bool (__fastcall*)(void*, const char*);
        if (!(*reinterpret_cast<IsPrecachedFn**>(g_pEngineServer_14D4EC388))[0x40 / 8](g_pEngineServer_14D4EC388, name)) {
            if (!g_bAllowPrecache_14D4E6F1B && g_pPrecacheCvar_14231B898->m_nVal != 0) {
                Warning_1408DDB70(
                    "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                    name, "PrecacheModel", name);
            }
            if (__imp_GetCurrentThreadId_141296978() != g_dwMainThread_1641E443C)
                return;
        }
        using PrecacheFn = s32 (__fastcall*)(void*, const char*);
        s32 idx = (*reinterpret_cast<PrecacheFn**>(g_pEngineServer_14D4EC388))[0x38 / 8](g_pEngineServer_14D4EC388, name);
        if (idx != -1)
            PrecacheModelPost_140CFD4C0(idx);
    } else {
        PrecacheModel_140cfdcc0(model);
    }
}

} // namespace AgW2EWeaponAndPrecache
