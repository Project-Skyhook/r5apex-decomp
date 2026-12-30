// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <malloc.h>

// --- Merged from sv_world_ops_fpprecise.cpp ---
namespace ag_u0 {
// Server entity lifecycle, world props, doors, triggers, trace filters, and server print/command helpers.


namespace AgS2FBatch1
{
struct Vector
{
    float x;
    float y;
    float z;
};

extern "C"
{
    u8* g_pEngineServer_14D4EC388;
    u8* g_pThreadCtxAlt_14D4EA680;
    const char* VariantToString_140C947A0(u8* var);
    const char* FormatString_140E38E30(const char* fmt, ...);
    void TraceHull_140EF9880(const Vector* start, const Vector* end, u8* filter, float radius, u8* extra, u8* out);
    u8* GetEntityOwner_140B5E5F0(u8* ent);
    char* FormatErrorMsg_140222110(char* buf, const char* msg);
    void ScriptWarn_141057610(u8* ctx, const char* msg);
}


// @decomp va=0x140d30b70 symbol=Server_PrintVariant_140D30B70 status=cleaned name=sub_140d30b70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PrintVariant_140D30B70(u8* self, u8* ctx)
{
    u8* var = ctx + 0x10;
    const char* s = VariantToString_140C947A0(var);
    if (s[0] != '\0')
    {
        u8** vt = *reinterpret_cast<u8***>(g_pEngineServer_14D4EC388);
        const char* line = FormatString_140E38E30("%s\n", VariantToString_140C947A0(var));
        reinterpret_cast<void (*)(u8*, const char*)>(vt[0xb8 / 8])(g_pEngineServer_14D4EC388, line);
    }
}

// @decomp va=0x140cb23a0 symbol=Trace_CheckTargetFlag_140CB23A0 status=cleaned name=sub_140cb23a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Trace_CheckTargetFlag_140CB23A0(const Vector* start, const Vector* end, u8* filter)
{
    u8 trace[0x180];
    TraceHull_140EF9880(start, end, filter, -1.5f, nullptr, trace);
    u8* ent = *reinterpret_cast<u8**>(trace + 0x60);
    if (ent && (*reinterpret_cast<u32*>(ent + 0x230) & 0x8000))
    {
        u8* owner = GetEntityOwner_140B5E5F0(ent);
        u8* sub = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(owner) + 0x258))(owner);
        if (sub && !sub[0x13fb] && sub[0x13fd])
            return sub;
    }
    return nullptr;
}

// @decomp va=0x140caa680 symbol=Entity_CheckPairCondition_140CAA680 status=cleaned name=sub_140caa680 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_CheckPairCondition_140CAA680(u8* self, u8* a2, u8* a3)
{
    if ((*reinterpret_cast<bool (**)(u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0xe38))(self, a3))
    {
        u8 stackBuf;
        if ((*reinterpret_cast<bool (**)(u8*, u8*, u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0xe40))(self, a3, a2, &stackBuf))
            return 0;
    }
    return 1;
}

// @decomp va=0x140cb2310 symbol=Entity_ValidateAI_140CB2310 status=cleaned name=sub_140cb2310 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_ValidateAI_140CB2310(u8* ent)
{
    char buf[0x120];
    if (!ent)
    {
        char* p = FormatErrorMsg_140222110(buf, "invalid ai handle\n");
        ScriptWarn_141057610(g_pThreadCtxAlt_14D4EA680, p + 9);
        return nullptr;
    }
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x230))(ent))
    {
        char* p = FormatErrorMsg_140222110(buf, "entity handle isn't an ai\n");
        ScriptWarn_141057610(g_pThreadCtxAlt_14D4EA680, p + 9);
        return nullptr;
    }
    return ent;
}
} // namespace AgS2FBatch1

namespace AgS2FBatch3
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x2c];
    s32 m_nTickCount;   // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;      // +0x78
};

using AgS2FBatch1::g_pEngineServer_14D4EC388;
using AgS2FBatch1::VariantToString_140C947A0;
using AgS2FBatch1::FormatString_140E38E30;

extern "C"
{
    CGlobalVarsBase* gpGlobals_14D4EC368;
    u8 g_PlayerHashA_142895798[];
    u8 g_PlayerHashB_142899260[];
    u8* g_pRng_14241D000;
    s32 AddAnimOverlay_140CCE1B0(u8* self, s32 a2, u8 a3, s32 a4);
    void UpdateAnimOverlay_140B439C0(u8* self, s32 slot);
    void LogError_1408DDB70(const char* fmt, ...);
    void SafeStrCpy_1411BD6D0(char* dst, const char* src, size_t maxLen);
    char* StrChr_14119E744(char* s, s32 ch);
    u8* HashLookup_14119FA5C(u8* key, s32 a2, u8* tableA, u8* tableB, s32 a5);
}


// @decomp va=0x140cce370 symbol=Ent_AddOverlay_140CCE370 status=cleaned name=sub_140cce370 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Ent_AddOverlay_140CCE370(u8* self, s32 val, s32 a3, u8 a4, s32 a5)
{
    s32 slot = AddAnimOverlay_140CCE1B0(self, a3, a4, a5);
    if (slot != -1)
    {
        s16 idx = *reinterpret_cast<s16*>(self + 0x58);
        if (idx != -1)
        {
            u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
            _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
        }
        *reinterpret_cast<s32*>(self + static_cast<s64>(slot) * 0x30 + 0x1210) = val;
        UpdateAnimOverlay_140B439C0(self, slot);
    }
    return slot;
}

// @decomp va=0x140cbf660 symbol=Ent_CallAndAdjust_140CBF660 status=cleaned name=sub_140cbf660 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Ent_CallAndAdjust_140CBF660(u8* self, u8* src, u8* retVal, s32* outVal, s32 addVal)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(src) + 0x180))(src);
    if (!ent || ent[0xda1])
        return nullptr;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) && ent[0x6106])
        *outVal = addVal + 0x80;
    return retVal;
}

// @decomp va=0x140d034b0 symbol=Ent_DispatchCommandVariant_140D034B0 status=cleaned name=sub_140d034b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DispatchCommandVariant_140D034B0(u8* self, u8* ctx)
{
    char buf[260];
    const char* s = VariantToString_140C947A0(ctx + 0x10);
    SafeStrCpy_1411BD6D0(buf, s, sizeof(buf));
    buf[259] = '\0';
    char* space = StrChr_14119E744(buf, ' ');
    if (space)
    {
        *space = '\0';
        char* arg = space + 1;
        for (char* colon = StrChr_14119E744(arg, ':'); colon; colon = StrChr_14119E744(arg, ':'))
            *colon = ',';
        (*reinterpret_cast<void (**)(u8*, char*, char*)>(*reinterpret_cast<u8**>(self) + 0xd8))(self, buf, arg);
    }
}

// @decomp va=0x140d30aa0 symbol=Server_ClientPrintVariant_140D30AA0 status=cleaned name=sub_140d30aa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_ClientPrintVariant_140D30AA0(u8* self, u8* ctx)
{
    u8* var = ctx + 0x10;
    if (VariantToString_140C947A0(var)[0] == '\0')
        return;
    u8* ent = HashLookup_14119FA5C(*reinterpret_cast<u8**>(ctx), 0, g_PlayerHashA_142895798, g_PlayerHashB_142899260, 0);
    if (!ent)
        return;
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx == -1)
        return;
    if ((gpGlobals_14D4EC368->m_pEdicts[static_cast<s64>(idx) * 2 + 0x40] & 1) == 0)
        return;
    u8** vt = *reinterpret_cast<u8***>(g_pEngineServer_14D4EC388);
    const char* line = FormatString_140E38E30("%s\n", VariantToString_140C947A0(var));
    reinterpret_cast<void (*)(u8*, s32, const char*)>(vt[0xd0 / 8])(g_pEngineServer_14D4EC388, idx, line);
}

// @decomp va=0x140c1fcd0 symbol=Shake_SetMagnitude_140C1FCD0 status=cleaned name=sub_140c1fcd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Shake_SetMagnitude_140C1FCD0(u8* self, float val)
{
    if (!self[0x15cc])
    {
        LogError_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    *reinterpret_cast<float*>(self + 0x13e8) = val;
    *reinterpret_cast<float*>(self + 0x1410) =
        (*reinterpret_cast<float (**)(u8*, float, float)>(g_pRng_14241D000 + 0x10))(reinterpret_cast<u8*>(&g_pRng_14241D000), -val, val);
    float m = *reinterpret_cast<float*>(self + 0x13e8);
    *reinterpret_cast<float*>(self + 0x1414) =
        (*reinterpret_cast<float (**)(u8*, float, float)>(g_pRng_14241D000 + 0x10))(reinterpret_cast<u8*>(&g_pRng_14241D000), -m, m);
    float m2 = *reinterpret_cast<float*>(self + 0x13e8);
    *reinterpret_cast<float*>(self + 0x1418) =
        (*reinterpret_cast<float (**)(u8*, float, float)>(g_pRng_14241D000 + 0x10))(reinterpret_cast<u8*>(&g_pRng_14241D000), m2, m2 + m2);
    if ((*reinterpret_cast<s32 (**)(u8*, s32, s32)>(g_pRng_14241D000 + 0x18))(reinterpret_cast<u8*>(&g_pRng_14241D000), 0, 1))
        *reinterpret_cast<float*>(self + 0x1418) *= -1.0f;
}
} // namespace AgS2FBatch3

namespace AgS2FSmall1
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;      // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;          // +0x78
};


struct HandleWrapper
{
    u8* pEnt;
};


struct NetVarS32_48C
{
    s32 val;
    void Set(s32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x48c;
            (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent) + 0x7b8))(ent, &val);
            val = v;
        }
    }
};


struct NetVarU8_499
{
    u8 val;
    void Set(u8 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x499;
            (*reinterpret_cast<void (**)(u8*, u8*)>(*reinterpret_cast<u8**>(ent) + 0x7e8))(ent, &val);
            val = v;
        }
    }
};

using AgS2FBatch3::gpGlobals_14D4EC368;
using AgS2FBatch3::LogError_1408DDB70;

extern "C"
{
    bool g_bInitDone_14F90DF9;
    u8* g_pSettingsTable_165E4B850;
    u8* g_pDefaultSub_165C4EAC8;
    void EntSetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
    void SpawnerV23Base_140CFA810(u8* self);
    void UTIL_Remove_140E37010(u8* ent);
    void ScriptPropBase_140DF8720(u8* self);
    void DoorThinkLoop_140C321B0(u8* self);
}


// @decomp va=0x140d02b60 symbol=Ent_SetDebounce_140D02B60 status=cleaned name=sub_140d02b60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_SetDebounce_140D02B60(u8* self, float val)
{
    if (val < 0.0f)
        LogError_1408DDB70("debounce parameter needs to be > 0");
    else
        *reinterpret_cast<float*>(self + 0x224) = val;
}

// @decomp va=0x140de35d0 symbol=Ent_CompareEdictIndex_140DE35D0 status=cleaned name=sub_140de35d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_CompareEdictIndex_140DE35D0(HandleWrapper* a, HandleWrapper* b)
{
    s16 idxA = *reinterpret_cast<s16*>(a->pEnt + 0x58);
    s16 idxB = *reinterpret_cast<s16*>(b->pEnt + 0x58);
    s32 ea = (idxA != -1) ? idxA : 0;
    s32 eb = (idxB != -1) ? idxB : 0;
    return ea < eb;
}

// @decomp va=0x140e0c3d0 symbol=CSpawner_OnDestroy_140E0C3D0 status=cleaned name=CSpawner::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawner_OnDestroy_140E0C3D0(u8* self)
{
    SpawnerV23Base_140CFA810(self);
    reinterpret_cast<NetVarU8_499*>(self + 0x499)->Set(2);
}

// @decomp va=0x140e0ff80 symbol=Ent_ZeroHealthAndRemove_140E0FF80 status=cleaned name=sub_140e0ff80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ZeroHealthAndRemove_140E0FF80(u8* self)
{
    NetVarS32_48C* pHealth = reinterpret_cast<NetVarS32_48C*>(self + 0x48c);
    if (pHealth->val > 0)
        pHealth->Set(0);
    UTIL_Remove_140E37010(self + 0x40);
}

// @decomp va=0x140d2cd90 symbol=CBaseHelicopter_GetSpeed_140D2CD90 status=cleaned name=CBaseHelicopter::vfunc_498 subsys=server_and_world
extern "C" DECOMP_NOINLINE float CBaseHelicopter_GetSpeed_140D2CD90(u8* self)
{
    float overrideSpeed = *reinterpret_cast<float*>(self + 0x66d8);
    if (overrideSpeed != 0.0f)
        return overrideSpeed;
    u8* entry = g_pSettingsTable_165E4B850 + static_cast<s64>(*reinterpret_cast<s32*>(self + 0x5b40)) * 0x1e10;
    if (*reinterpret_cast<s32*>(self + 0x5a6c) >= 3)
        return *reinterpret_cast<float*>(entry + 0x1684);
    return *reinterpret_cast<float*>(entry + 0x1680);
}

// @decomp va=0x140dfb4d0 symbol=CScriptProp_OnReset_140DFB4D0 status=cleaned name=CScriptProp::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptProp_OnReset_140DFB4D0(u8* self)
{
    if (!*reinterpret_cast<u8**>(self + 0x68))
        *reinterpret_cast<u8**>(self + 0x68) = g_pDefaultSub_165C4EAC8;
    ScriptPropBase_140DF8720(self);
    reinterpret_cast<NetVarU8_499*>(self + 0x499)->Set(0);
}

// @decomp va=0x140c322e0 symbol=Door_WaitCloseThink_140C322E0 status=cleaned name=sub_140c322e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Door_WaitCloseThink_140C322E0(u8* self)
{
    if (gpGlobals_14D4EC368->m_flCurTime > *reinterpret_cast<float*>(self + 0xb20))
    {
        UTIL_Remove_140E37010(self + 0x40);
        return;
    }
    DoorThinkLoop_140C321B0(self);
    EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime, nullptr);
}

// @decomp va=0x140c5b180 symbol=Ent_GetHealthFrac_140C5B180 status=cleaned name=sub_140c5b180 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Ent_GetHealthFrac_140C5B180(u8* ent)
{
    if (!ent)
    {
        LogError_1408DDB70("GetHealthFrac: invalid ent\n");
        return 0.0f;
    }
    float maxHp = static_cast<float>(*reinterpret_cast<s32*>(ent + 0x488));
    if (maxHp <= 0.0f)
        return 1.0f;
    return static_cast<float>(*reinterpret_cast<s32*>(ent + 0x48c)) / maxHp;
}
} // namespace AgS2FSmall1

namespace AgS2FSmall2
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;          // +0x78
};

