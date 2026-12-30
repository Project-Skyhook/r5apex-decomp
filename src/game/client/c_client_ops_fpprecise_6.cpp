// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <emmintrin.h>

// --- Merged from c_client_ops_fpprecise_4.cpp ---
namespace ag_u0 {
// Wave 5 client_entities exact matches compiled with /fp:precise.

// --- Section: ag_s1e_entity_fp.cpp (2 functions) ---
namespace W5Sec_0
{
namespace ClientEntityFpE
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    double realtime; // +0x00
    u8 m_pad08[0x08];
    float curtime;   // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_fValue; // +0x68
    s32 m_nValue;   // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct SimpleColorSrc
{
    u8 m_pad00[0x40];
    u8 r, g, b; // +0x40
};

struct ScaledValueEnt
{
    u8 m_pad00[0x3C8];
    float m_flScale;  // +0x3C8
    u8 m_pad3CC[0x1E74];
    u8* m_pDataTable; // +0x2240
};

struct StatData
{
    u8 m_pad00[0x1B58];
    s32 m_nCount;  // +0x1B58
    u8 m_pad1B5C[0x28];
    u8 m_bInvalid; // +0x1B84
};

struct StatFadeData
{
    u8 m_pad00[0x1428];
    float m_flStartTime; // +0x1428
};

struct EngineVtbl
{
    u8 m_pad00[0xB8];
    void (*ExecuteClientCmd)(void* self, const char* cmd);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct SmoothEnt
{
    u8 m_pad00[0x4050];
    float m_flStartTime; // +0x4050
    float m_flDuration;  // +0x4054
    float m_flStartVal;  // +0x4058
    float m_flTargetVal; // +0x405C
};

struct ParticleData
{
    u8 m_pad00[0x1A0];
    float m_flLifetime; // +0x1A0
};

struct ParticleState
{
    u8 m_pad00[0x70];
    float m_flEndTime;     // +0x70
    float m_flStartTime;   // +0x74
    u8 m_pad78[0x20];
    ParticleData* m_pData; // +0x98
};

struct ParticleSysEnt
{
    u8 m_pad00[0xAB8];
    ParticleState* m_pState; // +0xAB8
};

struct ParticleClock
{
    u8 m_pad00[0x250];
    float m_flTime; // +0x250
};

struct SpeedScaleEnt
{
    u8 m_pad00[0x3DC];
    u32 m_hParent;     // +0x3DC
    u8 m_pad3E0[0x1690];
    float m_flMult;    // +0x1A70
    u8 m_pad1A74[0x7CC];
    u8* m_pDataTable;  // +0x2240
    u8 m_pad2248[0x5CC];
    u8 m_bOverride;    // +0x2814
};

struct TeamEntVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct TeamEnt
{
    TeamEntVtbl* vtbl;
};

struct RatioTarget
{
    u8 m_pad00[0x1690];
    s32 m_nCur; // +0x1690
    s32 m_nMax; // +0x1694
};

struct RatioOwnerVtbl
{
    u8 m_pad00[0x5F0];
    bool (*HasTarget)(void* self);
};

struct RatioOwner
{
    RatioOwnerVtbl* vtbl;
    u8 m_pad08[0x12F8];
    u32 m_hTarget; // +0x1300
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;     // +0x0C
    s32 m_nOffset;   // +0x10
    u8 m_pad14[0x24];
};

struct NetVarSysVtbl
{
    u8 m_pad00[0x760];
    float (*GetTime)(void* self, s32 offset);
};

struct NetVarSys
{
    NetVarSysVtbl* vtbl;
};

struct ScrubReader
{
    u8 m_pad00[0x04];
    s32 m_nArgCount;    // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct FadeItem
{
    u8 m_pad00[0x460];
    float m_flDuration; // +0x460
    float m_flEndTime;  // +0x464
};

struct Shared61B
{
    u8 m_pad00[0xC0];
    float* m_pA; // +0xC0
    float* m_pB; // +0xC8
    float* m_pC; // +0xD0
};

struct ModelPropSubVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropSub
{
    ModelPropSubVtbl* vtbl;
};

struct ModelPropBase
{
    u8 m_pad00[0x134];
    s32 m_nCount; // +0x134
};

struct ModelPropOverride
{
    u8 m_pad00[0x60];
    s32 m_nCount; // +0x60
};

struct ModelPropData
{
    u8 m_pad00[0x08];
    ModelPropBase* m_pBase;         // +0x08
    ModelPropOverride* m_pOverride; // +0x10
};

struct ModelPropEnt
{
    u8 m_pad00[0x10];
    ModelPropSub m_sub10;     // +0x10
    u8 m_pad18[0xF1C];
    float m_flValues[1];      // +0xF34
    u8 m_padF38[0x1A8];
    ModelPropData* m_pData;   // +0x10E0
};

struct PanelOffsetVtbl
{
    u8 m_pad00[0x3B8];
    void (*SetOffset)(void* self, u16 id, float value);
};

struct PanelOffset
{
    PanelOffsetVtbl* vtbl;
};

struct ArcEvalTarget
{
    u8 m_pad00[0x1A24];
    float m_flMin; // +0x1A24
    float m_flMax; // +0x1A28
};
} // namespace ClientEntityFpE
using namespace ClientEntityFpE;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" u32 g_nScaleOffset_142385F98;
extern "C" u32 g_nSpeedOffset_142386F60;
extern "C" ConVar* g_pSpeedEnabled_142317FE8;
extern "C" ConVar* g_pSpeedOverride_142318B28;

// @decomp va=0x14086e750 symbol=C_Player_vfunc206_14086E750 status=cleaned name=C_Player::vfunc_206 subsys=client_entities
extern "C" DECOMP_NOINLINE float C_Player_vfunc206_14086E750(ScaledValueEnt* self)
{
    float scale = (self->m_flScale != 0.0f) ? self->m_flScale : 1.0f;
    return scale * *reinterpret_cast<float*>(self->m_pDataTable + g_nScaleOffset_142385F98);
}

// @decomp va=0x14086d6a0 symbol=Player_GetSpeedScale_14086D6A0 status=cleaned name=sub_14086d6a0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Player_GetSpeedScale_14086D6A0(SpeedScaleEnt* self)
{
    if (g_pSpeedEnabled_142317FE8->m_nValue != 0)
    {
        u32 h = self->m_hParent;
        if (h != 0xFFFFFFFF)
        {
            EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
            if (info.m_nSerial == (h >> 16) && info.m_pEntity)
                return 1.0f;
        }
    }
    if (self->m_bOverride)
        return g_pSpeedOverride_142318B28->m_fValue;
    float base = *reinterpret_cast<float*>(self->m_pDataTable + g_nSpeedOffset_142386F60);
    return (base - 1.0f) * self->m_flMult + 1.0f;
}
} // namespace W5Sec_0
} // namespace ag_u0

// --- Merged from c_client_ops_fpprecise_5.cpp ---
namespace ag_u1 {
// Wave 6 client_entities exact matches compiled with /fp:precise.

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
extern GlobalVarsBase* g_pClientGlobals_14171F448;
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
    float flBase = g_pConVarScale_1422DECD8->m_fValue * g_pClientGlobals_14171F448->absframe;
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
} // namespace ag_u1

// --- Merged from c_client_ops_fpprecise_6.cpp ---
namespace ag_u2 {
// Source Engine client entities: precise floating-point helpers (200-399 B).

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float m_curTime10;
};

struct ConVarF
{
    u8    pad_00[0x68];
    float m_flValue;
};

struct FileSysVtbl
{
    u8 pad_00[0xE8];
    void (*Printf)(void* self, void* file, const char* fmt, ...);
};
struct FileSysVtbl8
{
    u8 pad_00[0x18];
    void (*Close)(void* self, void* file);
};
struct FileSys
{
    FileSysVtbl*  vtbl;
    FileSysVtbl8* vtbl8;
};
struct FPSPanel74B
{
    u8    pad_00[0x330];
    void* m_file;
    u8    pad_338[0x20];
    s32   m_total;
    s32   m_buckets[61];
};

struct ModelInfo89B
{
    u32 pad_00;
    s32 m_w;
    s32 m_h;
};
struct MdlSys89BVtbl
{
    u8 pad_00[0x68];
    ModelInfo89B* (*GetInfo)(void* self, void* mdl);
};
struct MdlSys89B { MdlSys89BVtbl* vtbl; };
struct Sprite89BVtbl
{
    u8 pad_00[0x58];
    void* (*GetModel)(void* self);
};
struct Sprite89B
{
    Sprite89BVtbl* vtbl;
    u8             pad_08[0xA20];
    float          m_scaleA28;
    float          m_modeA2C;
    u8             m_bA30;
    u8             pad_A31[0x13];
    float          m_wA44;
    float          m_hA48;
};

struct Base696Vtbl
{
    u8 pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
};
struct Base696 { Base696Vtbl* vtbl; };
struct TeamEnt696
{
    u8  pad_00[0x3F0];
    s32 m_team;
};

struct Player701
{
    u8 pad_00[0x16B0];
    u8 m_sub16B0[0x100];
    u8 pad_17B0[0x9D4];
    u8 m_b2184;
    u8 pad_2185[0xAF7];
    u8 m_b2C7C;
};
struct Spec701Vtbl
{
    u8 pad_00[0x50];
    void (*Action50)(void* self, s32 zero, s32 val);
    u8 pad_58[0x188];
    float (*GetTime1E0)(void* self);
    u8 pad_1E8[0x10];
    void (*SetTime1F8)(void* self, float t);
};
struct Spec701 { Spec701Vtbl* vtbl; };

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVars* g_14171f448;
    extern u32 g_14172e9cc;
    extern u32 g_141732b04;
    extern void sub_1408ddb70(const char* fmt, ...);

