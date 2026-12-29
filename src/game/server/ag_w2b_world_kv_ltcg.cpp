// @decomp-flags /fp:precise
// @decomp-ltcg
// LTCG server KeyValues handlers using V_stricmp and wildcard class matching.

#include <intrin.h>
#include "tier0/platform.h"

namespace AgW2BWorldKvLtcg
{
struct EdictTable
{
    u8 pad00[0x40];
    s16 m_flags[1];             // +0x40
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    EdictTable* m_pEdicts;      // +0x78
};

struct WorldItemEnt
{
    u8 pad00[0x11f0];
    s32 m_nType;                // +0x11f0
};

struct EnvSoundscapeEnt
{
    u8 pad00[0xb40];
    const char* m_pszName;      // +0xb40
};

struct ClassNameEnt
{
    u8 pad00[0x78];
    const char* m_pszClass;     // +0x78
};

struct ShieldPropEnt
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0x12d6];
    u8 m_nColorId;              // +0x1330
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern u8 g_StrPool_1657893A8[];

    s32 Atoi_1411ADD80(const char* s);
    bool BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
    const char* InternString_14047BDA0(void* pool, const char* s);
    void Warning_1408DDB70(const char* fmt, ...);
}

static __forceinline void MarkEdictOr(s16 idx, s16 bit)
{
    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals_14D4EC368->m_pEdicts->m_flags[idx]), bit);
}

static DECOMP_NOINLINE bool NamesMatch_Stub(const char* pattern, const char* text)
{
    while (*text)
    {
        u8 pc = static_cast<u8>(*pattern);
        if (!pc)
            break;
        u8 tc = static_cast<u8>(*text);
        if (tc != pc)
        {
            u8 tl = (static_cast<u8>(tc - 'A') <= 25u) ? (tc + 32u) : tc;
            u8 pl = (static_cast<u8>(pc - 'A') <= 25u) ? (pc + 32u) : pc;
            if (tl != pl)
                break;
        }
        ++text;
        ++pattern;
    }
    while (*pattern == '*')
        ++pattern;
    if (!*pattern)
        return *text == '\0';
    while (*text)
    {
        if (NamesMatch_Stub(pattern, text))
            return true;
        ++text;
    }
    return false;
}

static __forceinline const char* AllocPooledString(const char* s)
{
    if (s && *s)
    {
        const char* interned = InternString_14047BDA0(g_StrPool_1657893A8, s);
        if (interned && *interned)
            return interned;
    }
    return nullptr;
}

static DECOMP_NOINLINE s32 StrCmp_Stub(const char* s1, const char* s2)
{
    while (true)
    {
        u32 c1 = static_cast<u8>(*s1);
        u32 c2 = static_cast<u8>(*s2);
        if (c1 != c2)
        {
            if (c2 == 0)
                return static_cast<s32>(c1 - c2);
            u32 l1 = (c1 - 0x41u <= 0x19u) ? (c1 + 0x20u) : c1;
            u32 l2 = (c2 - 0x41u <= 0x19u) ? (c2 + 0x20u) : c2;
            if (l1 != l2)
                return static_cast<s32>(l1 - l2);
        }
        else if (c1 == 0)
        {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

// @decomp va=0x140d65cd0 size=89 symbol=CWorldItem_vfunc_27_140D65CD0 status=cleaned name=CWorldItem::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CWorldItem_vfunc_27_140D65CD0(WorldItemEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "type") == 0)
    {
        self->m_nType = Atoi_1411ADD80(val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140d03da0 size=94 symbol=SharedIgnoreMinsMaxs_140D03DA0 status=cleaned name=shared_vfunc_d03da0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SharedIgnoreMinsMaxs_140D03DA0(void* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "mins") == 0 || StrCmp_Stub(key, "maxs") == 0)
        return true;
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140e07f40 size=119 symbol=CEnvSoundscapeTriggerable_vfunc_27_140E07F40 status=cleaned name=CEnvSoundscapeTriggerable::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEnvSoundscapeTriggerable_vfunc_27_140E07F40(EnvSoundscapeEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "soundscape") == 0)
    {
        self->m_pszName = AllocPooledString(val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140deffc0 size=137 symbol=SharedIgnoreOverrideHealth_140DEFFC0 status=cleaned name=shared_vfunc_deffc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SharedIgnoreOverrideHealth_140DEFFC0(ClassNameEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "health") == 0)
    {
        const char* cls = self->m_pszClass;
        const char* phys = "prop_physics_override";
        const char* dyn = "prop_dynamic_override";
        bool isPhys = (cls == phys) || (cls && NamesMatch_Stub(phys, cls));
        if (!isPhys)
        {
            bool isDyn = (cls == dyn) || (cls && NamesMatch_Stub(dyn, cls));
            if (!isDyn)
                return true;
        }
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140dfc380 size=174 symbol=CShieldProp_vfunc_27_140DFC380 status=cleaned name=CShieldProp::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CShieldProp_vfunc_27_140DFC380(ShieldPropEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "impacteffectcolorid") == 0)
    {
        s32 colorId = Atoi_1411ADD80(val);
        if (colorId < 0 || static_cast<u32>(colorId) > 255u)
            Warning_1408DDB70("The specified colorID is out of range ( 0 to %d ). If you would like to use more than %d colors, please increase COLORPALETTE_COLORID_BITS.", 255, 255);
        u8 v = static_cast<u8>(Atoi_1411ADD80(val));
        if (self->m_nColorId != v)
        {
            if (self->m_nEdict != -1)
                MarkEdictOr(self->m_nEdict, 0x200);
            self->m_nColorId = v;
        }
        return true;
    }
    return SharedIgnoreOverrideHealth_140DEFFC0(reinterpret_cast<ClassNameEnt*>(self), key, val);
}

extern "C" __declspec(dllexport) bool _keep_kv_ltcg(
    WorldItemEnt* w, EnvSoundscapeEnt* es, ClassNameEnt* cn, ShieldPropEnt* sp,
    const char* k, const char* v)
{
    return CWorldItem_vfunc_27_140D65CD0(w, k, v)
        && SharedIgnoreMinsMaxs_140D03DA0(w, k, v)
        && CEnvSoundscapeTriggerable_vfunc_27_140E07F40(es, k, v)
        && SharedIgnoreOverrideHealth_140DEFFC0(cn, k, v)
        && CShieldProp_vfunc_27_140DFC380(sp, k, v);
}

} // namespace AgW2BWorldKvLtcg