using AgS2FBatch3::gpGlobals_14D4EC368;
using AgS2FSmall1::EntSetNextThink_140B5CEC0;

extern "C"
{
    void AddEffects_140B59DB0(u8* self, u32 fx);
    void HealthKitBaseReset_140D664D0(u8* self);
}




static inline void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}


// @decomp va=0x140c941f0 symbol=CHealthKit_OnReset_140C941F0 status=cleaned name=CHealthKit::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CHealthKit_OnReset_140C941F0(u8* self)
{
    HealthKitBaseReset_140D664D0(self);
    *reinterpret_cast<float*>(self + 0x5bc) = 1000000.0f;
    float* pMax = reinterpret_cast<float*>(self + 0x5c4);
    if (*pMax != 1000000.0f)
    {
        MarkEdictChanged(self);
        *pMax = 1000000.0f;
    }
}

// @decomp va=0x140cd2770 symbol=Ent_FormatPlayerIndex_140CD2770 status=cleaned name=sub_140cd2770 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Ent_FormatPlayerIndex_140CD2770(u8* self, u8* ent, u8* ret, s32* outIdx)
{
    if (!ent || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        return nullptr;
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    *outIdx = (idx != -1) ? idx : 0;
    return ret;
}

// @decomp va=0x140d43b80 symbol=Door_HideWithChild_140D43B80 status=cleaned name=sub_140d43b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Door_HideWithChild_140D43B80(u8* self)
{
    AddEffects_140B59DB0(self, 0x20u);
    u8* child = *reinterpret_cast<u8**>(self + 0xbc8);
    if (child)
    {
        AddEffects_140B59DB0(child, 0x20u);
        EntSetNextThink_140B5CEC0(child, -1.0f, nullptr);
    }
    EntSetNextThink_140B5CEC0(self, -1.0f, nullptr);
    *reinterpret_cast<u64*>(self + 0x38) = 0;
}
} // namespace AgS2FSmall2

namespace AgS2FSmall3
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;      // +0x34
    u8 pad38[0x08];
    s32 m_nMaxEntities;     // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;          // +0x78
};

using AgS2FBatch3::gpGlobals_14D4EC368;
using AgS2FSmall1::EntSetNextThink_140B5CEC0;
using AgS2FSmall1::UTIL_Remove_140E37010;

extern "C"
{
    void TriggerBaseV23_140CFA810(u8* self);
    void TriggerLookBaseV23_140E271F0(u8* self);
    void TriggerLookThink_140E298C0(u8* self);
}


// @decomp va=0x140e29ad0 symbol=CTriggerLook_OnReset_140E29AD0 status=cleaned name=CTriggerLook::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerLook_OnReset_140E29AD0(u8* self)
{
    *reinterpret_cast<u32*>(self + 0xd10) = 0xffffffffu;
    *reinterpret_cast<float*>(self + 0xd1c) = -1.0f;
    self[0xd28] = 0;
    TriggerBaseV23_140CFA810(self);
    TriggerLookBaseV23_140E271F0(self);
    if (*reinterpret_cast<float*>(self + 0xb18) == 0.0f)
        *reinterpret_cast<float*>(self + 0xb18) = 0.2f;
    *reinterpret_cast<float*>(self + 0xb18) = -1.0f;
    *reinterpret_cast<void (**)(u8*)>(self + 0x490) = TriggerLookThink_140E298C0;
}

// @decomp va=0x140c079d0 symbol=Ent_RemoveAfterLifetime_140C079D0 status=cleaned name=sub_140c079d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_RemoveAfterLifetime_140C079D0(u8* self)
{
    if (*reinterpret_cast<float*>(self + 0xdc4) < 0.0f)
        return;
    if (gpGlobals_14D4EC368->m_flCurTime > *reinterpret_cast<float*>(self + 0xdc0) + *reinterpret_cast<float*>(self + 0xdc4))
        UTIL_Remove_140E37010(self + 0x40);
    EntSetNextThink_140B5CEC0(self, *reinterpret_cast<float*>(self + 0xdc0) + *reinterpret_cast<float*>(self + 0xdc4), nullptr);
}

// @decomp va=0x140d46ac0 symbol=CTempEntTester_Think_140D46AC0 status=cleaned name=CTempEntTester::vfunc_44 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTempEntTester_Think_140D46AC0(u8* self)
{
    u8* tester = *reinterpret_cast<u8**>(self + 0xb10);
    if (!tester)
    {
        UTIL_Remove_140E37010(self + 0x40);
        return;
    }
    (*reinterpret_cast<void (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(tester) + 0x18))(
        tester, self + 0x554, self + 0x560);
    EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime + 1.0f, nullptr);
    if (gpGlobals_14D4EC368->m_flCurTime >= *reinterpret_cast<float*>(self + 0xb18))
        UTIL_Remove_140E37010(self + 0x40);
}
} // namespace AgS2FSmall3
} // namespace ag_u0

// --- Merged from sv_world_ops_fpprecise_10.cpp ---
namespace ag_u1 {
// Server game interface entity lookup and activation vfuncs.


namespace AgW2BWorldServerIf
{
struct CBaseEntity
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0x62a6];
    s32 m_nState6300;           // +0x6300
    u8 pad6304[0xb35];
    u8 m_bFlag6e39;             // +0x6e39
    u8 pad6e3a[0xa9e];
    void* m_pSub78d8;           // +0x78d8
};

struct EdictTable
{
    u8 pad00[0x3c040];
    CBaseEntity* m_ents[1];     // +0x3c040
};

struct CGlobalVarsBase
{
    u8 pad00[0x34];
    s32 m_nMaxClients;          // +0x34
    u8 pad38[0x40];
    EdictTable* m_pEdicts;      // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern void* g_pMapObj_14D4EC360;
    extern void* g_pEngineServer_14D4EC388;
    extern char g_EmptyStr_141324120[];
    extern s32 g_bFlag_14D4ECC74;

    void ServerGameClientsDo_140D31060(void* ent, void* arg);
    s32 ServerGameDLLDo_140C61770(u32 val);
    void ServerGameEntsAlt_140E37010(void* sub);
    void ClientFinalize_140DD8BD0(CBaseEntity* ent);
    void ClientFinalizeSub_140DD93E0(CBaseEntity* ent);
    void ServerGameEntsAfter_140E3F020();
}

static __forceinline void* EdictToEntity(s16 idx)
{
    return (idx == -1) ? nullptr : gpGlobals_14D4EC368->m_pEdicts->m_ents[idx];
}

static __forceinline CBaseEntity* GetPlayerByIndex(s32 idx)
{
    if (idx <= 0 || idx > gpGlobals_14D4EC368->m_nMaxClients)
        return nullptr;
    return static_cast<CBaseEntity*>(EdictToEntity(static_cast<s16>(idx)));
}

typedef bool (*FnBool)(void*);
typedef bool (*FnBoolInt)(void*, s32);
typedef void (*FnVoid)(void*);
typedef void (*FnVoidInt)(void*, s32);
typedef void* (*FnPtrInt)(void*, s32);
typedef const char* (*FnStrPtr)(void*, void*);

// @decomp va=0x140d5f330 size=86 symbol=CServerGameClients_vfunc_6_140D5F330 status=cleaned name=CServerGameClients::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_vfunc_6_140D5F330(void* self, s16 edictIdx, void* arg3)
{
    void* ent = EdictToEntity(edictIdx);
    if (!ent || !reinterpret_cast<FnBool>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        ent = nullptr;
    ServerGameClientsDo_140D31060(ent, arg3);
}

// @decomp va=0x140d56d10 size=94 symbol=CServerGameDLL_vfunc_32_140D56D10 status=cleaned name=CServerGameDLL::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_vfunc_32_140D56D10(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(EdictToEntity(edictIdx));
    if (!ent)
        return -1;
    if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        return -2;
    return ServerGameDLLDo_140C61770(*reinterpret_cast<u32*>(ent + 0x634c));
}

// @decomp va=0x140d5ae40 size=99 symbol=CServerGameEnts_vfunc_7_140D5AE40 status=cleaned name=CServerGameEnts::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* CServerGameEnts_vfunc_7_140D5AE40(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(EdictToEntity(edictIdx));
    s32 modelIdx = *reinterpret_cast<s16*>(ent + 0xde);
    if (modelIdx > 0)
    {
        void* p = reinterpret_cast<FnPtrInt>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x08 / 8])(g_pMapObj_14D4EC360, modelIdx);
        if (!p)
            return g_EmptyStr_141324120;
        return reinterpret_cast<FnStrPtr>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x18 / 8])(g_pMapObj_14D4EC360, p);
    }
    return g_EmptyStr_141324120;
}

// @decomp va=0x140d5ea00 size=111 symbol=CServerGameEnts_vfunc_22_140D5EA00 status=cleaned name=CServerGameEnts::vfunc_22 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_vfunc_22_140D5EA00(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(gpGlobals_14D4EC368->m_pEdicts->m_ents[edictIdx]);
    if (!ent)
        return;
    if ((*reinterpret_cast<u8*>(ent + 0x230) & 1) != 0)
        return;
    if (g_bFlag_14D4ECC74 != 0)
    {
        ServerGameEntsAlt_140E37010(ent + 0x40);
        return;
    }
    *reinterpret_cast<u32*>(ent + 0x230) |= 1;
    void** vt = *reinterpret_cast<void***>(ent);
    reinterpret_cast<FnVoid>(vt[0x430 / 8])(ent);
    reinterpret_cast<FnVoidInt>((*reinterpret_cast<void***>(ent))[0x08 / 8])(ent, 1);
}

// @decomp va=0x140d5bfb0 size=208 symbol=CServerGameEnts_vfunc_12_140D5BFB0 status=cleaned name=CServerGameEnts::vfunc_12 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_vfunc_12_140D5BFB0(void* self)
{
    for (s32 i = 1; i <= gpGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        CBaseEntity* ent = GetPlayerByIndex(i);
        if (!ent || ent->m_nState6300 == 2)
            continue;
        if (!reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(g_pEngineServer_14D4EC388))[0x208 / 8])(
                g_pEngineServer_14D4EC388, ent->m_nEdict - 1))
            continue;
        if (!ent->m_bFlag6e39)
            continue;
        if (reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(g_pEngineServer_14D4EC388))[0x1f0 / 8])(
                g_pEngineServer_14D4EC388, ent->m_nEdict - 1))
            continue;
        ClientFinalize_140DD8BD0(ent);
        if (ent->m_pSub78d8)
            ClientFinalizeSub_140DD93E0(ent);
    }
    ServerGameEntsAfter_140E3F020();
}

} // namespace AgW2BWorldServerIf
} // namespace ag_u1

// --- Merged from sv_world_ops_fpprecise_11.cpp ---
namespace ag_u2 {
// Server and world netvar float setter and ConVar accessor.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct CGlobalVarsBase {
    u8 pad00[0x10];
    float m_curtime; // 0x10
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField {
    T m_val;

    __forceinline void operator=(const T& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }
};

struct CNetVarOwner {
    void** vtable;
    u8 pad08[0x10c];
    CNetVarField<float, 0x114, 0x6a0> m_f114; // 0x114
    CNetVarField<float, 0x118, 0x6b8> m_f118; // 0x118
};

static __forceinline float Clamp01(float val, float lo, float hi) {
    float v = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(val), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(v), _mm_set_ss(hi)));
}

extern "C" {
    extern CGlobalVarsBase* g_pGlobals_14d4ec368; // 0x14d4ec368
    extern void** g_pCvar_14d40b300;              // 0x14d40b300

// @decomp va=0x140d09fb0 size=230 status=cleaned symbol=sub_140d09fb0
void __fastcall sub_140d09fb0(CNetVarOwner* self, float a, float b) {
    self->m_f114 = Clamp01(a, 0.0f, 1.0f);
    if (b >= 0.0f) {
        self->m_f118 = b + g_pGlobals_14d4ec368->m_curtime;
    } else {
        self->m_f118 = FLT_MAX;
    }
}

// @decomp va=0x140d53ba0 size=214 status=cleaned symbol=CGameDLL_ConVarAccessor_vfunc0
bool __fastcall CGameDLL_ConVarAccessor_vfunc0(void* /*self*/, void* var) {
    typedef bool(__fastcall* FnBool)(void*);
    typedef bool(__fastcall* FnBoolInt)(void*, s32);
    typedef const char*(__fastcall* FnStr)(void*);
    typedef void(__fastcall* FnVoidPtr)(void*, void*);
    typedef void*(__fastcall* FnPtrStr)(void*, const char*);

    bool bSet = reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(var))[0x10 / 8])(var, 0x2000);
    void* pOrig = nullptr;
    if (bSet && !reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
        void* pParent = *reinterpret_cast<void**>(reinterpret_cast<u8*>(var) + 0x48);
        pOrig = *reinterpret_cast<void**>(reinterpret_cast<u8*>(pParent) + 0x50);
    }

    reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(g_pCvar_14d40b300))[0x48 / 8])(g_pCvar_14d40b300, var);

    void** cvVt = *reinterpret_cast<void***>(g_pCvar_14d40b300);
    const char* name = reinterpret_cast<FnStr>((*reinterpret_cast<void***>(var))[0x30 / 8])(var);
    void* pFound = reinterpret_cast<FnPtrStr>(cvVt[0x60 / 8])(g_pCvar_14d40b300, name);
    if (pFound) {
        if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
            void* pTarget = reinterpret_cast<u8*>(var) + 0x40;
            reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(pTarget))[0x18 / 8])(pTarget, pFound);
        }
    } else if (bSet && pOrig) {
        if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
            void* pTarget = reinterpret_cast<u8*>(var) + 0x40;
            reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(pTarget))[0x18 / 8])(pTarget, pOrig);
        }
    }
    return true;
}

} // extern "C"
} // namespace ag_u2

// --- Merged from sv_world_ops_fpprecise_12.cpp ---
namespace ag_u3 {
// Server entity filters, pusher enumerators, debug overlays, and script random push.


namespace AgW6AEntityHelpers
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

struct SQRefObj
{
    void** vtbl;
    u32 uiRef;
};

struct SQObject16
{
    u32 type;
    u32 pad04;
    union
    {
        s32 nVal;
        u64 uVal;
        SQRefObj* pObj;
    };
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern void* g_pRandomStream_14241D000;