    extern FileSys* g_14d40b390;
    extern MdlSys89B* g_14d413e20;

    extern float sub_14064a2b0(void* a, void* b, void* c);
    extern float sub_140649e30(void* a, void* b, s32 zero);

    extern bool sub_14082d9c0(s32 a, s32 b);

    extern Spec701 g_1422d0710;
    extern ConVarF* g_1422c2138;
    extern bool sub_140867f10(Player701* p);
    extern u8 sub_1407d1380(Player701* p);
    extern void* sub_1407d09f0(Player701* p);
    extern bool sub_1407cf1d0(void* sub, void* w);
    extern s32 sub_1407d0800(Player701* p, void* w);
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
    return (e->m_SerialNumber == (s32)(h >> 16)) ? e->m_pEntity : nullptr;
}
} // namespace

// @decomp va=0x14074be20 symbol=sub_14074be20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14074be20(FPSPanel74B* self)
{
    if (self->m_total > 0)
    {
        g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "\n\nTotal Frames : %3i\n\n", self->m_total);
        g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "Frame Rate, Number of Frames, Percent of Frames\n");
        for (s32 i = 0; i <= 60; ++i)
        {
            s32 n = self->m_buckets[i];
            float pct = ((float)n / (float)self->m_total) * 100.0f;
            g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "%3i, %3i, %5.1f\n", i, n, (double)pct);
            self->m_buckets[i] = 0;
        }
    }
    g_14d40b390->vtbl8->Close(&g_14d40b390->vtbl8, self->m_file);
    self->m_file = nullptr;
    self->m_total = 0;
}

