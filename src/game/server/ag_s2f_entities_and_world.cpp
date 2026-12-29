// @decomp-flags /fp:precise
// Server entity lifecycle, world props, doors, triggers, trace filters, and server print/command helpers.

#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <string.h>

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