    void VehiclePusherEnum_140E3EEB0(void* ctx, CBaseEntity* ent, void* extra);
    void PusherEnum_140DD8960(void* ctx, CBaseEntity* ent);
    s32 DebugOverlayBase_140CE5C70(u8* self);
    void V_snprintf_14047CBE0(char* buf, s64 size, const char* fmt, ...);
    void DrawOverlayText_140CE53E0(u8* self, s32 line, const char* text, float dur, s32 r, s32 g, s32 b, s32 a);
    bool SqGetEntity_1410586E0(u8* vm, u8** outEnt);
    void PushEnt_140B38440(u8* vm, u8* ent);
    void ThrowError_141055B50(void* stack, u8* vm);
}

static __forceinline CBaseEntity* ResolveEHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140cb4e60 symbol=CEntityFilter_Check_140CB4E60 status=cleaned name=sub_140cb4e60 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEntityFilter_Check_140CB4E60(u8* self, CBaseEntity* ent)
{
    if (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x5e0) & 0x1000u)
    {
        bool ok = reinterpret_cast<bool (*)(CBaseEntity*)>(ent->vftable[0x230 / 8])(ent);
        *reinterpret_cast<CBaseEntity**>(self + 8) = ok ? ent : nullptr;
        return false;
    }
    return true;
}

// @decomp va=0x140e3efd0 symbol=CVehiclePusherFinderEnum_vfunc_1_140E3EFD0 status=cleaned name=CVehiclePusherFinderEnum::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVehiclePusherFinderEnum_vfunc_1_140E3EFD0(u8* self, CBaseEntity* handleHolder)
{
    CBaseEntity* ent = ResolveEHandle(handleHolder->m_hEnt);
    VehiclePusherEnum_140E3EEB0(*reinterpret_cast<void**>(self + 8), ent, self + 0x10);
}

// @decomp va=0x140dd8b90 symbol=CPusherFinderEnum_vfunc_1_140DD8B90 status=cleaned name=CPusherFinderEnum::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPusherFinderEnum_vfunc_1_140DD8B90(u8* self, CBaseEntity* handleHolder)
{
    CBaseEntity* ent = ResolveEHandle(handleHolder->m_hEnt);
    PusherEnum_140DD8960(*reinterpret_cast<void**>(self + 8), ent);
}

// @decomp va=0x140d2a5d0 symbol=CBaseEntity_FilterCheck_140D2A5D0 status=cleaned name=shared_vfunc_d2a5d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseEntity_FilterCheck_140D2A5D0(u8* self, void* a, void* b, void* c, void* d)
{
    void* inner = *reinterpret_cast<void**>(self + 8);
    if (inner && reinterpret_cast<bool (*)(void*, void*, void*, void*, void*)>(
                     static_cast<void**>(*static_cast<void**>(inner))[0x20 / 8])(inner, a, b, c, d))
        return true;
    return false;
}

// @decomp va=0x140c45a70 symbol=SQVM_PushRandomInt_140C45A70 status=cleaned name=sub_140c45a70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQVM_PushRandomInt_140C45A70(u8* vm)
{
    SQObject16 obj;
    obj.type = 0x5000002u;
    obj.pad04 = 0;
    obj.uVal = 0;
    auto* rnd = reinterpret_cast<u8*>(&g_pRandomStream_14241D000);
    obj.nVal = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(rnd) + 0x28))(rnd);
    s32 top = *reinterpret_cast<s32*>(vm + 0x78);
    *reinterpret_cast<s32*>(vm + 0x78) = top + 1;
    auto* slot = *reinterpret_cast<SQObject16**>(vm + 0x88) + static_cast<u32>(top);
    if (slot->type & 0x08000000u)
    {
        SQRefObj* old = slot->pObj;
        *slot = obj;
        if (--old->uiRef == 0)
            reinterpret_cast<void (*)(SQRefObj*)>(old->vtbl[1])(old);
        return 1;
    }
    *slot = obj;
    return 1;
}

// @decomp va=0x140d4d2b0 symbol=CBreakable_DrawDebugTextOverlays_140D4D2B0 status=cleaned name=CBreakable::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CBreakable_DrawDebugTextOverlays_140D4D2B0(u8* self)
{
    s32 line = DebugOverlayBase_140CE5C70(self);
    if (!(*reinterpret_cast<u8*>(self + 0x5e0) & 1))
        return line;
    char buf[0x200];
    if (*reinterpret_cast<s32*>(self + 0x488) != 0)
    {
        V_snprintf_14047CBE0(buf, sizeof(buf), "Health: %i", *reinterpret_cast<s32*>(self + 0x48c));
        DrawOverlayText_140CE53E0(self, line, buf, 0.0f, 0xff, 0xff, 0xff, 0xff);
        ++line;
    }
    const char* propData = *reinterpret_cast<const char**>(self + 0xbf8);
    if (propData)
    {
        V_snprintf_14047CBE0(buf, sizeof(buf), "Base PropData: %s", propData);
        DrawOverlayText_140CE53E0(self, line, buf, 0.0f, 0xff, 0xff, 0xff, 0xff);
        return line + 1;
    }
    return line;
}

// @decomp va=0x140e6d390 symbol=SQ_GetSubEnt67A0_140E6D390 status=cleaned name=sub_140e6d390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetSubEnt67A0_140E6D390(u8* vm)
{
    u8* target;
    if (!SqGetEntity_1410586E0(vm, &target))
        return -1;
    u8* subEnt;
    if (target[0x67b8] != 0)
    {
        u32 h = *reinterpret_cast<u32*>(target + 0x67a0);
        if (h != 0xffffffffu)
        {
            EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
            subEnt = (info->m_SerialNumber == (h >> 16)) ? reinterpret_cast<u8*>(info->m_pEntity) : nullptr;
        }
        else
        {
            subEnt = nullptr;
        }
    }
    else
    {
        subEnt = nullptr;
    }
    PushEnt_140B38440(vm, subEnt);
    u8* shared = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(shared + 0x4438) == 0)
        return 1;
    ThrowError_141055B50(*reinterpret_cast<void**>(shared + 0x4428), vm);
    return -1;
}

} // namespace AgW6AEntityHelpers
} // namespace ag_u3

// --- Merged from sv_world_ops_fpprecise_13.cpp ---
namespace ag_u4 {
// Server world plane check, name table lookup, asset precache loops, and typed KeyValue reader.


namespace AgW6BWorldHelpers
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct KeyValOut
{
    u64 val;
    u32 pad08;
    u16 pad0c;
    u16 type;
};

extern "C"
{
    extern void* g_pParticleSysA_14D4EC398;
    extern void* g_pParticleSysB_14D4EC378;
    extern u8 g_FieldDefs_165C41D60[];
    extern const char* g_Names_169514B30[];
    extern s32 g_nNames_14D4EB698;

    bool Call318F80_140318F80(const Vector* a, float b, const Vector* c, const Vector* d, float e, float f);
    s32 PrecacheModel_140CFDCC0(const char* name);
    float KvGetFloat_140474A20(void* kv, s32 a, float def);
    s32 KvGetInt_1404748F0(void* kv, s32 a, s32 def);
    const char* KvGetStr_140474AE0(void* kv, s32 a, const char* def);
}

// @decomp va=0x140de4ab0 symbol=PlaneCheckAndCall_140DE4AB0 status=cleaned name=sub_140de4ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PlaneCheckAndCall_140DE4AB0(const Vector* pt, float dist, const Vector* orig, const Vector* normal, float tol, float e, float f)
{
    float d = (pt->y - orig->y) * normal->y + (pt->x - orig->x) * normal->x + (pt->z - orig->z) * normal->z - dist;
    if (d > tol)
        return false;
    return Call318F80_140318F80(pt, dist, orig, normal, f, e);
}

// @decomp va=0x140c32920 symbol=FindNameIndex_140C32920 status=cleaned name=sub_140c32920 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 FindNameIndex_140C32920(const char* name)
{
    for (s32 i = 0; i < g_nNames_14D4EB698; ++i)
    {
        const char* cur = g_Names_169514B30[i];
        if (strcmp(cur ? cur : "", name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140c79c60 symbol=PrecacheType7Fields_140C79C60 status=cleaned name=sub_140c79c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheType7Fields_140C79C60(u8* base, const u16* desc)
{
    for (u64 i = 0; i < desc[2]; ++i)
    {
        u8* entry = base + (desc[1] + 0x255 + i) * 16;
        if (*reinterpret_cast<u16*>(entry + 2) == 0)
            continue;
        u8* def = g_FieldDefs_165C41D60 + static_cast<u64>(*reinterpret_cast<u16*>(entry)) * 32;
        if (def[0x10] != 7)
            continue;
        u16 off = *reinterpret_cast<u16*>(entry + 4);
        if (off != 0)
            PrecacheModel_140CFDCC0(reinterpret_cast<const char*>(base + 0x6f8 + off));
    }
}

// @decomp va=0x140c79d00 symbol=PrecacheType5Fields_140C79D00 status=cleaned name=sub_140c79d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheType5Fields_140C79D00(u8* base, const u16* desc)
{
    for (u32 i = 0; i < desc[2]; ++i)
    {
        u32 slot = desc[1] + i;
        u8* entry = base + (static_cast<u64>(slot) + 0x255) * 16;
        if (*reinterpret_cast<u16*>(entry + 2) == 0)
            continue;
        u8* def = g_FieldDefs_165C41D60 + static_cast<u64>(*reinterpret_cast<u16*>(entry)) * 32;
        if (def[0x10] != 5)
            continue;
        const char* str = reinterpret_cast<const char*>(base + 0x6f8 + *reinterpret_cast<u16*>(entry + 4));
        if (str[0] == '\0')
            continue;
        u8 flags = def[0x11];
        if (flags & 4)
        {
            void* sys = g_pParticleSysA_14D4EC398;
            reinterpret_cast<void (*)(void*, u8, const char*, s32, void*)>((*reinterpret_cast<void***>(sys))[0x40 / 8])(sys, 1, str, -1, nullptr);
        }
        else if (flags & 8)
        {
            void* sys = g_pParticleSysB_14D4EC378;
            reinterpret_cast<void (*)(void*, u8, const char*, s32, void*)>((*reinterpret_cast<void***>(sys))[0x40 / 8])(sys, 1, str, -1, nullptr);
        }
        else if (flags & 0x10)
        {
            PrecacheModel_140CFDCC0(str);
        }
    }
}

// @decomp va=0x140c47290 symbol=Kv_ReadTypedValue_140C47290 status=cleaned name=sub_140c47290 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Kv_ReadTypedValue_140C47290(u8* kv, KeyValOut* out)
{
    if (!kv)
        return;
    switch (static_cast<s8>(kv[0x28]))
    {
    case 1:
    {
        const char* s = KvGetStr_140474AE0(kv, 0, "");
        out->type = 0x22;
        out->val = reinterpret_cast<u64>(s);
        break;
    }
    case 2:
    {
        s32 v = KvGetInt_1404748F0(kv, 0, 0);
        out->type = 5;
        *reinterpret_cast<s32*>(&out->val) = v;
        break;
    }
    case 3:
        *reinterpret_cast<float*>(&out->val) = KvGetFloat_140474A20(kv, 0, 0.0f);
        out->type = 1;
        break;
    }
}

} // namespace AgW6BWorldHelpers
} // namespace ag_u4

// --- Merged from sv_world_ops_fpprecise_2.cpp ---
namespace ag_u5 {
// Server player timers/observation/overrides, squad creation, animation control, and NPC/combat helpers.


namespace AgS2FBatch1
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;  // +0x34
    u8 pad38[0x0c];
    float m_flFrameTime; // +0x44
    u8 pad48[0x30];
    u8* m_pEdicts;      // +0x78
};


struct NetVarFloat_5C48
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x1b8;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C98
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x208;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C9C
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x20c;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C"
{
    CGlobalVarsBase* gpGlobals_14D4EC368;
    u8 g_SquadName_165C4EEF0[];
    u8 g_SquadTable_1657893A8[];
    u8 g_AnimTable_14D4EB700[];
    void LogError_1408DDB70(const char* fmt, ...);
    void AnimBlend_140C2F830(u8* anim, float curTime, u32 seq);
    void AnimFinish_140C2F740(u8* anim);
    void EntClearFlag_140B59DB0(u8* ent, s32 flag);
    void FormatBuf_14047CBE0(char* buf, size_t size, const char* fmt, ...);
    const char* LookupString_14047BDA0(u8* table, const char* key);
    u8* FindOrCreateSquad_140CA35C0(u8* mgr, const char* name);
    void StopAnimRecord_140CBEA40(u8* recorder, u8* recData);
    void ReleaseAnimRecorder_140CBE870(u8* recData);
}


// @decomp va=0x140cc93b0 symbol=Entity_StopDisperseAnim_140CC93B0 status=cleaned name=sub_140cc93b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_StopDisperseAnim_140CC93B0(u8* self)
{
    if (!self[0xdc0])
    {
        LogError_1408DDB70("Anim_DisableSequenceTransition(): can only be called during a scripted animation sequence\n");
        return;
    }
    AnimBlend_140C2F830(self + 0xb60, gpGlobals_14D4EC368->m_flCurTime, *reinterpret_cast<u32*>(self + 0xda4));
    AnimFinish_140C2F740(self + 0xb60);
    EntClearFlag_140B59DB0(self, 8);
}

// @decomp va=0x140ca36b0 symbol=Squad_CreateAutoSquad_140CA36B0 status=cleaned name=sub_140ca36b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Squad_CreateAutoSquad_140CA36B0()
{
    char name[32];
    FormatBuf_14047CBE0(name, sizeof(name), "%s%d", "AutoSquad_", *reinterpret_cast<s32*>(g_SquadName_165C4EEF0));
    const char* found;
    const char* resolved = (name[0] != '\0' && (found = LookupString_14047BDA0(g_SquadTable_1657893A8, name)) != nullptr && found[0] != '\0') ? found : nullptr;
    u8* squad = FindOrCreateSquad_140CA35C0(g_SquadName_165C4EEF0, resolved);
    *reinterpret_cast<u32*>(squad + 0x114) |= 1;
}

// @decomp va=0x140dd99e0 symbol=Player_StopAnimRecording_140DD99E0 status=cleaned name=sub_140dd99e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Player_StopAnimRecording_140DD99E0(u8* self, u8* recorder)
{
    u8* rec = *reinterpret_cast<u8**>(self + 0x78d8);
    if (!rec)
    {
        LogError_1408DDB70("Player is not recording animation; nothing to stop");
        return false;
    }
    StopAnimRecord_140CBEA40(recorder, rec);
    u8* cur = *reinterpret_cast<u8**>(self + 0x78d8);
    if (!cur[0x32c])
    {
        s16 refCount = *reinterpret_cast<s16*>(cur + 0x32e) - 1;
        *reinterpret_cast<s16*>(cur + 0x32e) = refCount;
        s64 animIdx = *reinterpret_cast<s32*>(cur + 0x320);
        if (*reinterpret_cast<u32*>(g_AnimTable_14D4EB700 + animIdx * 16) != 0xa000080u && refCount <= 0)
        {
            ReleaseAnimRecorder_140CBE870(cur);
        }
    }
    *reinterpret_cast<u8**>(self + 0x78d8) = nullptr;
    return true;
}

// @decomp va=0x140dd6470 symbol=Player_SetAnimNearZ_140DD6470 status=cleaned name=sub_140dd6470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetAnimNearZ_140DD6470(u8* self, float val)
{
    if (val < 0.0f || val > 16.0f)
    {
        LogError_1408DDB70("Anim near Z of %g out of range [0,16]", val);
        return;
    }
    reinterpret_cast<NetVarFloat_5C48*>(self + 0x5c48)->Set(val);
}

// @decomp va=0x140dd5340 symbol=Player_SetTimerA_140DD5340 status=cleaned name=sub_140dd5340 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimerA_140DD5340(u8* self)
{
    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(globals->m_flCurTime);
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(kZero);
}

// @decomp va=0x140dd53d0 symbol=Player_SetTimerB_140DD53D0 status=cleaned name=sub_140dd53d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimerB_140DD53D0(u8* self)
{
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(kZero);
    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(globals->m_flCurTime);
}
} // namespace AgS2FBatch1

namespace AgS2FBatch3
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x2c];
    s32 m_nTickCount;   // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;      // +0x78
};