// @decomp va=0x14089b3a0 symbol=sub_14089b3a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14089b3a0(Sprite89B* self, Vec3* mins, Vec3* maxs)
{
    float s;
    if (self->m_modeA2C == 0.0f)
        s = self->m_scaleA28;
    else
        s = (self->m_wA44 > self->m_hA48) ? self->m_wA44 : self->m_hA48;
    s *= 0.5f;
    if (!self->m_bA30)
    {
        ModelInfo89B* info = g_14d413e20->vtbl->GetInfo(g_14d413e20, self->vtbl->GetModel(self));
        if (info)
        {
            s32 dim = (info->m_w > info->m_h) ? info->m_w : info->m_h;
            s *= (float)dim;
        }
    }
    mins->x = -s; mins->y = -s; mins->z = -s;
    maxs->x = s; maxs->y = s; maxs->z = s;
}

// @decomp va=0x1406cb540 symbol=sub_1406cb540 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float sub_1406cb540(void* a, void* b, void* c, s32 mode, s32 kind, s32 amount, float* outScale)
{
    float base = sub_14064a2b0(a, b, c);
    if (base <= 0.0f)
        return 0.0f;
    float dist = sub_140649e30(a, b, 0);
    if (dist <= 0.0f)
        return 0.0f;
    if (kind == 14)
        return (float)amount * 0.003921568859368563f * base;
    float f = 1440000.0f / (dist * dist);
    if (f < 0.0f) f = 0.0f;
    else if (f > 1.0f) f = 1.0f;
    if (mode != 9)
    {
        if (*outScale == 0.0f)
            *outScale = 1.0f;
        *outScale *= dist * 0.004999999888241291f;
    }
    return f * base;
}

