// Client entity 1-call helpers (Wave 8 batch c01b)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client job submit, struct copy, trace, bitset & debug helpers
// ---------------------------------------------------------------------------

struct C01B_ConVar
{
    u8  pad_00[0x6c];
    s32 m_nValue;
};

#pragma pack(push, 4)
struct C01B_Job
{
    u64   p0;
    u64   p8;
    u8    bIdx;
    u8    bType;
    u16   pad12;
    u64   q14;
    u32   z1c;
    u64   info;
    u64   z28;
    u64   q30;
    u32   val38;
    u32   z3c;
};
#pragma pack(pop)
static_assert(sizeof(C01B_Job) == 0x40, "C01B_Job");

struct C01B_Out
{
    float f0;
    float f4;
    u32   u8;
    u32   uc;
    u32   u10;
    u32   u14;
    u32   u18;
    float f1c;
    float f20;
    u32   pad24;
    u64   q28;
    u64   q30;
    u64   q38;
    u64   q40;
    u64   q48;
    u64   q50;
};

extern C01B_ConVar* g_pC01B_Cvar912;
extern u8           g_bC01B_Flag912;
extern u32          g_nC01B_Mode912;
extern u8           g_C01B_ZeroArr[];
extern u8           g_bC01B_JobIdx;
extern u8           g_C01B_JobInfoBase[];
extern C01B_Job     g_C01B_Jobs[];
extern u64          g_qC01B_DoneA;
extern u32          g_nC01B_DoneB;
extern u32          g_nC01B_LastJob;

extern u32 g_nC01B_O8, g_nC01B_Oc, g_nC01B_O10, g_nC01B_O14, g_nC01B_O18;
extern u32 g_nC01B_O28, g_nC01B_O30, g_nC01B_O38, g_nC01B_O40, g_nC01B_O48, g_nC01B_O50;

extern void* g_pC01B_TraceFilterVtbl;
extern void* g_pC01B_EngineTrace;
extern u64*  g_pC01B_Bits;
extern u8*   g_pC01B_BitOut;
extern void* g_pC01B_DebugOverlay;

extern "C" s32  C01B_AllocJob(void);
extern "C" u8*  C01B_GetData80B(void* ctx);
extern "C" bool C01B_CheckBit(s32 tlsVal, u32 idx, u32 mask);
extern "C" s32  C01B_GetItemType(s32 id);





// @decomp va=0x1408cec30 symbol=C01B_8CEC30 status=cleaned name=sub_1408cec30 subsys=client_entities
extern "C" DECOMP_NOINLINE void C01B_8CEC30(float a, float b, const char* text, const float* color)
{
    s32 r = (1.0f >= color[0]) ? (s32)((double)color[0] * 255.0) : (s32)color[0];
    s32 g = (1.0f >= color[1]) ? (s32)((double)color[1] * 255.0) : (s32)color[1];
    s32 bl = (1.0f >= color[2]) ? (s32)((double)color[2] * 255.0) : (s32)color[2];
    if (!g_pC01B_DebugOverlay)
        return;
    typedef void (__fastcall* Fn)(void*, float, float, float, s32, s32, s32, s32, const char*, s32);
    (*(Fn*)(*(u8**)g_pC01B_DebugOverlay + 0x58))(g_pC01B_DebugOverlay, a, b, 0.02046f, r, g, bl, 0xff, text, 0);
}