struct NetVarFloat_5C94
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x204;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C98
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x208;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C9C
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x20c;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

using AgS2FBatch1::gpGlobals_14D4EC368;
using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    void PlayerPreCheckA_140BFA0D0(u8* player);
    void PlayerPreCheckB_140BE1E40(u8* player);
    bool PlayerApplyAction_140C6FF30(u8* player, u8* a2, u8* a3, u8* a4, u8* a5);
}


// @decomp va=0x140c71010 symbol=Player_CheckAndApply_140C71010 status=cleaned name=sub_140c71010 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Player_CheckAndApply_140C71010(u8* player, u8* a2, u8* a3, u8* a4, u8* a5)
{
    if (!player || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(player) + 0x2e8))(player))
    {
        LogError_1408DDB70("No player given");
        return false;
    }
    PlayerPreCheckA_140BFA0D0(player);
    PlayerPreCheckB_140BE1E40(player);
    return PlayerApplyAction_140C6FF30(player, a2, a3, a4, a5);
}

// @decomp va=0x140dd5460 symbol=Player_ResetAndStampTimers_140DD5460 status=cleaned name=sub_140dd5460 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_ResetAndStampTimers_140DD5460(u8* self)
{
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(kZero);
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(kZero);
    auto* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C94*>(self + 0x5c94)->Set(globals->m_flCurTime);
}
} // namespace AgS2FBatch3

namespace AgS2FBatch4
{
struct Vector
{
    float x;
    float y;
    float z;
};

using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    u8* g_pConVarRange_1423A2088;
    void ObserveTargetSet_140DBCDD0(u8* self, u8* target);
    void SetObserverMode_140DBCB00(u8* self, s32 mode);
    s32 FindAttachment_140CC53A0(u8* self, s32 id);
    bool CheckBoneFlag_140B4C790(u8* self, s32 idx, s32 flag);
}


// @decomp va=0x140dbca30 symbol=Player_StartFirstPersonObserve_140DBCA30 status=cleaned name=sub_140dbca30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_StartFirstPersonObserve_140DBCA30(u8* self, u8* target)
{
    if (!target)
    {
        LogError_1408DDB70("Target isn't valid.\n");
        ObserveTargetSet_140DBCDD0(self, nullptr);
        return;
    }
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(target) + 0x2e8))(target))
    {
        LogError_1408DDB70("You can only observe players in first person.\n");
        return;
    }
    if (target == self)
    {
        LogError_1408DDB70("You can't observe your own player.\n");
        return;
    }
    if (*reinterpret_cast<s32*>(target + 0x6280) != 0)
    {
        LogError_1408DDB70("You can't observe a player that is observing another player.\n");
        return;
    }
    ObserveTargetSet_140DBCDD0(self, target);
    SetObserverMode_140DBCB00(self, 5);
}

// @decomp va=0x140cd6c40 symbol=CBaseCombatCharacter_CheckDamageImpulse_140CD6C40 status=cleaned name=CBaseCombatCharacter::vfunc_358 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseCombatCharacter_CheckDamageImpulse_140CD6C40(u8* self, const Vector* vec)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    float mass = phys ? (*reinterpret_cast<float (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xd0))(phys) : 1.0f;
    float thresh = mass * *reinterpret_cast<float*>(g_pConVarRange_1423A2088 + 0x68);
    float lenSq = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
    if (lenSq > thresh * thresh)
        return true;
    s32 att = FindAttachment_140CC53A0(self, 0x93);
    if (att != -1 && CheckBoneFlag_140B4C790(self, att, 0x40))
        return false;
    return true;
}
} // namespace AgS2FBatch4

namespace AgS2FBatch5
{
using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    u8* g_pModelInfo_14D4EC360;
    const char* GetEntityDebugName_140B61E30(u8* self);
    u16 PrecacheModel_140CFDCC0(const char* name);
    void PlayerModelChanged_140DBBAF0(u8* self);
}


// @decomp va=0x140dddaf0 symbol=Player_SetOverrideModel_140DDDAF0 status=cleaned name=sub_140dddaf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetOverrideModel_140DDDAF0(u8* self, const char* modelName)
{
    if (!modelName)
    {
        LogError_1408DDB70("Provided model name is not valid. Trying to set arms model override for player %d.", GetEntityDebugName_140B61E30(self));
        return;
    }
    if (strlen(modelName) > 0x100)
    {
        LogError_1408DDB70("Model name exceeds max len %d. Trying to set body model override for player %s", 0x100, GetEntityDebugName_140B61E30(self));
        return;
    }
    if (modelName[0] != '\0')
    {
        s32 idx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pModelInfo_14D4EC360) + 0x10))(
            g_pModelInfo_14D4EC360, modelName);
        if (idx <= 0)
            PrecacheModel_140CFDCC0(modelName);
    }
    strcpy(reinterpret_cast<char*>(self + 0x7de5), modelName);
    PlayerModelChanged_140DBBAF0(self);
}
} // namespace AgS2FBatch5

namespace AgS2FSmall1
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;      // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;          // +0x78
};


struct NetVarF32_5CA0
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};

using AgS2FBatch1::gpGlobals_14D4EC368;


// @decomp va=0x140dd5520 symbol=Player_SetTimer5CA0_140DD5520 status=cleaned name=sub_140dd5520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimer5CA0_140DD5520(u8* self, float delay)
{
    float target = gpGlobals_14D4EC368->m_flCurTime + delay;
    reinterpret_cast<NetVarF32_5CA0*>(self + 0x5ca0)->Set(target);
}
} // namespace AgS2FSmall1

namespace AgS2FSmall2
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;          // +0x78
};

using AgS2FBatch1::gpGlobals_14D4EC368;

extern "C"
{
    void ClientGetMask_140C61490(s32 idx, u32* outMask);
    bool CheckNPCState_140E90AB0(u8* self, u8 flag);
    void ClearNPCSub_140CA31C0(u8* sub);
}




static inline void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}


// @decomp va=0x140dd7910 symbol=Player_RefreshClientMask_140DD7910 status=cleaned name=sub_140dd7910 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_RefreshClientMask_140DD7910(u8* self)
{
    u32 mask;
    ClientGetMask_140C61490(*reinterpret_cast<s16*>(self + 0x58) - 1, &mask);
    if (*reinterpret_cast<u32*>(self + 0x634c) != mask)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<u32*>(self + 0x634c) = mask;
    }
}

// @decomp va=0x140d823d0 symbol=NPC_TryClearSub_140D823D0 status=cleaned name=sub_140d823d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NPC_TryClearSub_140D823D0(u8** ppEnt)
{
    u8* ent = *ppEnt;
    s32 st = *reinterpret_cast<s32*>(ent + 0x5a6c);
    if (st == 0 || st == 7 || ent[0x5975] != 0)
        return;
    if (!CheckNPCState_140E90AB0(ent, ent[0x5a4c]))
        return;
    if ((*reinterpret_cast<u32*>(ent + 0x230) & 1u) != 0)
        return;
    if ((*reinterpret_cast<u32*>(ent + 0x5bfc) & 0x600000u) != 0)
        return;
    ClearNPCSub_140CA31C0(*reinterpret_cast<u8**>(ent + 0x5b48));
}
} // namespace AgS2FSmall2

namespace AgS2FSmall5
{
extern "C"
{
    void BumpAttachSeq_140DC5410(u8* self);
}


// @decomp va=0x140dda650 symbol=Player_SetDualAttachFloat_140DDA650 status=cleaned name=sub_140dda650 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetDualAttachFloat_140DDA650(u8* self, float val)
{
    float* pA = reinterpret_cast<float*>(self + 0x6894);
    if (*pA != val)
    {
        u8* owner = self + 0x6888;
        (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, pA);
        *pA = val;
        BumpAttachSeq_140DC5410(self);
    }
    float* pB = reinterpret_cast<float*>(self + 0x6898);
    if (*pB != val)
    {
        u8* owner = self + 0x6888;
        (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, pB);
        *pB = val;
        BumpAttachSeq_140DC5410(self);
    }
}
} // namespace AgS2FSmall5
} // namespace ag_u5

// --- Merged from sv_world_ops_fpprecise_3.cpp ---
namespace ag_u6 {
// Squirrel script bindings, save/restore data ops, KeyValues, string tables, containers, math/graph, and CRC32.


namespace AgS2FBatch1
{

struct EventSaveData
{
    u8 pad00[0x1c];
    s32 m_nFlags;       // +0x1c
    u8* m_pFirstNode;   // +0x20
};


struct SaveOpTarget
{
    u8* m_pData;        // +0x00
    u8 pad08[0x08];
    u8* m_pFieldDesc;   // +0x10
};


// @decomp va=0x140d0d950 symbol=CEventsSaveDataOps_Restore_140D0D950 status=cleaned name=CEventsSaveDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEventsSaveDataOps_Restore_140D0D950(u8* self, SaveOpTarget* target, u8* pRestore)
{
    u16 count = *reinterpret_cast<u16*>(target->m_pFieldDesc + 0x14);
    u8* cur = target->m_pData;
    for (u16 i = 0; i < count; ++i)
    {
        s32 elem = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pRestore) + 0x70))(pRestore);
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(cur) + 0x10))(cur, pRestore, elem);
        cur += 0x28;
    }
}

// @decomp va=0x140d0d9b0 symbol=CEventsSaveDataOps_IsEmpty_140D0D9B0 status=cleaned name=CEventsSaveDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEventsSaveDataOps_IsEmpty_140D0D9B0(u8* self, SaveOpTarget* target)
{
    u16 count = *reinterpret_cast<u16*>(target->m_pFieldDesc + 0x14);
    EventSaveData* p = reinterpret_cast<EventSaveData*>(target->m_pData);
    for (s32 i = 0; i < static_cast<s32>(count); ++i, ++p)
    {
        s32 n = 0;
        u8* node = p->m_pFirstNode;
        while (node)
        {
            node = *reinterpret_cast<u8**>(node + 0x48);
            ++n;
        }
        if (n != 0 || p->m_nFlags != 0)
            return false;
    }
    return true;
}
} // namespace AgS2FBatch1