// @decomp va=0x14088fdd0 symbol=sub_14088fdd0 status=cleaned subsys=client_entities
extern "C" bool sub_14088fdd0(float dur, float easeIn, float easeOut)
{
    if (0.0f >= dur)
    {
        sub_1408ddb70("Duration (%.3f) must be greater than zero.\n", dur);
        return false;
    }
    if (0.0f > easeIn)
    {
        sub_1408ddb70("Ease-in time (%.3f) must be greater than or equal to zero.\n", easeIn);
        return false;
    }
    if (0.0f > easeOut)
    {
        sub_1408ddb70("Ease-out time (%.3f) must be greater than or equal to zero.\n", easeOut);
        return false;
    }
    if (easeIn + easeOut > dur)
    {
        sub_1408ddb70("Duration (%.3f) must be greater than the combined ease-in (%.3f) and the ease-out (%.3f) times.\n", dur, easeIn, easeOut);
        return false;
    }
    union { float f; u32 u; } cv;
    cv.f = dur;
    if ((cv.u & 0x7F800000u) == 0x7F800000u)
    {
        sub_1408ddb70("Duration is infinite.\n");
        return false;
    }
    return true;
}

// @decomp va=0x1406962a0 symbol=shared_vfunc_6962a0 status=cleaned subsys=client_entities
extern "C" void shared_vfunc_6962a0(u8* self10, Vec3* out)
{
    if (self10[0x13B0])
    {
        TeamEnt696* loc = (TeamEnt696*)ResolveHandle(g_14172e9cc);
        s32 localTeam = loc ? loc->m_team : 0;
        Base696* base = (Base696*)(self10 - 0x10);
        if (sub_14082d9c0(base->vtbl->GetTeam(base), localTeam))
        {
            out->x = (float)self10[0x13B1] / 255.0f;
            out->y = (float)self10[0x13B2] / 255.0f;
            out->z = (float)self10[0x13B3] / 255.0f;
            return;
        }
    }
    out->x = (float)self10[0x40] / 255.0f;
    out->y = (float)self10[0x41] / 255.0f;
    out->z = (float)self10[0x42] / 255.0f;
}

// @decomp va=0x140701270 symbol=sub_140701270 status=cleaned subsys=client_entities
extern "C" void sub_140701270()
{
    Player701* p = (Player701*)ResolveHandle(g_141732b04);
    if (!p || sub_140867f10(p) || p->m_b2184 == 1)
        return;
    if (!p->m_b2C7C && sub_1407d1380(p) == 3)
        return;
    float lastTime = g_1422d0710.vtbl->GetTime1E0(&g_1422d0710);
    float dt = g_14171f448->m_curTime10 - lastTime;
    if (dt > 0.0f && g_1422c2138->m_flValue > dt)
        return;
    void* w = sub_1407d09f0(p);
    if (!w || sub_1407cf1d0(p->m_sub16B0, w))
        return;
    g_1422d0710.vtbl->SetTime1F8(&g_1422d0710, g_14171f448->m_curTime10);
    s32 val = sub_1407d0800(p, w);
    g_1422d0710.vtbl->Action50(&g_1422d0710, 0, val);
}
} // namespace ag_u2

