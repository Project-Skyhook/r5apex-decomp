// Wave 6 client_entities exact matches compiled with /fp:precise.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace W6Sec_Fp
{
struct GlobalVarsBase
{
    double realtime;  // +0x00
    s32 framecount;   // +0x08
    u8 m_pad0C[0x04];
    float curtime;    // +0x10
    u8 m_pad14[0x14];
    float frametime;  // +0x28
    u8 m_pad2C[0x04];
    float absframe;   // +0x30
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_fValue; // +0x68
    s32 m_nValue;   // +0x6C
};

static inline float MinFloat(float a, float b)
{
    return (a < b) ? a : b;
}

extern "C" {
extern GlobalVarsBase* g_pGlobals;
extern ConVar* g_pConVarScale_1422DECD8;
extern ConVar* g_pConVarTicks_1422D8F58;
extern float g_flTimeStart_165710400;
extern float g_flTimeCur_165710408;

extern void* g_pScriptCallback_141723438;
extern void* g_pScriptVM_14D4D9700;

extern float __cdecl expf(float x);
extern float __cdecl fmodf(float x, float y);
extern float __cdecl Fn_14042FF30(float flTarget, float flCurrent);
extern bool __cdecl Fn_1406EC790(void* pSelf, void* pEntry);
extern void __cdecl Fn_1406EDA30(void* pSelf, void* pEntry, float flFrac);
extern void __cdecl Fn_1406EDC40(void* pSelf, void* pEntry);
extern void __cdecl Fn_14061DF10(void* pSelf);
extern void* __cdecl Fn_1407D9330(void* pEnt);
extern void __cdecl Fn_141055BF0(void* pVM, void* pObj, void* pArgs, int nArgs, void* pArg5, void* pArg6);
extern void __cdecl Fn_1407D7E40(void* pSelf, int nDirtyFlags);

// @decomp va=0x140737840 symbol=FrameStep_ComputeClamped_140737840 status=cleaned name=sub_140737840 subsys=client_entities
float __cdecl FrameStep_ComputeClamped_140737840()
{
    float flBase = g_pConVarScale_1422DECD8->m_fValue * g_pGlobals->absframe;
    int nTicks = g_pConVarTicks_1422D8F58->m_nValue;
    if (nTicks)
    {
        float flResult = 0.0f;
        if (!(0.0f > flBase))
        {
            float flElapsed = g_flTimeCur_165710408 - g_flTimeStart_165710400;
            float flTickOffset = (float)nTicks * (1.0f / 60.0f);
            float flSum = flElapsed + flTickOffset;
            flResult = MinFloat(flSum - 0.0001f, flBase);
        }
        return flResult;
    }
    return flBase;
}

// @decomp va=0x1408ccf00 symbol=Angle_ExpDecayBlend_1408CCF00 status=cleaned name=sub_1408ccf00 subsys=client_entities
float __cdecl Angle_ExpDecayBlend_1408CCF00(float flFrom, float flTo, float flRate, float flDt)
{
    float flDecay = expf(flRate * flDt);
    float flDiff = Fn_14042FF30(flTo, flFrom);
    float flAngle = fmodf(flDiff * (1.0f - flDecay) + 0.0f * flDecay + flFrom, 360.0f);
    if (flAngle > 180.0f)
        flAngle += -360.0f;
    else if (flAngle < -180.0f)
        flAngle += 360.0f;
    return flAngle;
}

// @decomp va=0x1406edfb0 symbol=Entry_ActivateAndApplyFrac_1406EDFB0 status=cleaned name=sub_1406edfb0 subsys=client_entities
void __cdecl Entry_ActivateAndApplyFrac_1406EDFB0(u8* pSelf, int nIndex)
{
    u8* pList = *(u8**)(pSelf + 0x448);
    u8* pEntry = *(u8**)(pList + 0x18) + (s64)nIndex * 0x18;
    if (pEntry[0x14] != 0 || !Fn_1406EC790(pSelf, pEntry))
        return;
    pEntry[0x14] = 1;
    int nMax = *(s32*)(pSelf + 0x510);
    float flFrac;
    if (nMax == 0)
    {
        flFrac = 1.0f;
    }
    else
    {
        float flRaw = (float)*(s32*)(pSelf + 0x3E0) / (float)nMax;
        flFrac = 0.0f;
        if (!(0.0f > flRaw))
            flFrac = MinFloat(1.0f, flRaw);
    }
    Fn_1406EDA30(pSelf, pEntry, flFrac);
    Fn_1406EDC40(pSelf, pEntry);
    pList[0] = 1;
}

// @decomp va=0x1406e0d40 symbol=C_PlayerVehicle_vfunc7_1406E0D40 status=cleaned name=C_PlayerVehicle::vfunc_7 subsys=client_entities
void __cdecl C_PlayerVehicle_vfunc7_1406E0D40(u8* pSelf, int nMode)
{
    Fn_14061DF10(pSelf);
    if (nMode == 1)
    {
        *(s32*)(pSelf + 0x1314) = 0;
        *(u32*)(pSelf + 0x131C) = *(u32*)(pSelf + 0x1318);
        return;
    }
    if (nMode == 2 && *(float*)(pSelf + 0x131C) != *(float*)(pSelf + 0x1318))
    {
        void* pCallback = g_pScriptCallback_141723438;
        if (pCallback)
        {
            u8* pEnt = pSelf - 0x18;
            void* pScriptEnt = pEnt ? Fn_1407D9330(pEnt) : 0;
            struct ScriptArg
            {
                void* m_pVal;
                u32 m_pad08;
                u32 m_nType;
            };
            ScriptArg arg;
            arg.m_nType = 0x00230000;
            arg.m_pVal = pScriptEnt;
            Fn_141055BF0(g_pScriptVM_14D4D9700, pCallback, &arg, 1, 0, 0);
        }
        *(u32*)(pSelf + 0x131C) = *(u32*)(pSelf + 0x1318);
    }
}

// @decomp va=0x14061f1a0 symbol=Bounds_SetMinMax_14061F1A0 status=cleaned name=sub_14061f1a0 subsys=client_entities
void __cdecl Bounds_SetMinMax_14061F1A0(u8* pSelf, const float* pMins, const float* pMaxs)
{
    int nDirty = 0;
    if (pMins[0] != *(float*)(pSelf + 0x158) ||
        pMins[1] != *(float*)(pSelf + 0x15C) ||
        pMins[2] != *(float*)(pSelf + 0x160))
    {
        *(float*)(pSelf + 0x158) = pMins[0];
        *(float*)(pSelf + 0x15C) = pMins[1];
        *(float*)(pSelf + 0x160) = pMins[2];
        nDirty = 1;
    }
    if (pMaxs[0] != *(float*)(pSelf + 0x164) ||
        pMaxs[1] != *(float*)(pSelf + 0x168) ||
        pMaxs[2] != *(float*)(pSelf + 0x16C))
    {
        *(float*)(pSelf + 0x164) = pMaxs[0];
        *(float*)(pSelf + 0x168) = pMaxs[1];
        *(float*)(pSelf + 0x16C) = pMaxs[2];
        nDirty |= 2;
    }
    if (nDirty)
        Fn_1407D7E40(pSelf, nDirty);
}

} // extern "C"
} // namespace W6Sec_Fp