namespace AgS2FBatch3
{

struct NetVarS32_5C7C
{
    s32 val;
    void Set(s32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x1ec;
            (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarBool_4AC
{
    u8 val;
    void Set(u8 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x4ac;
            (*reinterpret_cast<void (**)(u8*, u8*)>(*reinterpret_cast<u8**>(ent) + 0x820))(ent, &val);
            val = v;
        }
    }
};

extern "C"
{
    bool SqGetEntity_1410586E0(void* vm, u8** outEnt);
    void SqRaiseError_141055B50(u8* errCtx, void* vm);
    s32 Stricmp_140466D30(const char* a, const char* b);
    const char* GetKvName_140474AE0(u8* kv, s32 a2, const char* fallback);
}


// @decomp va=0x140e725b0 symbol=Sq_IncPlayerCounter5C7C_140E725B0 status=cleaned name=sub_140e725b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_IncPlayerCounter5C7C_140E725B0(u8* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarS32_5C7C* p = reinterpret_cast<NetVarS32_5C7C*>(ent + 0x5c7c);
    p->Set(p->val + 1);
    u8* vmCtx = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(vmCtx + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(vmCtx + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d1d0c0 symbol=Sq_SetEntityBool4AC_140D1D0C0 status=cleaned name=sub_140d1d0c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_SetEntityBool4AC_140D1D0C0(u8* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    u8* arg = *reinterpret_cast<u8**>(vm + 0x58);
    bool bVal = (*reinterpret_cast<s32*>(arg + 0x18) != 0);
    reinterpret_cast<NetVarBool_4AC*>(ent + 0x4ac)->Set(bVal);
    u8* vmCtx = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(vmCtx + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(vmCtx + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d59270 symbol=KeyValues_FindByName_140D59270 status=cleaned name=sub_140d59270 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* KeyValues_FindByName_140D59270(u8* kv, const char* target)
{
    if (!kv || !target || !target[0])
        return nullptr;
    for (u8* sub = *reinterpret_cast<u8**>(kv + 0x38); sub; sub = *reinterpret_cast<u8**>(sub + 0x30))
    {
        const char* name = GetKvName_140474AE0(sub, 0, "");
        if (name && name[0] && Stricmp_140466D30(name, target) == 0)
            return sub;
    }
    return nullptr;
}
} // namespace AgS2FBatch3

namespace AgS2FBatch4
{

struct MinHeap
{
    u8** items;         // +0x00
    s32 alloc;          // +0x08
    s32 count;          // +0x0c
};

extern "C"
{
    void MinHeapSiftDown_140F4D7C0(MinHeap* heap, s32 idx, u8* item);
}


// @decomp va=0x140ca7510 symbol=MinHeap_PopMin_140CA7510 status=cleaned name=sub_140ca7510 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* MinHeap_PopMin_140CA7510(MinHeap* heap)
{
    u8* top = heap->items[0];
    s32 lastIdx = heap->count - 1;
    heap->count = lastIdx;
    u8* last = heap->items[lastIdx];
    s32 hole = 0;
    for (s32 child = 1; child < heap->count; )
    {
        if (child + 1 < heap->count &&
            *reinterpret_cast<float*>(heap->items[child] + 0x10) > *reinterpret_cast<float*>(heap->items[child + 1] + 0x10))
        {
            ++child;
        }
        heap->items[hole] = heap->items[child];
        hole = child;
        child = child * 2 + 1;
    }
    MinHeapSiftDown_140F4D7C0(heap, hole, last);
    return top;
}
} // namespace AgS2FBatch4

namespace AgS2FBatch6
{

struct SaveBlockEntry40
{
    char name[0x24];        // +0x00
    s32 offset;             // +0x24
};

extern "C"
{
    void LogError_1408DDB70(const char* fmt, ...);
}


// @decomp va=0x140c5bd80 symbol=Graph_RemapVal_140C5BD80 status=cleaned name=Graph subsys=server_and_world
extern "C" DECOMP_NOINLINE float Graph_RemapVal_140C5BD80(float val, float a, float b, float c, float d)
{
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float out = ((val - a) / (b - a)) * (d - c) + c;
    u32 bits;
    memcpy(&bits, &out, sizeof(bits));
    if ((bits & 0x7f800000u) == 0x7f800000u)
    {
        LogError_1408DDB70("Graph result is infinite val = %f  a = %f  b = %f  c = %f  d = %f\n", val, a, b, c, d);
    }
    return out;
}

// @decomp va=0x140c11eb0 symbol=CSaveRestoreBlockSet_RestoreField_140C11EB0 status=cleaned name=CSaveRestoreBlockSet::vfunc_11 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_RestoreField_140C11EB0(u8* self, u8* handler, s32 baseOff, u8* pRestore, u8 flag)
{
    const char* name = (*reinterpret_cast<const char* (**)(u8*)>(*reinterpret_cast<u8**>(handler)))(handler);
    s32 count = *reinterpret_cast<s32*>(self + 0x68);
    for (s32 i = 0; i < count; ++i)
    {
        SaveBlockEntry40* entries = *reinterpret_cast<SaveBlockEntry40**>(self + 0x50);
        if (strcmp(entries[i].name, name) == 0)
        {
            s32 off = entries[i].offset;
            if (off != -1)
            {
                (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(pRestore) + 8))(pRestore, off + baseOff);
                (*reinterpret_cast<void (**)(u8*, u8*, u8)>(*reinterpret_cast<u8**>(handler) + 0x38))(handler, pRestore, flag);
            }
            return;
        }
    }
}
} // namespace AgS2FBatch6

namespace AgS2FSmall1
{
extern "C"
{
    u8 g_VTable_1414F89B0[];
    void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s64 len);
    void UtlStrSet_14047FA30(u8* dst, const char* src, s64 len);
}


// @decomp va=0x140e48860 symbol=CRC32_String_140E48860 status=cleaned name=sub_140e48860 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 CRC32_String_140E48860(const char* str)
{
    u32 crc = 0xffffffffu;
    CRC32_ProcessBuffer_14046DEE0(&crc, str, static_cast<s32>(strlen(str)));
    return ~crc;
}

// @decomp va=0x140c95700 symbol=UtlBufStr_Ctor_140C95700 status=cleaned name=sub_140c95700 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* UtlBufStr_Ctor_140C95700(u8* self, const char* str)
{
    *reinterpret_cast<void**>(self) = g_VTable_1414F89B0;
    u8* buf = self + 8;
    *reinterpret_cast<u64*>(buf) = 0;
    *reinterpret_cast<u64*>(buf + 8) = 0;
    *reinterpret_cast<u64*>(buf + 16) = 0;
    *reinterpret_cast<u64*>(buf + 24) = 0;
    s64 len = str ? static_cast<s64>(strlen(str)) + 1 : 0;
    UtlStrSet_14047FA30(buf, str, len);
    return self;
}
} // namespace AgS2FSmall1

namespace AgS2FSmall2
{
extern "C"
{
    u32 g_nStrTableCount_165C4D1C4;
    const char** g_ppStrTable_165C4D1B8;
}


// @decomp va=0x140c726b0 symbol=StrTable_Find_140C726B0 status=cleaned name=sub_140c726b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 StrTable_Find_140C726B0(const char* name)
{
    u64 n = g_nStrTableCount_165C4D1C4;
    for (u64 i = 0; i < n; ++i)
    {
        const char* cur = g_ppStrTable_165C4D1B8[i];
        if (!cur)
            break;
        if (strcmp(cur, name) == 0)
        {
            if (static_cast<s32>(i) < 0)
                return 0x7fffu;
            return static_cast<u16>(i);
        }
    }
    return 0x7fffu;
}
} // namespace AgS2FSmall2

namespace AgS2FSmall3
{
extern "C"
{
    extern const char* g_PrefNames_14131B670[4];
}


// @decomp va=0x140d74ea0 symbol=CPrefDataOps_Parse_140D74EA0 status=cleaned name=CPrefDataOps::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPrefDataOps_Parse_140D74EA0(u8* self, s32** ppOut, const char* str)
{
    s32* out = *ppOut;
    for (s32 i = 0; i < 4; ++i)
    {
        if (strcmp(str, g_PrefNames_14131B670[i]) == 0)
        {
            *out = i - 1;
            return true;
        }
    }
    return false;
}
} // namespace AgS2FSmall3

namespace AgS2FSmall5
{

struct SqVM
{
    u8 pad00[0x58];
    u8* m_pStackInfo;       // +0x58
    u8* m_pSharedState;     // +0x60
};


struct NetVarS32_5C7C
{
    s32 val;
    void Set(s32 v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x1ec;
            (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

using AgS2FBatch3::SqGetEntity_1410586E0;
using AgS2FBatch3::SqRaiseError_141055B50;


// @decomp va=0x140e72520 symbol=Sq_DecPlayerCounter5C7C_140E72520 status=cleaned name=sub_140e72520 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_DecPlayerCounter5C7C_140E72520(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarS32_5C7C* pCounter = reinterpret_cast<NetVarS32_5C7C*>(ent + 0x5c7c);
    s32 cur = pCounter->val;
    if (cur > 0)
        pCounter->Set(cur - 1);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}

// @decomp va=0x140e745d0 symbol=Sq_SetEntityFlag20_140E745D0 status=cleaned name=sub_140e745d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_SetEntityFlag20_140E745D0(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarU32_234* pFlags = reinterpret_cast<NetVarU32_234*>(ent + 0x234);
    pFlags->Set(pFlags->val | 0x20u);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}

// @decomp va=0x140e74660 symbol=Sq_ClearEntityFlag20_140E74660 status=cleaned name=sub_140e74660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ClearEntityFlag20_140E74660(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarU32_234* pFlags = reinterpret_cast<NetVarU32_234*>(ent + 0x234);
    pFlags->Set(pFlags->val & ~0x20u);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}
} // namespace AgS2FSmall5

namespace AgS2FSmall6
{

struct Variant16
{
    u64 type;               // +0x00
    union
    {
        u64 u64Val;
        struct
        {
            s32 s32Val;
            s32 padVal;
        };
        u64* pRefObj;
    };
};


struct SqVM
{
    u8 pad00[0x58];
    u8* m_pStackInfo;       // +0x58
    u8* m_pSharedState;     // +0x60
    u8 pad68[0x10];
    s32 m_nTop;             // +0x78
    u8 pad7C[0x0C];
    Variant16* m_pStack;    // +0x88
};


struct NetVarF32_5C48
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x1b8;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


struct NetVarF32_5CA0
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


static inline void PushSqInt(SqVM* vm, s32 val)
{
    Variant16 v;
    v.type = 0x5000002ULL;
    v.u64Val = 0;
    v.s32Val = val;
    s32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    Variant16* dst = vm->m_pStack + static_cast<s64>(top);
    if (dst->type & 0x8000000ULL)
    {
        u64* ref = dst->pRefObj;
        *dst = v;
        if (!--(*reinterpret_cast<s32*>(reinterpret_cast<u8*>(ref) + 8)))
            (*reinterpret_cast<void (**)(u64*)>(*ref + 8))(ref);
    }
    else
    {
        *dst = v;
    }
}

using AgS2FBatch3::SqGetEntity_1410586E0;
using AgS2FBatch3::SqRaiseError_141055B50;

static __forceinline s32 SqReturn0(SqVM* vm)
{
    s32 ret = 0;
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) != 0)
    {
        SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
        ret = -1;
    }
    return ret;
}

// @decomp va=0x140e715f0 symbol=Sq_ZeroPlayerFloat5C48_140E715F0 status=cleaned name=sub_140e715f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ZeroPlayerFloat5C48_140E715F0(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    reinterpret_cast<NetVarF32_5C48*>(ent + 0x5c48)->Set(0.0f);
    return SqReturn0(vm);
}

// @decomp va=0x140e7ab90 symbol=Sq_ZeroPlayerFloat5CA0_140E7AB90 status=cleaned name=sub_140e7ab90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ZeroPlayerFloat5CA0_140E7AB90(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    reinterpret_cast<NetVarF32_5CA0*>(ent + 0x5ca0)->Set(0.0f);
    return SqReturn0(vm);
}
} // namespace AgS2FSmall6
} // namespace ag_u6

// --- Merged from sv_world_ops_fpprecise_4.cpp ---
namespace ag_u7 {
// Wave 7 server_and_world (< 400 B) exact matches: entity, world, physics, and save/restore helpers.


extern "C"
{
    __declspec(dllimport) void EnterCriticalSection(void* cs);
    __declspec(dllimport) void LeaveCriticalSection(void* cs);
    __declspec(dllimport) u32 GetCurrentThreadId();
}

namespace AgS2GEntitiesAndWorld
{
struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;          // +0x10
    u8 pad14[0x30];
    float tickInterval;     // +0x44
    u8 pad48[0x30];
    u8* pEdicts;            // +0x78
};

struct CConVar
{
    u8 pad00[0x6c];
    s32 m_nValue;           // +0x6c
};

struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
    u8 pad5a[0x1d6];
    u32 m_fFlags;           // +0x230
    u8 pad234[0xd4];
    u8 m_MoveType;          // +0x308
    u8 pad309[0xaf];
    void* m_pPhysics;       // +0x3b8
    u8 pad3c0[0x1c];
    Vector m_vecAbsVel;     // +0x3dc
    Vector m_vecAngVel;     // +0x3e8
};

struct UtlVecFlush
{
    void** m_pMemory;
    u8 reserved[8];
    s32 m_nAllocationCount;
    s32 m_nGrowSize;
    s32 m_Size;
};

struct VecEntry
{
    void* pData;
    u8 pad08[0x18];
};

struct FlushList
{
    u8 pad00[0x08];
    void* pArg;             // +0x08
    VecEntry* pEntries;     // +0x10
    void* pCtx;             // +0x18
    u8 pad20[0x10];
    s32 nArg1;              // +0x30
    u8 pad34[0x04];
    s32 nCount;             // +0x38
};

struct MD5Ctx
{
    u32 state[4];
    u32 bits[2];
    u8 buf[64];
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pHook_14172C018;
    extern u8 g_FlushCS_165789460;
    extern UtlVecFlush g_FlushVec_165C55750;
    extern CConVar* g_pFastHash_142323FB8;
    extern u8 g_SaveType_141727D90[];
    extern s32 g_InvCount_165C4D1C4;
    extern const char** g_ppInvNames_165C4D1B8;
    extern u8* g_pEngineClient_14D4EC3A0;
    extern u8* g_pEngineServer_14D4EC388;
    extern u8 g_ClientReady_14D4E6F1B;
    extern CConVar* g_pPrecacheWarn_14231B898;
    extern u32 g_ServerThreadId_1641E443C;
    extern float g_flNeverThink_1415BC4B8;
    extern float g_flHalf_1415BB59C;

    float CalcValue_140CA3140(u8* self);
    void SetValue_140CA1B10(u8* self, s32 val);
    void Rebuild_140CA1290(u8* self);
    void FlushPre_140D7A070();
    void HookCall_140F62C00();
    void UpdateAbsVel_140D00F10(CBaseEntity* ent);
    void FlushPre_140D67BC0(FlushList* self);
    void FlushRun_140D675C0(void* ctx, s32 nArg1, void** items, void* pArg, s32 nCount);
    u32 FastHash_14046EA40(u32 v);
    void MD5_Update_14046E940(MD5Ctx* ctx, const void* data, u32 len);
    void MD5_Transform_14046E150(MD5Ctx* ctx, const void* block);
    void Warning_1408DDB70(const char* fmt, ...);
    void RegisterPrecache_140CFD4C0(s32 idx);
    void EmitSound_14103EAB0(void* ent, const char* name);
    void* GetFixup_140DF0110(void* ent);
    void FixupPre_140D655E0(void* fixup);
    void UTIL_Remove_140E37010(void* entPlus40);
    void* SpawnEnt_140CF9780(const char* cls, void* a2, void* a3, void* parent);
    void PostSpawn_140E39180(void* ent);
    s32 FindThinkCtx_140B5CCB0(void* ent, const char* name);
    s32 AllocThinkCtx_140B5CD50(void* ent, const char* name);
    void SetThinkActive_140B5D0B0(void* ent, bool active);
    void TeslaThink_140E337D0();
}

static inline void MarkEdictChanged(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* flags = gpGlobals_14D4EC368->pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(flags + static_cast<s64>(edict) * 2 + 0x40), 0x200);
    }
}

static __forceinline s32 PrecacheModelHelper(const char* model)
{
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x40))(
        g_pEngineServer_14D4EC388, model))
    {
        if (!g_ClientReady_14D4E6F1B && g_pPrecacheWarn_14231B898->m_nValue != 0)
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                model, "PrecacheModel", model);
        if (GetCurrentThreadId() != g_ServerThreadId_1641E443C)
            return -1;
    }
    s32 idx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x38))(
        g_pEngineServer_14D4EC388, model);
    if (idx != -1)
        RegisterPrecache_140CFD4C0(idx);
    return idx;
}

// @decomp va=0x140ca31c0 symbol=LockedObject_EnsureReady_140CA31C0 status=cleaned name=sub_140ca31c0 subsys=server_and_world
// Ensures a thread-safe object's cached value and internal state are initialized under its critical section.
extern "C" DECOMP_NOINLINE void LockedObject_EnsureReady_140CA31C0(u8* self)
{
    EnterCriticalSection(self + 0x538);
    if (!(*reinterpret_cast<const u8*>(self + 0x530) & 1))
    {
        s32 v = static_cast<s32>(CalcValue_140CA3140(self));
        SetValue_140CA1B10(self, v);
    }
    if (!(u8(*reinterpret_cast<u32*>(self + 0x530) >> 1) & 1))
    {
        Rebuild_140CA1290(self);
    }
    LeaveCriticalSection(self + 0x538);
}

