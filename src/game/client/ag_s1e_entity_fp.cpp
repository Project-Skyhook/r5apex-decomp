// Wave 5 client_entities exact matches compiled with /fp:precise.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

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