// --- Merged from c_client_ops_fpprecise_7.cpp ---
namespace ag_u3 {
// Client entities (< 200 B): strict floating-point easing, clamping, and angle helpers.

namespace AgW1cFp
{

struct GlobalsFp
{
    u8 pad00[0x10];
    float curtime;
};

struct ConVarFloat
{
    u8 pad00[0x68];
    float value;
};

struct LightEntVtbl
{
    u8 pad00[0x3a0];
    void (*ScheduleUpdate)(void* self, float time);
};

struct LightEnt
{
    LightEntVtbl* vtbl;
    u8 pad08[0xa1c];
    float dist;
};

struct GridButtonPanel
{
    u8 pad00[0x334];
    float axis;
    u8 pad338[0x08];
    float deadzone;
};

extern "C"
{
    extern GlobalsFp* g_pGlobals_14171F448;
    extern ConVarFloat* g_pLightConVar_1422C83B8;
    extern bool g_bGridDisabled_14D410873;

    float Angle_ModSource_14042FE50(float angle);
    void Warning_1408DDB70(const char* fmt, ...);
}

} // namespace AgW1cFp

using namespace AgW1cFp;

// @decomp va=0x14088d040 symbol=ComputeClampedOffset_14088D040 status=cleaned name=sub_14088d040 subsys=client_entities
extern "C" DECOMP_NOINLINE float ComputeClampedOffset_14088D040(s32 count, s32 stride, float base)
{
    s32 d = count * stride - 0x10000;
    s32 ad = (d < 0) ? -d : d;
    float v = (0.0f > base) ? (static_cast<float>(ad) + base) : (base - static_cast<float>(ad));
    if (0.0f > v)
        return 0.0f;
    float maxV = static_cast<float>(count);
    return (v > maxV) ? maxV : v;
}

// @decomp va=0x1406b5b30 symbol=EaseInOutCubic_1406B5B30 status=cleaned name=sub_1406b5b30 subsys=client_entities
extern "C" DECOMP_NOINLINE float EaseInOutCubic_1406B5B30(float b, float c, float t, float d)
{
    const float half = 0.5f;
    float tn = t / (d * half);
    if (1.0f > tn)
        return (tn * tn * tn) * (c * half) + b;
    tn -= 2.0f;
    return (tn * tn * tn + 2.0f) * (c * half) + b;
}

// @decomp va=0x1406b5c00 symbol=EaseInOutBack_1406B5C00 status=cleaned name=C_NPC_SentryTurret::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE float EaseInOutBack_1406B5C00(float b, float c, float t, float d)
{
    const float s = 2.5949095f;
    t /= (d * 0.5f);
    if (1.0f > t)
        return (c * 0.5f) * (t * t * ((s + 1.0f) * t - s)) + b;
    t -= 2.0f;
    return (c * 0.5f) * (t * t * ((s + 1.0f) * t + s) + 2.0f) + b;
}

// @decomp va=0x1408cceb0 symbol=Angle_Normalize_1408CCEB0 status=cleaned name=sub_1408cceb0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Angle_Normalize_1408CCEB0(float angle)
{
    float norm = fmodf(Angle_ModSource_14042FE50(angle), 360.0f);
    if (norm > 180.0f)
        norm += -360.0f;
    else if (norm < -180.0f)
        norm += 360.0f;
    return norm;
}

// @decomp va=0x1406de130 symbol=LightEnt_SetDistance_1406DE130 status=cleaned name=sub_1406de130 subsys=client_entities
extern "C" DECOMP_NOINLINE void LightEnt_SetDistance_1406DE130(LightEnt* self, float dist)
{
    if (1.0f > dist)
        Warning_1408DDB70("Distance on light is too low! minimum distance is 1.0\n");
    self->dist = dist;
    self->vtbl->ScheduleUpdate(self, g_pGlobals_14171F448->curtime + g_pLightConVar_1422C83B8->value);
}

// @decomp va=0x140930860 symbol=GridButtonListPanel_vfunc114_140930860 status=cleaned name=GridButtonListPanel::vfunc_114 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_vfunc114_140930860(GridButtonPanel* self, s32 code, s32 value)
{
    if (code != 3 || g_bGridDisabled_14D410873)
        return;
    float norm = ((static_cast<float>(value) - -32768.0f) * 2.0f) / 65535.0f - 1.0f;
    self->axis = norm;
    if (fabsf(norm) < self->deadzone)
        self->axis = 0.0f;
}
} // namespace ag_u3

// --- Merged from c_client_ops_fpprecise_8.cpp ---
namespace ag_u4 {
// Client world-curve float remap helper (/fp:precise).

extern "C" extern u8* g_pWorldCurve_ec3;

// @decomp va=0x1408af9e0 size=142 status=cleaned symbol=GetWorldCurveFloat_8af9e0
extern "C" DECOMP_NOINLINE float GetWorldCurveFloat_8af9e0(float val)
{
    u8* obj = g_pWorldCurve_ec3;
    if (!obj[0xA40])
        return 3.4028234663852886e+38f;
    float b = *reinterpret_cast<float*>(obj + 0xA5C);
    float a = *reinterpret_cast<float*>(obj + 0xA58);
    float d = *reinterpret_cast<float*>(obj + 0xA54);
    float c = *reinterpret_cast<float*>(obj + 0xA50);
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float t = (val - a) / (b - a);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return c + (d - c) * t;
}
} // namespace ag_u4