// @decomp va=0x140d36d50 symbol=Server_FlushCallbacks_140D36D50 status=cleaned name=sub_140d36d50 subsys=server_and_world
// Runs pre-flush hooks and drains queued deferred server callbacks under the flush critical section.
extern "C" DECOMP_NOINLINE void Server_FlushCallbacks_140D36D50()
{
    FlushPre_140D7A070();
    u8* h = g_pHook_14172C018;
    if (h && *reinterpret_cast<void**>(h) && *reinterpret_cast<void**>(h + 8))
        HookCall_140F62C00();
    EnterCriticalSection(&g_FlushCS_165789460);
    for (s32 i = 0; i < g_FlushVec_165C55750.m_Size; ++i)
    {
        void* obj = g_FlushVec_165C55750.m_pMemory[i];
        (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<void**>(obj)))(obj);
    }
    g_FlushVec_165C55750.m_Size = 0;
    LeaveCriticalSection(&g_FlushCS_165789460);
}

// @decomp va=0x140cfc570 symbol=Entity_GetVelocity_140CFC570 status=cleaned name=shared_vfunc_cfc570 subsys=server_and_world
// Retrieves linear and angular velocity from either the physics object or cached entity velocity fields.
extern "C" DECOMP_NOINLINE void Entity_GetVelocity_140CFC570(CBaseEntity* self, Vector* outVel, Vector* outAngVel)
{
    if (self->m_MoveType == 7 && self->m_pPhysics)
    {
        u8* phys = static_cast<u8*>(self->m_pPhysics);
        (*reinterpret_cast<void (**)(void*, Vector*, Vector*)>(*reinterpret_cast<u8**>(phys) + 0x148))(
            phys, outVel, outAngVel);
        return;
    }
    if (outVel)
    {
        if (u8(self->m_fFlags >> 12) & 1)
            UpdateAbsVel_140D00F10(self);
        outVel->x = self->m_vecAbsVel.x;
        outVel->y = self->m_vecAbsVel.y;
        outVel->z = self->m_vecAbsVel.z;
    }
    if (outAngVel)
    {
        Vector tmp = self->m_vecAngVel;
        outAngVel->x = tmp.z;
        outAngVel->y = tmp.x;
        outAngVel->z = tmp.y;
    }
}

// @decomp va=0x140d67ad0 symbol=FlushList_Execute_140D67AD0 status=cleaned name=sub_140d67ad0 subsys=server_and_world
// Snapshots list entry pointers on the stack, dispatches the flush pass, and writes updated pointers back.
extern "C" DECOMP_NOINLINE void FlushList_Execute_140D67AD0(FlushList* self)
{
    if (self->nArg1 == 0)
        return;
    s64 count = self->nCount;
    void** items = static_cast<void**>(_alloca((count * sizeof(void*) + 0xf) & ~0xf));
    for (s32 i = 0; i != self->nCount; ++i)
        items[i] = self->pEntries[i].pData;
    FlushPre_140D67BC0(self);
    FlushRun_140D675C0(self->pCtx, self->nArg1, items, self->pArg, self->nCount);
    for (s32 i = 0; i != self->nCount; ++i)
        self->pEntries[i].pData = items[i];
}

// @decomp va=0x140c40b30 symbol=MD5_ComputeEntityHash_140C40B30 status=cleaned name=sub_140c40b30 subsys=server_and_world
// Computes a 31-bit entity identifier hash using either the fast hash helper or an inline MD5 digest.
extern "C" DECOMP_NOINLINE void MD5_ComputeEntityHash_140C40B30(u8* self)
{
    u32 hash;
    if (g_pFastHash_142323FB8->m_nValue != 0)
    {
        hash = FastHash_14046EA40(*reinterpret_cast<u32*>(self));
    }
    else
    {
        MD5Ctx ctx;
        ctx.state[0] = 0x67452301;
        ctx.state[1] = 0xefcdab89;
        ctx.state[2] = 0x98badcfe;
        ctx.state[3] = 0x10325476;
        ctx.bits[0] = 0;
        ctx.bits[1] = 0;
        MD5_Update_14046E940(&ctx, self + 0x1c8, 4);
        MD5_Update_14046E940(&ctx, self + 8, 4);
        MD5_Update_14046E940(&ctx, self + 0xc, 0xc);
        MD5_Update_14046E940(&ctx, self + 0x1cc, 4);
        u32 t = (ctx.bits[0] >> 3) & 0x3f;
        u8* p = ctx.buf + t;
        *p++ = 0x80;
        t = 64 - 1 - t;
        if (t < 8)
        {
            memset(p, 0, t);
            MD5_Transform_14046E150(&ctx, ctx.buf);
            memset(ctx.buf, 0, 56);
        }
        else
        {
            memset(p, 0, t - 8);
        }
        *reinterpret_cast<u32*>(ctx.buf + 56) = ctx.bits[0];
        *reinterpret_cast<u32*>(ctx.buf + 60) = ctx.bits[1];
        MD5_Transform_14046E150(&ctx, ctx.buf);
        hash = ctx.state[0];
    }
    *reinterpret_cast<u32*>(self + 0x184) = hash & 0x7fffffffu;
}

// @decomp va=0x140cf9890 symbol=Entity_SaveFields_140CF9890 status=cleaned name=shared_vfunc_cf9890 subsys=server_and_world
// Saves an entity's datamap fields, array entries, and edict state flags into an ISave stream.
extern "C" DECOMP_NOINLINE s32 Entity_SaveFields_140CF9890(u8* self, u8* pSave)
{
    void* desc = (*reinterpret_cast<void* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x28))(self);
    s32 res = (*reinterpret_cast<s32 (**)(u8*, u8*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x20))(pSave, self, desc);
    (*reinterpret_cast<void (**)(u8*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x190))(pSave, self + 0x610);
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x30))(pSave);
    (*reinterpret_cast<void (**)(u8*, void*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x60))(pSave, self + 0x20, 1);
    for (u32 i = 0; i < *reinterpret_cast<u32*>(self + 0x20); ++i)
    {
        u8* elem = *reinterpret_cast<u8**>(self + 0x28) + static_cast<u64>(i) * 16;
        (*reinterpret_cast<void (**)(u8*, void*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x20))(pSave, elem, g_SaveType_141727D90);
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x40))(pSave);
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x30))(pSave);
    u8 hasEdict = (*reinterpret_cast<s16*>(self + 0x58) != -1);
    (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x70))(pSave, &hasEdict, 1);
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u16 val = *reinterpret_cast<u16*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        (*reinterpret_cast<void (**)(u8*, u16*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x50))(pSave, &val, 1);
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x40))(pSave);
    return res;
}

// @decomp va=0x140d8f770 symbol=CModInventoryDataOps_Restore_140D8F770 status=cleaned name=CModInventoryDataOps::vfunc_1 subsys=server_and_world
// Restores 32 serialized inventory mod slots by resolving item and attachment names against engine tables.
extern "C" DECOMP_NOINLINE void CModInventoryDataOps_Restore_140D8F770(void* self, u8** pOut, u8* pRestore)
{
    u8* dst = *pOut;
    for (s32 slot = 0; slot < 32; ++slot, dst += 4)
    {
        s32 v = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pRestore) + 0x70))(pRestore);
        dst[3] = static_cast<u8>(v);
        dst[2] = 0xff;
        *reinterpret_cast<u16*>(dst) = 0x7fff;
        if (v <= 0)
            continue;
        char name[0x50];
        (*reinterpret_cast<void (**)(u8*, char*, s32, s32)>(*reinterpret_cast<u8**>(pRestore) + 0xa0))(pRestore, name, 0x50, 0);
        s32 found = -1;
        u64 invCount = static_cast<u32>(g_InvCount_165C4D1C4);
        for (u64 i = 0; i < invCount; ++i)
        {
            const char* cand = g_ppInvNames_165C4D1B8[i];
            if (!cand)
                break;
            if (strcmp(cand, name) == 0)
            {
                found = static_cast<s32>(i);
                break;
            }
        }
        if (found < 0 || static_cast<u16>(found) == 0x7fff)
        {
            dst[3] = 0;
            continue;
        }
        *reinterpret_cast<u16*>(dst) = static_cast<u16>(found);
        (*reinterpret_cast<void (**)(u8*, char*, s32, s32)>(*reinterpret_cast<u8**>(pRestore) + 0xa0))(pRestore, name, 0x50, 0);
        if (name[0])
        {
            u32 idx = (*reinterpret_cast<u32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineClient_14D4EC3A0) + 0x48))(
                g_pEngineClient_14D4EC3A0, name);
            if (idx == 0xffff)
                dst[3] = 0;
            else
                dst[2] = static_cast<u8>(idx);
        }
    }
}

// @decomp va=0x140deb2f0 symbol=CPointSpotlight_Precache_140DEB2F0 status=cleaned name=CPointSpotlight::vfunc_24 subsys=server_and_world
// Precaches the glow and beam materials used by point_spotlight entities.
extern "C" DECOMP_NOINLINE void CPointSpotlight_Precache_140DEB2F0(u8* self)
{
    s32 idx = PrecacheModelHelper("sprites/light_glow03.vmt");
    const char* beam = "engine/point_spotlight_beam.vmt";
    u8* eng = g_pEngineServer_14D4EC388;
    *reinterpret_cast<s32*>(self + 0xb38) = idx;
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(eng) + 0x40))(eng, beam))
    {
        if (!g_ClientReady_14D4E6F1B && g_pPrecacheWarn_14231B898->m_nValue != 0)
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                beam, "PrecacheModel", beam);
        if (GetCurrentThreadId() != g_ServerThreadId_1641E443C)
            return;
    }
    s32 bidx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x38))(
        g_pEngineServer_14D4EC388, beam);
    if (bidx != -1)
        RegisterPrecache_140CFD4C0(bidx);
}

// @decomp va=0x140df0280 symbol=Sawblade_Stick_140DF0280 status=cleaned name=sub_140df0280 subsys=server_and_world
// Sticks a physics sawblade prop into the struck surface and attaches a motion fixup helper entity.
extern "C" DECOMP_NOINLINE void Sawblade_Stick_140DF0280(u8* self, void* a2, void* a3, void* a4)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0x30))(phys))
        return;
    EmitSound_14103EAB0(self, "Metal.SawbladeStick");
    (*reinterpret_cast<void (**)(u8*, void*, void*, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(self) + 0x438))(
        self, a2, nullptr, 0, true, true, false, true);
    u8* fixup = static_cast<u8*>(GetFixup_140DF0110(self));
    if (fixup)
    {
        FixupPre_140D655E0(fixup);
        UTIL_Remove_140E37010(fixup + 0x40);
    }
    u8* spawned = static_cast<u8*>(SpawnEnt_140CF9780("point_enable_motion_fixup", a3, a4, self));
    PostSpawn_140E39180(spawned);
    if (spawned)
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(spawned) + 0xf8))(spawned, self, -1);
    u8* phys2 = *reinterpret_cast<u8**>(self + 0x3b8);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(phys2) + 0x60))(phys2, 0);
    u32 bits = *reinterpret_cast<u32*>(self + 0x5b4);
    u32 nextBits = bits | 0x40;
    if (bits != nextBits)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<u32*>(self + 0x5b4) = nextBits;
    }
    if (*reinterpret_cast<s32*>(self + 0x3a4) != 1)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<s32*>(self + 0x3a4) = 1;
    }
}

// @decomp va=0x140e336b0 symbol=TeslaTrap_SetThinkTime_140E336B0 status=cleaned name=sub_140e336b0 subsys=server_and_world
// Updates the tesla trap think interval and reschedules its named think context.
extern "C" DECOMP_NOINLINE void TeslaTrap_SetThinkTime_140E336B0(u8* self, float time)
{
    if (*reinterpret_cast<float*>(self + 0xd40) != time)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<float*>(self + 0xd40) = time;
    }
    if (self[0xd3c])
    {
        MarkEdictChanged(self);
        self[0xd3c] = 0;
    }
    float t = *reinterpret_cast<float*>(self + 0xd40);
    s32 idx = FindThinkCtx_140B5CCB0(self, "tesla_trap_think_context");
    if (idx == -1)
        idx = AllocThinkCtx_140B5CD50(self, "tesla_trap_think_context");
    u8* base = *reinterpret_cast<u8**>(self + 0x98);
    s64 off = static_cast<s64>(idx) << 5;
    *reinterpret_cast<void (**)(void)>(base + off) = TeslaThink_140E337D0;
    if (t != 0.0f)
    {
        s32 tick;
        if (t == g_flNeverThink_1415BC4B8)
            tick = -1;
        else
            tick = static_cast<s32>(t / gpGlobals_14D4EC368->tickInterval + g_flHalf_1415BB59C);
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x98) + off + 0x18) = tick;
        SetThinkActive_140B5D0B0(self, tick != -1);
    }
}

} // namespace AgS2GEntitiesAndWorld
} // namespace ag_u7

// --- Merged from sv_world_ops_fpprecise_5.cpp ---
namespace ag_u8 {
// Wave 8 server_and_world (< 400 B) exact matches: entity state, precache dispatch,
// script mover train node validation, and helicopter think loop.


namespace AgS2HEntitiesAndWorld
{
struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;          // +0x10
};

struct CBaseEntity
{
    void** vftable;
    u8 pad08[0x228];
    u32 m_fFlags;           // +0x230
    u32 m_nEFlags;          // +0x234
    u8 pad238[0xd8];
    u32 m_hParent;          // +0x310
};

struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pPlayerTable_165E4B850;
    extern u8* g_pStringTable_14D4EC4B8;
    extern u8* g_pPrecacheSys_14D4EC378;
    extern u8* g_pResourceSys_14D40B2F8;
    extern u8 g_DebugFlags_14D4ECF2C;
    extern Vector g_vecZero_167215060;
    extern Vector g_angZero_167215070;

    void Warning_1408DDB70(const char* fmt, ...);
    void ScriptMover_MoveToTrainNodeImpl_140C24510(void* self, void* node, float dist, float speed, float unused, float accel);

    void PrecacheModel_140D5AB80(const char* name);
    s32 PrecacheParticle_140CFDCC0(const char* name);
    s32 FindPrecacheSlot_140D5ABB0(const char* name);
    void PrecacheDecal_140E39050(const char* name);

    void SetAbsVel_140D01D90(CBaseEntity* ent, const Vector* vel);
    void SetAngVel_140D026B0(CBaseEntity* ent, const Vector* angVel);
    void SetNextThink_140B5CEC0(CBaseEntity* ent, float t, const char* ctx);
    void HeliAnim_140B44880(CBaseEntity* self, float flVal, bool flag);
    s32 HeliCheckTarget_140CDB7F0(CBaseEntity* self, CBaseEntity* target);
    void HeliSetEnemy_140EA3E40(CBaseEntity* self, CBaseEntity* enemy, bool flag);
}

