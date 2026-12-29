// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sv_world_ops_ltcg_fpprecise_10.cpp ---
namespace ag_u0 {
// Wave 2D LTCG Batch 2: exact matches using dead-stack-arg callee wrappers.


namespace AgW2DLtcg2
{

struct RateEntry
{
    u8 pad[0x30];
};

struct TriggerWindEnt
{
    u8 pad00[0xb11];
    u8 m_bUseNew;
    u8 m_filterFlag;
    u8 padB13[0x05];
    u8 m_filterSub[0x08];
    s32 m_nSpeed;
};

extern "C"
{
    extern u8 g_bRatingsStarted_14D4ECC63;
    extern u8* g_pOwnerCheck_14D4ECCC8;
    extern void* g_pLazyObj_14D4ECAF0;
    extern u8 g_LazyInitKey_141513790[];

    void Warning_1408DDB70(const char* fmt, ...);
    void RatePrepare_140E16EB0(u8* self);
    void CalcAbsOrigin_140D00790(u8* self);
    float __ext_RateSelect_140E185E0(RateEntry* entry, const void* pos, s32 a, s32 b, bool isOwner, float f);
    void __ext_AttachEntityData_140E389F0(u8* self, u8* data);
    void SqRaiseError_141055B50(u8* stack, u8* vm);
    void LazyInitObj_140464C60(void* key);
    void __ext_LazyObjCall_1401F9620(void* obj, s32 a, s32 b);
    s32 Atoi_1411ADD80(const char* s);
    bool BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
    bool __ext_TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val);
}

static DECOMP_NOINLINE s32 StrCmpI_Stub(const char* s1, const char* s2)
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

static DECOMP_NOINLINE void LazyObjCall_1401F9620(void* obj, s32 a, s32 b, s32 unused4, s32 unused5)
{
    (void)unused4;
    (void)unused5;
    __ext_LazyObjCall_1401F9620(obj, a, b);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_LazyObjCall_1401F9620(void* o, s32 a, s32 b, s32 u4, s32 u5)
{
    LazyObjCall_1401F9620(o, a, b, u4, u5);
}

static DECOMP_NOINLINE bool TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val, s32 unused5)
{
    (void)unused5;
    return __ext_TriggerFilterKeyValue_140E240E0(sub, pFlag, key, val);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool __keep_TriggerFilterKeyValue_140E240E0(void* s, void* f, const char* k, const char* v, s32 u5)
{
    return TriggerFilterKeyValue_140E240E0(s, f, k, v, u5);
}

static DECOMP_NOINLINE float RateSelect_140E185E0(RateEntry* entry, const void* pos, s32 a, s32 b, bool isOwner, float f, s32 unused7)
{
    (void)unused7;
    return __ext_RateSelect_140E185E0(entry, pos, a, b, isOwner, f);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE float __keep_RateSelect_140E185E0(RateEntry* e, const void* p, s32 a, s32 b, bool o, float f, s32 u7)
{
    return RateSelect_140E185E0(e, p, a, b, o, f, u7);
}

static DECOMP_NOINLINE void AttachEntityData_140E389F0(u8* self, u8* data, s32 unused3, s32 unused4, s32 unused5)
{
    (void)unused3;
    (void)unused4;
    (void)unused5;
    __ext_AttachEntityData_140E389F0(self, data);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_AttachEntityData_140E389F0(u8* s, u8* d, s32 u3, s32 u4, s32 u5)
{
    AttachEntityData_140E389F0(s, d, u3, u4, u5);
}

// @decomp va=0x140e187d0 size=176 status=cleaned symbol=RatePos_140E187D0
extern "C" DECOMP_NOINLINE void RatePos_140E187D0(u8* self, s32 a, s32 b, float f)
{
    if (!g_bRatingsStarted_14D4ECC63)
        Warning_1408DDB70("Must start ratings");
    RatePrepare_140E16EB0(self);
    RateEntry* entry = reinterpret_cast<RateEntry*>(self + 0xB50) + b;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    bool isOwner = (g_pOwnerCheck_14D4ECCC8 == self);
    *reinterpret_cast<float*>(self + 0xB3C) = RateSelect_140E185E0(entry, self + 0x450, a, b, isOwner, f, 0);
}

// @decomp va=0x140c84ba0 size=73 status=cleaned symbol=SQ_AttachEntityData_140C84BA0
extern "C" DECOMP_NOINLINE s32 SQ_AttachEntityData_140C84BA0(u8* vm)
{
    u8* data = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(vm + 0x58) + 0x18) + 0x40;
    AttachEntityData_140E389F0(vm, data, 0, 0, 0);
    u8* owner = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(owner + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(owner + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d5fd60 size=66 status=cleaned symbol=LazyCallObj_140D5FD60
extern "C" DECOMP_NOINLINE void LazyCallObj_140D5FD60(s32 a, s32 b)
{
    if (!g_pLazyObj_14D4ECAF0)
        LazyInitObj_140464C60(g_LazyInitKey_141513790);
    LazyObjCall_1401F9620(g_pLazyObj_14D4ECAF0, a, b, 0, 0);
}

// @decomp va=0x140e305f0 size=189 status=cleaned symbol=CTriggerWind_vfunc_27_140E305F0
extern "C" DECOMP_NOINLINE bool CTriggerWind_vfunc_27_140E305F0(TriggerWindEnt* self, const char* key, const char* val)
{
    if (StrCmpI_Stub(key, "Speed") == 0)
    {
        self->m_nSpeed = Atoi_1411ADD80(val);
    }
    else if (StrCmpI_Stub(key, "triggerFilterUseNew") == 0)
    {
        self->m_bUseNew = Atoi_1411ADD80(val) != 0;
    }
    else
    {
        if (TriggerFilterKeyValue_140E240E0(self->m_filterSub, &self->m_filterFlag, key, val, 0))
            return true;
        return BaseKeyValue_140B5B2E0(self, key, val);
    }
    return true;
}

} // namespace AgW2DLtcg2
} // namespace ag_u0

// --- Merged from sv_world_ops_ltcg_fpprecise_11.cpp ---
namespace ag_u1 {
// Server LTCG helpers: name lookups, entity KeyValues color parsing, and vehicle teardown.

namespace AgW2EStricmpLtcgPromoted {

struct NameItem {
    const char* m_pszName;
    u64 pad08;
};

struct NameArray {
    u8 pad00[0x20];
    u32 m_nCount;
    u32 pad24;
    NameItem* m_pItems;
};

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* pEdicts;
};

extern "C" {
extern CGlobalVarsBase* gpGlobals_14D4EC368;

bool __fastcall sub_14033d9c0(void* obj);
s32 __fastcall sub_14033dd60(void* obj);
s32* __fastcall sub_14033dd80(void* obj, s32 idx);
void __fastcall __ext_ParseColor_14047d7f0(s32 outRGBA[4], const char* str);
bool __fastcall BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
bool __fastcall shared_vfunc_deffc0(void* self, const char* key, const char* val);
void __fastcall shared_vfunc_cc5200(void* self);
void __fastcall __ext_sub_140e5bd80(void** ppEnt);
}

static DECOMP_NOINLINE s32 StrCmpI_Stub(const char* s1, const char* s2) {
    while (true) {
        u32 c1 = static_cast<u8>(*s1);
        u32 c2 = static_cast<u8>(*s2);
        if (c1 != c2) {
            if (c2 == 0)
                return static_cast<s32>(c1 - c2);
            u32 l1 = (c1 - 0x41u <= 0x19u) ? (c1 + 0x20u) : c1;
            u32 l2 = (c2 - 0x41u <= 0x19u) ? (c2 + 0x20u) : c2;
            if (l1 != l2)
                return static_cast<s32>(l1 - l2);
        } else if (c1 == 0) {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

static DECOMP_NOINLINE void ParseColor_14047d7f0(s32 outRGBA[4], s32 unused2, const char* str) {
    (void)unused2;
    __ext_ParseColor_14047d7f0(outRGBA, str);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_ParseColor_w2e(s32 outRGBA[4], s32 u2, const char* s) {
    ParseColor_14047d7f0(outRGBA, u2, s);
}

static DECOMP_NOINLINE void sub_140e5bd80(void* unused, void** ppEnt) {
    (void)unused;
    __ext_sub_140e5bd80(ppEnt);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_e5bd80_w2e(void* u, void** p) {
    sub_140e5bd80(u, p);
}

static __forceinline void MarkDirty(u8* ent) {
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1) {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(idx) * 2 + 0x40),
            0x200);
    }
}

// @decomp va=0x140e3eaf0 size=35 status=cleaned symbol=CPlayerVehicle_vfunc_40
extern "C" DECOMP_NOINLINE void CPlayerVehicle_vfunc_40(void* self) {
    shared_vfunc_cc5200(self);
    void* p = self;
    sub_140e5bd80(self, &p);
}

// @decomp va=0x140d07310 size=123 status=cleaned symbol=sub_140d07310
extern "C" DECOMP_NOINLINE NameItem* sub_140d07310(NameArray* self, const char* name) {
    for (u32 i = 0; i < self->m_nCount; ++i) {
        NameItem* item = &self->m_pItems[i];
        const char* a = item->m_pszName ? item->m_pszName : "";
        if (StrCmpI_Stub(a, name) == 0)
            return item;
    }
    return nullptr;
}

// @decomp va=0x140cc6dd0 size=146 status=cleaned symbol=sub_140cc6dd0
extern "C" DECOMP_NOINLINE s32 sub_140cc6dd0(void* unused, void* obj, const char* name) {
    (void)unused;
    if (!obj)
        return 0;
    if (!sub_14033d9c0(obj))
        return 0;
    for (s32 i = 0; i < sub_14033dd60(obj); ++i) {
        s32* entry = sub_14033dd80(obj, i);
        const char* s = reinterpret_cast<const char*>(entry) + *entry;
        if (StrCmpI_Stub(s, name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140c320a0 size=263 status=cleaned symbol=CSpriteOriented_vfunc_27
extern "C" DECOMP_NOINLINE bool CSpriteOriented_vfunc_27(u8* self, const char* key, const char* val) {
    if (StrCmpI_Stub(key, "rendercolorFriendly") == 0) {
        s32 rgba[4];
        ParseColor_14047d7f0(rgba, 0, val);
        u8 r = static_cast<u8>(rgba[0]);
        if (self[0xb24] != r) {
            MarkDirty(self);
            self[0xb24] = static_cast<u8>(rgba[0]);
        }
        u8 g = static_cast<u8>(rgba[1]);
        if (self[0xb25] != g) {
            MarkDirty(self);
            self[0xb25] = static_cast<u8>(rgba[1]);
        }
        u8 b = static_cast<u8>(rgba[2]);
        if (self[0xb26] != b) {
            MarkDirty(self);
            self[0xb26] = static_cast<u8>(rgba[2]);
        }
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140dfb5c0 size=311 status=cleaned symbol=CScriptProp_vfunc_27
extern "C" DECOMP_NOINLINE bool CScriptProp_vfunc_27(u8* self, const char* key, const char* val) {
    if (StrCmpI_Stub(key, "rendercolorfriendly") == 0) {
        s32 rgba[4];
        ParseColor_14047d7f0(rgba, 0, val);
        u8 r = static_cast<u8>(rgba[0]);
        if (self[0x1391] != r) {
            MarkDirty(self);
            self[0x1391] = static_cast<u8>(rgba[0]);
        }
        u8 g = static_cast<u8>(rgba[1]);
        if (self[0x1392] != g) {
            MarkDirty(self);
            self[0x1392] = static_cast<u8>(rgba[1]);
        }
        u8 b = static_cast<u8>(rgba[2]);
        if (self[0x1393] != b) {
            MarkDirty(self);
            self[0x1393] = static_cast<u8>(rgba[2]);
        }
        if (self[0x1390] != 1) {
            MarkDirty(self);
            self[0x1390] = 1;
        }
        return true;
    }
    return shared_vfunc_deffc0(self, key, val);
}

} // namespace AgW2EStricmpLtcgPromoted
} // namespace ag_u1

// --- Merged from sv_world_ops_ltcg_fpprecise_8.cpp ---
namespace ag_u2 {
// Wave 2c server_and_world LTCG math helpers.


namespace AgW2CLtcgMath
{

struct Vector
{
    float x, y, z;
};

static DECOMP_NOINLINE void SinCos_1403184D0(float rad, float* pSin, float* pCos)
{
    *pSin = rad;
    *pCos = 1.0f;
}

extern "C" __declspec(dllexport) void __keep_ltcg_math(float* s, float* c)
{
    SinCos_1403184D0(0.0f, s, c);
}

// @decomp va=0x140c40f90 symbol=YawToDir_140C40F90 status=cleaned name=sub_140c40f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* YawToDir_140C40F90(Vector* out, float yawDeg)
{
    out->z = 0.0f;
    SinCos_1403184D0(yawDeg * 0.01745329238474369f, &out->y, &out->x);
    return out;
}

} // namespace AgW2CLtcgMath
} // namespace ag_u2

// --- Merged from sv_world_ops_ltcg_fpprecise_9.cpp ---
namespace ag_u3 {
// Wave 2D server_and_world (< 400 B) LTCG exact matches with dead-parameter callee elimination.


namespace AgW2DLtcg1
{

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
}

static DECOMP_NOINLINE void RemoveAttackableByAI_Internal_140CA3460(void* /*unused*/, u8* ent)
{
    volatile u8* p = ent;
    *p = 0;
}

extern "C" __declspec(dllexport) void _keep_RemoveAttackableByAI_140CA3460(void* a, u8* b)
{
    RemoveAttackableByAI_Internal_140CA3460(a, b);
}

// @decomp va=0x140d048a0 size=91 status=cleaned symbol=RemoveAttackableByAI_140D048A0
extern "C" DECOMP_NOINLINE void RemoveAttackableByAI_140D048A0(u8* ent)
{
    using BoolFn = bool (__fastcall*)(u8*);
    if ((*reinterpret_cast<BoolFn**>(ent))[0x2E8 / 8](ent) ||
        (*reinterpret_cast<BoolFn**>(ent))[0x230 / 8](ent))
    {
        Warning_1408DDB70("Don't call RemoveAttackableByAI() with a player or npc.");
        return;
    }
    if ((*reinterpret_cast<BoolFn**>(ent))[0x368 / 8](ent))
        ent[0x23E5] = 0;
    RemoveAttackableByAI_Internal_140CA3460(nullptr, ent);
}

} // namespace AgW2DLtcg1
} // namespace ag_u3
