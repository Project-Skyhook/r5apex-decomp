#include "tier0/platform.h"

struct CConVar
{
    u8 pad_00[0x68];
    float m_flValue;
    s32 m_nValue;
};

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
};

extern "C" CConVar* g_pDebug_142334788;
extern "C" CConVar* g_pInterval_142334828;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(void* ent);
extern "C" void DebugDrawSphere_140B77D90(const float* pos, float radius, s32 r, s32 g, s32 b, bool noDepth, float duration);
extern "C" void sub_140F82730(void* ent, const float* pos, const float* ang);
extern "C" void SetNextThink_140B5CEC0(void* ent, float thinkTime, const char* context);

// @decomp va=0x140f802d0 symbol=Func_140F802D0 status=cleaned name=sub_140f802d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140F802D0(u8* ent)
{
    if (u8(*reinterpret_cast<u32*>(ent + 560) >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);
    if (u8(*reinterpret_cast<u32*>(ent + 560) >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);

    if (g_pDebug_142334788->m_nValue)
    {
        DebugDrawSphere_140B77D90(reinterpret_cast<const float*>(ent + 1104), *reinterpret_cast<const float*>(ent + 2840), 0, 255, 255, false, 0.1f);
        DebugDrawSphere_140B77D90(reinterpret_cast<const float*>(ent + 1104), 2.0f, 0, 255, 255, false, 0.1f);
    }

    sub_140F82730(ent, reinterpret_cast<const float*>(ent + 1104), reinterpret_cast<const float*>(ent + 1116));
    SetNextThink_140B5CEC0(ent, g_pInterval_142334828->m_flValue + gpGlobals_14D4EC368->m_flCurTime, nullptr);
}