static inline CBaseEntity* ResolveEHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
    if (info->m_SerialNumber != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140c0c3d0 symbol=CPrecacheHandler_Precache_140C0C3D0 status=cleaned name=CPrecacheHandler::vfunc_0 subsys=server_and_world
// Dispatches resource precaching by type and optionally writes the resolved table handle.
extern "C" DECOMP_NOINLINE void CPrecacheHandler_Precache_140C0C3D0(
    void* self, s32 type, const char* name, bool bPrecache, s64* outHandle)
{
    if (outHandle)
        *outHandle = 0;
    if (!bPrecache)
        return;
    switch (type)
    {
    case 0:
        PrecacheModel_140D5AB80(name);
        if (outHandle)
        {
            s32 idx = 0;
            if (name)
            {
                s32 r = (*reinterpret_cast<s32 (**)(u8*, const char*)>(
                    *reinterpret_cast<u8**>(g_pStringTable_14D4EC4B8) + 0x48))(
                    g_pStringTable_14D4EC4B8, name);
                if (r != 0xffff)
                    idx = r;
            }
            *outHandle = idx;
        }
        break;
    case 4:
        if (outHandle)
            *outHandle = 0;
        break;
    case 1:
    {
        s32 r = PrecacheParticle_140CFDCC0(name);
        if (outHandle)
            *outHandle = r;
        break;
    }
    case 2:
        (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, s64)>(
            *reinterpret_cast<u8**>(g_pPrecacheSys_14D4EC378) + 0x40))(
            g_pPrecacheSys_14D4EC378, true, name, -1, 0);
        if (outHandle)
            *outHandle = FindPrecacheSlot_140D5ABB0(name);
        break;
    case 3:
        PrecacheDecal_140E39050(name);
        break;
    case 5:
        (*reinterpret_cast<void (**)(u8*, void*, s32, const char*)>(
            *reinterpret_cast<u8**>(g_pResourceSys_14D40B2F8) + 0x40))(
            g_pResourceSys_14D40B2F8, self, 3, name);
        break;
    default:
        break;
    }
}

// @decomp va=0x140c24190 symbol=ScriptMover_MoveToTrainNode_140C24190 status=cleaned name=sub_140c24190 subsys=server_and_world
// Validates parenting, mover mode, train node entity, distance, and acceleration before starting train-node travel.
extern "C" DECOMP_NOINLINE void ScriptMover_MoveToTrainNode_140C24190(
    u8* self, CBaseEntity* nodeEnt, float initDist, float speed, float unused, float accel)
{
    if (ResolveEHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        Warning_1408DDB70("Moving to a train node while parented is not supported\n");
        return;
    }
    if (self[0x15cc])
    {
        Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
        return;
    }
    if (!nodeEnt)
    {
        Warning_1408DDB70("No train node entity given.\n");
        return;
    }
    void* node = (*reinterpret_cast<void* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(nodeEnt->vftable) + 0x270))(nodeEnt);
    if (!node)
    {
        Warning_1408DDB70("Given entity is not a script_mover_train_node entity.\n");
        return;
    }
    if (initDist < 0.0f)
    {
        Warning_1408DDB70("Initial distance (%f) must be greater than or equal to zero.\n", static_cast<double>(initDist));
        return;
    }
    if (accel < 0.0f)
    {
        Warning_1408DDB70("Acceleration (%f) must be greater than or equal to zero.\n", static_cast<double>(accel));
        return;
    }
    ScriptMover_MoveToTrainNodeImpl_140C24510(self, node, initDist, speed, unused, accel);
}

// @decomp va=0x140c44f20 symbol=Entity_CanUseState_140C44F20 status=cleaned name=sub_140c44f20 subsys=server_and_world
// Returns true if the entity passes the primary virtual check or its NPC state permits the action.
extern "C" DECOMP_NOINLINE bool Entity_CanUseState_140C44F20(u8* self)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x300))(self))
        return true;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x230))(self))
        return false;
    s64 idx = *reinterpret_cast<s32*>(self + 0x5b40);
    s32 state = *reinterpret_cast<s32*>(g_pPlayerTable_165E4B850 + idx * 0x1e10 + 0x10e0);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x140d2d350 symbol=CBaseHelicopter_Think_140D2D350 status=cleaned name=CBaseHelicopter::vfunc_488 subsys=server_and_world
// Main helicopter simulation think: updates animations, handles freeze debug mode, validates enemy, and steps AI.
extern "C" DECOMP_NOINLINE void CBaseHelicopter_Think_140D2D350(CBaseEntity* self)
{
    u8* raw = reinterpret_cast<u8*>(self);
    CGlobalVars* g = gpGlobals_14D4EC368;
    *reinterpret_cast<u32*>(raw + 0x5a34) |= 2;
    SetNextThink_140B5CEC0(self, g->curtime + 0.1f, nullptr);
    u32* f2 = reinterpret_cast<u32*>(raw + 0x5a38);
    *f2 &= ~4u;
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x8a8))(self);
    (*reinterpret_cast<void (**)(CBaseEntity*, CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x8f8))(self, self);
    if (raw[0xdc0])
        HeliAnim_140B44880(self, *reinterpret_cast<float*>(raw + 0xfe4), true);
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xc58))(self);
    if (self->m_fFlags & 1)
        return;
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf68))(self);
    if (g_DebugFlags_14D4ECF2C & 1)
    {
        SetAbsVel_140D01D90(self, &g_vecZero_167215060);
        SetAngVel_140D026B0(self, &g_angZero_167215070);
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + 0.1f, nullptr);
        return;
    }
    if (*reinterpret_cast<s32*>(raw + 0x5a6c) != 6)
        (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf70))(self);
    CBaseEntity* enemy = (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self);
    if (enemy)
    {
        CBaseEntity* e2 = (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self);
        if (reinterpret_cast<u8*>(e2)[0x499] ||
            ((*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self)->m_nEFlags & 0x8000) ||
            HeliCheckTarget_140CDB7F0(self, (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self)) == 3)
        {
            HeliSetEnemy_140EA3E40(self, nullptr, true);
        }
    }
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf28))(self);
}

} // namespace AgS2HEntitiesAndWorld
} // namespace ag_u8

// --- Merged from sv_world_ops_fpprecise_6.cpp ---
namespace ag_u9 {
// Server game event dispatch, entity iteration, and temporary flag notification helpers.


namespace AgW2BWorldEntities
{
struct CBaseEntity
{
    u8 pad00[0x230];
    u8 m_nFlags230;             // +0x230
    u8 pad231[0x268];
    u8 m_bFlag499;              // +0x499
};

struct GameEvent
{
    u8 pad00[0x03];
    u8 m_lo;                    // +0x03
    u8 pad04[0x26];
    u16 m_hi;                   // +0x2a
};

struct CleanupVec
{
    CBaseEntity** m_pMemory;    // +0x00
    u8 pad08[0x10];
    s32 m_Size;                 // +0x18
};

struct TempFlagEnt
{
    void** vftable;             // +0x00
    u8 pad08[0xcef];
    u8 m_bFlag;                 // +0xcf7
};

extern "C"
{
    extern void* g_pEventMgr_141F105C0;
    extern CleanupVec g_CleanupVec_1657894A8;

    s32 StrCmp_140466D30(const char* a, const char* b);
    void* GetAwardTarget_140475760(GameEvent* ev);
    void OnPlayerAward_140E39880(void* target, s32 flag);
    void BuildTempData_140C37840(void* buf);
}

typedef const char* (*FnGetEventName)(void*, u32);
typedef bool (*FnVisitEnt)(void*, CBaseEntity*);
typedef void (*FnVoidPtrPtr)(void*, void*, void*);

// @decomp va=0x140d5fa00 size=88 symbol=CServerGameClients_vfunc_10_140D5FA00 status=cleaned name=CServerGameClients::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_vfunc_10_140D5FA00(void* self, void* unused, GameEvent* ev)
{
    if (!ev)
        return;
    u32 id = (static_cast<u32>(ev->m_hi) << 8) | ev->m_lo;
    const char* name = reinterpret_cast<FnGetEventName>(
        (*reinterpret_cast<void***>(&g_pEventMgr_141F105C0))[0x20 / 8])(&g_pEventMgr_141F105C0, id);
    if (StrCmp_140466D30(name, "OnPlayerAward") == 0)
        OnPlayerAward_140E39880(GetAwardTarget_140475760(ev), 0);
}

// @decomp va=0x140c42cd0 size=113 symbol=ForEachActiveEnt_140C42CD0 status=cleaned name=sub_140c42cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForEachActiveEnt_140C42CD0(void** visitor)
{
    s32 count = g_CleanupVec_1657894A8.m_Size;
    CBaseEntity** mem = (count > 0) ? g_CleanupVec_1657894A8.m_pMemory : nullptr;
    for (s32 i = 0; i < count; ++i)
    {
        CBaseEntity* ent = mem[i];
        if ((ent->m_nFlags230 & 1) == 0 && !ent->m_bFlag499)
        {
            if (!reinterpret_cast<FnVisitEnt>(reinterpret_cast<void***>(visitor)[0][0])(visitor, ent))
                break;
            count = g_CleanupVec_1657894A8.m_Size;
        }
    }
}

// @decomp va=0x140cc5810 size=126 symbol=NotifyWithTempFlag_140CC5810 status=cleaned name=sub_140cc5810 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyWithTempFlag_140CC5810(TempFlagEnt* self, void* arg2, bool invert)
{
    u8 buf[0x80];
    BuildTempData_140C37840(buf);
    u8 oldFlag = self->m_bFlag;
    self->m_bFlag = oldFlag ? (!invert ? 1 : 0) : 0;
    reinterpret_cast<FnVoidPtrPtr>(self->vftable[0x8e0 / 8])(self, buf, arg2);
    self->m_bFlag = oldFlag;
}

} // namespace AgW2BWorldEntities
} // namespace ag_u9

// --- Merged from sv_world_ops_fpprecise_7.cpp ---
namespace ag_u10 {
// Server trace filters, toggleable entity state, and edict-notified short setters.


namespace AgW2BWorldFilters
{
struct CBaseEntity
{
    void** vftable;             // +0x00
};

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

struct ToggleEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x3b0];
    CBaseEntity* m_pSub;        // +0x3b8
    u8 pad3c0[0x750];
    u8 m_bOn;                   // +0xb10
};

struct ShortNetEnt
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0xad6];
    u16 m_nVal;                 // +0xb30
};

struct TraceFilterUse
{
    void** vftable;             // +0x00
    u8 pad08[0x08];
    void* m_p10;                // +0x10
    void* m_p18;                // +0x18
    u32 m_n20;                  // +0x20
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;

    u16 ConvShortA_14046CD60(u64 val);
    u16 ConvShortB_14046CD70(u64 val);
    bool TraceFilterUseCheck_140C412D0(CBaseEntity* ent, void* p10, void* p18, u32 mask, u32 n20);
}

static __forceinline void MarkEdictOr(s16 idx, s16 bit)
{
    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals_14D4EC368->m_pEdicts->m_flags[idx]), bit);
}

typedef bool (*FnBool)(void*);
typedef void (*FnVoid)(void*);
typedef void (*FnVoidPtr)(void*, void*);
typedef void (*FnVoidInt)(void*, s32);

// @decomp va=0x140d41810 size=62 symbol=CTraceFilterPlayersNPCs_vfunc_1_140D41810 status=cleaned name=CTraceFilterPlayersNPCs::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterPlayersNPCs_vfunc_1_140D41810(void* self, CBaseEntity* ent)
{
    return ent && (reinterpret_cast<FnBool>(ent->vftable[0x2e8 / 8])(ent) || reinterpret_cast<FnBool>(ent->vftable[0x230 / 8])(ent));
}

// @decomp va=0x140e315e0 size=93 symbol=ToggleOrEnableEnt_140E315E0 status=cleaned name=sub_140e315e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleOrEnableEnt_140E315E0(ToggleEnt* self)
{
    if (self->m_bOn != 0)
    {
        reinterpret_cast<FnVoid>(self->vftable[0x898 / 8])(self);
        return;
    }
    u8* pOn = &self->m_bOn;
    reinterpret_cast<FnVoidPtr>(self->vftable[0x8a0 / 8])(self, pOn);
    *pOn = 1;
    if (self->m_pSub)
        reinterpret_cast<FnVoidInt>(self->m_pSub->vftable[0x48 / 8])(self->m_pSub, 0);
}

// @decomp va=0x140ccb6d0 size=95 symbol=SetConvertedShort_140CCB6D0 status=cleaned name=sub_140ccb6d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetConvertedShort_140CCB6D0(ShortNetEnt* self, u64 val)
{
    u16 (*fn)(u64) = ((val & 3u) != 0) ? ConvShortB_14046CD70 : ConvShortA_14046CD60;
    u16 converted = fn(val);
    if (self->m_nVal != converted)
    {
        if (self->m_nEdict != -1)
            MarkEdictOr(self->m_nEdict, 0x200);
        self->m_nVal = converted;
    }
}

// @decomp va=0x140c41390 size=105 symbol=CTraceFilterUse_vfunc_1_140C41390 status=cleaned name=CTraceFilterUse::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterUse_vfunc_1_140C41390(TraceFilterUse* self, CBaseEntity* ent, u32 mask)
{
    if (!ent || reinterpret_cast<FnBool>(ent->vftable[0x370 / 8])(ent))
        return false;
    return TraceFilterUseCheck_140C412D0(ent, self->m_p10, self->m_p18, mask, self->m_n20);
}

} // namespace AgW2BWorldFilters
} // namespace ag_u10