// --- Merged from c_client_ops_fpprecise_9.cpp ---
namespace ag_u5 {
// Client entity exact-twin helpers: netvar getters and global map RemoveAll routines.

namespace
{
struct NetVarEntry_t1
{
    u8 pad00[0x0C];
    s32 m_nType;
    s32 m_nOffset;
    u8 pad14[0x24];
};
static_assert(sizeof(NetVarEntry_t1) == 0x38, "NetVarEntry stride");

struct GlobalNode_t1
{
    s32 m_nPrev;
    s32 m_nNext;
    u8 pad08[0x18];
};
static_assert(sizeof(GlobalNode_t1) == 0x20, "GlobalNode size");

struct GlobalList_t1
{
    u8 pad00[8];
    GlobalNode_t1* m_pMem;
    u32 m_nAlloc;
    u8 pad14[0x0C];
    s32 m_nHead;
    s32 m_nCount;
    s32 m_nFirstFree;
    s32 m_nMaxAlloc;
};

extern "C" {
    void sub_1408ddb70(const char* fmt, ...);
    bool sub_14088adf0(const char* name, s32* outIdx);

    extern NetVarEntry_t1 g_NetVars_88af_t1[];
    extern void* g_pNetVarMgr_88af_t1;

    extern GlobalList_t1 g_List_70f210_t1;
    extern GlobalList_t1 g_List_70f8a0_t1;
    extern GlobalList_t1 g_List_8fe960_t1;
    GlobalNode_t1* sub_140711e40(s32 unused_maxAlloc, s32 idx);
    GlobalNode_t1* sub_1407121a0(s32 unused_maxAlloc, s32 idx);
    GlobalNode_t1* sub_140901340(s32 unused_maxAlloc, s32 idx);
}
} // namespace

// @decomp va=0x14088af40 size=126 status=cleaned symbol=GetNetVarBool_88af40
extern "C" DECOMP_NOINLINE bool GetNetVarBool_88af40(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return false;
    bool res = false;
    if (g_NetVars_88af_t1[idx].m_nType != 0)
    {
        sub_1408ddb70("Network var \"%s\" is not a bool", name);
    }
    else
    {
        using GetBoolFn = bool (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetBoolFn**>(g_pNetVarMgr_88af_t1))[0x748 / 8](
            g_pNetVarMgr_88af_t1, g_NetVars_88af_t1[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x14088afc0 size=128 status=cleaned symbol=GetNetVarTime_88afc0
extern "C" DECOMP_NOINLINE float GetNetVarTime_88afc0(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return 0.0f;
    float res = 0.0f;
    if (g_NetVars_88af_t1[idx].m_nType != 6)
    {
        sub_1408ddb70("Network var \"%s\" is not a time", name);
    }
    else
    {
        using GetTimeFn = float (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetTimeFn**>(g_pNetVarMgr_88af_t1))[0x760 / 8](
            g_pNetVarMgr_88af_t1, g_NetVars_88af_t1[idx].m_nOffset);
    }
    return res;
}

#define DEFINE_GLOBAL_LIST_REMOVE_ALL(name, gList, findFn) \
extern "C" DECOMP_NOINLINE void name() \
{ \
    GlobalList_t1& list = gList; \
    if (list.m_nMaxAlloc == -1) \
        return; \
    s32 i = (list.m_nAlloc > 0) ? 0 : -1; \
    while (i != -1) \
    { \
        if (static_cast<u32>(i) < list.m_nAlloc && i <= list.m_nMaxAlloc) \
        { \
            GlobalNode_t1* n = findFn(list.m_nMaxAlloc, i); \
            if (n->m_nPrev != i) \
            { \
                s32 h = list.m_nFirstFree; \
                list.m_pMem[i].m_nNext = h; \
                list.m_pMem[i].m_nPrev = i; \
                list.m_nFirstFree = i; \
            } \
        } \
        if (i == list.m_nMaxAlloc) \
            break; \
        s32 next = i + 1; \
        i = (static_cast<u32>(next) < list.m_nAlloc) ? next : -1; \
    } \
    list.m_nHead = -1; \
    list.m_nCount = 0; \
}

// @decomp va=0x14070f210 size=171 status=cleaned symbol=GlobalList_RemoveAll_70f210
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_70f210, g_List_70f210_t1, sub_140711e40)

// @decomp va=0x14070f8a0 size=171 status=cleaned symbol=GlobalList_RemoveAll_70f8a0
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_70f8a0, g_List_70f8a0_t1, sub_1407121a0)

// @decomp va=0x1408fe960 size=171 status=cleaned symbol=GlobalList_RemoveAll_8fe960
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_8fe960, g_List_8fe960_t1, sub_140901340)
} // namespace ag_u5