// --- Merged from sv_world_ops_fpprecise_8.cpp ---
namespace ag_u11 {
// Server world entity, edict, filter, save-ops, ring buffer, and chain navigation helpers.


namespace AgW2BWorldHelpers
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CBaseEntity;

struct EdictTable
{
    u8 pad00[0x3c040];
    void* m_ents[1];        // +0x3c040
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    EdictTable* m_pEdicts;  // +0x78
};

struct DropshipEnt
{
    u8 pad00[0x6a80];
    u32 m_nState;           // +0x6a80
};

struct TraceFilterList
{
    u8 pad00[0x10];
    void** m_pItems;        // +0x10
    u8 pad18[0x10];
    s32 m_nCount;           // +0x28
};

struct VariantEntry
{
    u8 pad00[0x14];
    s32 m_nVal;             // +0x14
};
static_assert(sizeof(VariantEntry) == 0x18, "VariantEntry stride");

struct VariantDesc
{
    u8 pad00[0x14];
    u16 m_nCount;           // +0x14
};

struct VariantSaveInfo
{
    VariantEntry* m_pData;  // +0x00
    u64 m_pad08;            // +0x08
    VariantDesc* m_pDesc;   // +0x10
};

struct RingBuf
{
    u8 pad00[0xc8];
    s32 m_entries[32];      // +0xc8
    s64 m_head;             // +0x148
};

struct RefList
{
    u8 pad00[0x1068];
    s32 m_nCount;           // +0x1068
    u32 pad106c;
    void** m_pItems;        // +0x1070
};

struct SavedItem
{
    CBaseEntity* m_pEnt;    // +0x00
    Vector m_pos;           // +0x08
    u8 pad14[0x19c];
};
static_assert(sizeof(SavedItem) == 0x1b0, "SavedItem stride");

struct CleanupObj
{
    u8 pad00[0x5970];
    s32 m_nVal;             // +0x5970
};

struct CleanupVec
{
    CleanupObj** m_pMemory; // +0x00
    u8 pad08[0x10];
    s32 m_Size;             // +0x18
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct SavedPosEnt
{
    u8 pad00[0x6650];
    Vector m_pos;           // +0x6650
    u8 pad665c[0x0c];
    u32 m_hEnt;             // +0x6668
    u8 pad666c[0x3f];
    u8 m_bPending;          // +0x66ab
};

struct ChainNode
{
    u8 pad00[0x5b4];
    u32 m_flags;            // +0x5b4
    u8 pad5b8[0x558];
    ChainNode* m_pPrev;     // +0xb10
    ChainNode* m_pNext;     // +0xb18
    ChainNode* m_pSpecial;  // +0xb20
};

struct ChainHolder
{
    u8 pad00[0x66d0];
    u8 m_bReverse;          // +0x66d0
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern u8 g_bSkipRing_14D4EBF1A;
    extern RingBuf g_Ring_1427BCB20;
    extern u8 g_DefaultRef_1427C0300[];
    extern SavedItem* g_pSavedItems_1423CADE8;
    extern s32 g_nSavedCount_1423CAE00;
    extern CleanupVec g_CleanupVec_1657894A8;
    extern CEntInfo48 g_EntList_14241F1A8[];

    void DropshipAction_140D2E0F0(DropshipEnt* self);
    void SetAbsOrigin_140D01340(CBaseEntity* self, const Vector* pos);
    void ClearItem_14045BF20(s32 val, s32 a2, s64 a3);
    Vector* GetEntVec_140B38600(CBaseEntity* ent);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140d70250 symbol=CNPC_Dropship_vfunc_492_140D70250 status=cleaned name=CNPC_Dropship::vfunc_492 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Dropship_vfunc_492_140D70250(DropshipEnt* self)
{
    u32 s = self->m_nState;
    if (s == 0 || s == 1 || s == 2 || s == 6 || s == 7 || s == 9 || s == 10)
        DropshipAction_140D2E0F0(self);
}

// @decomp va=0x140d5ae10 symbol=CServerGameEnts_vfunc_6_140D5AE10 status=cleaned name=CServerGameEnts::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameEnts_vfunc_6_140D5AE10(void* self, s16 edictIdx)
{
    return (edictIdx == -1) ? nullptr : gpGlobals_14D4EC368->m_pEdicts->m_ents[edictIdx];
}

// @decomp va=0x140d7f170 symbol=CTraceFilterAgainstEntityList_vfunc_1_140D7F170 status=cleaned name=CTraceFilterAgainstEntityList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterAgainstEntityList_vfunc_1_140D7F170(TraceFilterList* self, void* ent)
{
    for (s32 i = self->m_nCount - 1; i >= 0; --i)
    {
        if (self->m_pItems[i] == ent)
            return true;
    }
    return false;
}

// @decomp va=0x140d0fd20 symbol=CVariantSaveDataOps_vfunc_2_140D0FD20 status=cleaned name=CVariantSaveDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CVariantSaveDataOps_vfunc_2_140D0FD20(void* self, const VariantSaveInfo* info)
{
    VariantEntry* data = info->m_pData;
    s32 count = info->m_pDesc->m_nCount;
    s32 i = 0;
    while (i < count)
    {
        if (data->m_nVal != 0)
            return false;
        ++i;
        ++data;
    }
    return true;
}

// @decomp va=0x140d58ea0 symbol=CServerGameDLL_vfunc_53_140D58EA0 status=cleaned name=CServerGameDLL::vfunc_53 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_vfunc_53_140D58EA0(void* self, s32 val)
{
    if (g_bSkipRing_14D4EBF1A)
        return;
    s32 prev = (static_cast<s32>(g_Ring_1427BCB20.m_head) - 1) & 31;
    if (g_Ring_1427BCB20.m_entries[prev] != val)
    {
        g_Ring_1427BCB20.m_entries[g_Ring_1427BCB20.m_head & 31] = val;
        ++(*reinterpret_cast<s32*>(&g_Ring_1427BCB20.m_head));
    }
}

// @decomp va=0x140c965f0 symbol=RefListGetOrDefault_140C965F0 status=cleaned name=sub_140c965f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* RefListGetOrDefault_140C965F0(RefList* self, s32 idx, bool fallback)
{
    if (idx >= 0 && idx < self->m_nCount)
        return self->m_pItems[idx];
    if (fallback)
    {
        if (self->m_nCount == 0)
            return g_DefaultRef_1427C0300;
        return self->m_pItems[0];
    }
    return nullptr;
}

// @decomp va=0x140d7f100 symbol=RestoreSavedOrigins_140D7F100 status=cleaned name=sub_140d7f100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreSavedOrigins_140D7F100()
{
    for (s32 i = g_nSavedCount_1423CAE00 - 1; i >= 0; --i)
    {
        SetAbsOrigin_140D01340(g_pSavedItems_1423CADE8[i].m_pEnt, &g_pSavedItems_1423CADE8[i].m_pos);
    }
}

static __forceinline ChainNode* CheckChainNode(ChainNode* node)
{
    if (!node)
        return nullptr;
    return (node->m_flags & 1) ? nullptr : node;
}

// @decomp va=0x140cadcc0 symbol=StepChainA_140CADCC0 status=cleaned name=sub_140cadcc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE ChainNode* StepChainA_140CADCC0(ChainHolder* self, ChainNode* node)
{
    if (!node || (node->m_flags & 1))
        return nullptr;
    ChainNode* next;
    if (self->m_bReverse)
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8000) ? node->m_pSpecial : node->m_pPrev;
    else
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8004) ? node->m_pSpecial : node->m_pNext;
    return CheckChainNode(next);
}

// @decomp va=0x140cadd40 symbol=StepChainB_140CADD40 status=cleaned name=sub_140cadd40 subsys=server_and_world
extern "C" DECOMP_NOINLINE ChainNode* StepChainB_140CADD40(ChainHolder* self, ChainNode* node)
{
    if (!node || (node->m_flags & 1))
        return nullptr;
    ChainNode* next;
    if (self->m_bReverse)
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8004) ? node->m_pSpecial : node->m_pNext;
    else
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8000) ? node->m_pSpecial : node->m_pPrev;
    return CheckChainNode(next);
}

// @decomp va=0x140cb22a0 symbol=ClearAllCleanupObjs_140CB22A0 status=cleaned name=sub_140cb22a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearAllCleanupObjs_140CB22A0()
{
    s32 count = g_CleanupVec_1657894A8.m_Size;
    CleanupObj** mem = (count > 0) ? g_CleanupVec_1657894A8.m_pMemory : nullptr;
    for (s32 i = 0; i < count; ++i)
    {
        CleanupObj* obj = mem[i];
        if (obj->m_nVal != 0)
        {
            ClearItem_14045BF20(obj->m_nVal, 0, -1);
            mem[i]->m_nVal = 0;
        }
    }
}

// @decomp va=0x140cb0510 symbol=UpdatePendingSavedPos_140CB0510 status=cleaned name=sub_140cb0510 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePendingSavedPos_140CB0510(SavedPosEnt* self)
{
    bool pending = self->m_bPending != 0;
    self->m_bPending = 0;
    if (!pending)
        return;
    u32 h = self->m_hEnt;
    if (ResolveHandle(h))
    {
        Vector* v = GetEntVec_140B38600(ResolveHandle(h));
        self->m_pos.x = v->x;
        self->m_pos.y = v->y;
        self->m_pos.z = v->z;
    }
}

} // namespace AgW2BWorldHelpers
} // namespace ag_u11

// --- Merged from sv_world_ops_fpprecise_9.cpp ---
namespace ag_u12 {
// Miscellaneous server_and_world exact helpers.


namespace AgW2BWorldMisc
{
struct CBaseEntity
{
    void** vftable;             // +0x00
    u32 m_hEnt;                 // +0x08
    u8 pad0c[0x304];
    u32 m_hParent310;           // +0x310
    u8 pad314[0xf70];
    u32 m_hTarget1284;          // +0x1284
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity;     // +0x00
    s32 m_SerialNumber;         // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarDesc32
{
    u8 pad00[0x0c];
    s32 m_nType;                // +0x0c
    s32 m_nIndex;               // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarDesc32) == 0x20, "NetVarDesc32 stride");

struct LinkNode24
{
    u64 m_data;                 // +0x00
    s64 m_prev;                 // +0x08
    s64 m_next;                 // +0x10
};
static_assert(sizeof(LinkNode24) == 0x18, "LinkNode24 stride");

struct LinkListMgr
{
    LinkNode24* m_pMemory;      // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_pad10;                // +0x10
    s64 m_nHead;                // +0x18
    s64 m_nTail;                // +0x20
    s64 m_pad28;                // +0x28
    s64 m_nCount;               // +0x30
    s64 m_pad38;                // +0x38
    s64 m_nHighWater;           // +0x40
};

struct LimitHolder
{
    u8 pad00[0x6c];
    s32 m_nLimit;               // +0x6c
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];
    extern NetVarDesc32 g_NetVars_169509820[];
    extern LinkListMgr g_LinkMgr_1423A2A50;
    extern s64 g_nCursor_14238DD88;
    extern LimitHolder* g_pLimit_1423A1208;

    void Warning_1408DDB70(const char* fmt, ...);
    void BuildTempData_140C37840(void* buf);
    void FireTarget_140DF2DB0(CBaseEntity* self, CBaseEntity* target, void* data);
    s32 LinkStep_140D088A0(u64 obj);
    void PlayFirstAndThirdImpl_140DDB960(CBaseEntity* ent, const char* fpAnim, const char* tpAnim);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

typedef bool (*FnBool)(void*);
typedef void (*FnVoidIntPtr)(void*, s32, void*);

// @decomp va=0x140c19690 size=97 symbol=SetNetVarEntity_140C19690 status=cleaned name=sub_140c19690 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SetNetVarEntity_140C19690(CBaseEntity* self, const char* name, s32 idx, CBaseEntity* val)
{
    if (g_NetVars_169509820[idx].m_nType != 7)
    {
        Warning_1408DDB70("Network var \"%s\" is not an entity", name);
        return false;
    }
    u32 h = val ? val->m_hEnt : 0xffffffffu;
    reinterpret_cast<FnVoidIntPtr>(self->vftable[0x910 / 8])(self, g_NetVars_169509820[idx].m_nIndex, &h);
    return true;
}

// @decomp va=0x140df2c90 size=111 symbol=FireWithSelfHandle_140DF2C90 status=cleaned name=sub_140df2c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireWithSelfHandle_140DF2C90(CBaseEntity* self)
{
    u8 buf[0x80];
    BuildTempData_140C37840(buf);
    *reinterpret_cast<u32*>(buf + 0x2c) = self ? self->m_hEnt : 0xffffffffu;
    FireTarget_140DF2DB0(self, ResolveHandle(self->m_hTarget1284), buf);
}

// @decomp va=0x140d29920 size=144 symbol=UnlinkNode_140D29920 status=cleaned name=sub_140d29920 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkNode_140D29920(void* unused, s64 idx)
{
    if (static_cast<u64>(idx) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) || idx > g_LinkMgr_1423A2A50.m_nHighWater)
        return;
    if (g_LinkMgr_1423A2A50.m_pMemory[idx].m_prev != idx)
    {
        LinkNode24* node = &g_LinkMgr_1423A2A50.m_pMemory[idx];
        if (node->m_prev != -1)
            g_LinkMgr_1423A2A50.m_pMemory[node->m_prev].m_next = node->m_next;
        else
            g_LinkMgr_1423A2A50.m_nHead = node->m_next;
        if (node->m_next != -1)
            g_LinkMgr_1423A2A50.m_pMemory[node->m_next].m_prev = node->m_prev;
        else
            g_LinkMgr_1423A2A50.m_nTail = node->m_prev;
        node->m_next = idx;
        node->m_prev = idx;
        --g_LinkMgr_1423A2A50.m_nCount;
    }
}

// @decomp va=0x140d08e80 size=211 symbol=LinkListSweep_140D08E80 status=cleaned name=sub_140d08e80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkListSweep_140D08E80()
{
    s64 start = g_nCursor_14238DD88;
    if (static_cast<u64>(start) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) ||
        start > g_LinkMgr_1423A2A50.m_nHighWater ||
        (g_LinkMgr_1423A2A50.m_pMemory[start].m_prev == start && g_LinkMgr_1423A2A50.m_pMemory[start].m_next != start))
    {
        start = g_LinkMgr_1423A2A50.m_nHead;
    }
    s64 cur = start;
    s32 total = 0;
    do
    {
        if (static_cast<u64>(cur) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) ||
            cur > g_LinkMgr_1423A2A50.m_nHighWater ||
            (g_LinkMgr_1423A2A50.m_pMemory[cur].m_prev == cur && g_LinkMgr_1423A2A50.m_pMemory[cur].m_next != cur))
        {
            cur = g_LinkMgr_1423A2A50.m_nHead;
        }
        else
        {
            total += LinkStep_140D088A0(g_LinkMgr_1423A2A50.m_pMemory[cur].m_data);
            cur = g_LinkMgr_1423A2A50.m_pMemory[cur].m_next;
        }
    } while (cur != start && total <= g_pLimit_1423A1208->m_nLimit);
    g_nCursor_14238DD88 = cur;
}

// @decomp va=0x140ddbd40 size=193 symbol=PlayFirstAndThirdPersonAnimation_140DDBD40 status=cleaned name=sub_140ddbd40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayFirstAndThirdPersonAnimation_140DDBD40(CBaseEntity* ent, const char* fpAnim, const char* tpAnim)
{
    if (!ent || !reinterpret_cast<FnBool>(ent->vftable[0x2e8 / 8])(ent))
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (ResolveHandle(ent->m_hParent310))
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): Player should not be parented. Maybe use PlayFirstAndThirdPersonAnimationParented() instead.\n");
        return;
    }
    if (!fpAnim || !*fpAnim)
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): No first-person animation given\n");
        return;
    }
    if (!tpAnim || !*tpAnim)
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): No third-person animation given\n");
        return;
    }
    PlayFirstAndThirdImpl_140DDB960(ent, fpAnim, tpAnim);
}

} // namespace AgW2BWorldMisc
} // namespace ag_u12
