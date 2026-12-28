#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client C_ParticleSystemQuery & C_EntityDataInstantiator helpers
// ---------------------------------------------------------------------------

struct PSQ_Ray
{
    u8 pad_00[0x50];
    void* m_pUserData; // +0x50
    u8 pad_58[0x08];
    float m_flStart;   // +0x60 (actually +0x58 inside Ray)
};

struct PSQ_TraceFilter
{
    void* m_pVtbl;     // +0x00
    int m_nType;       // +0x08
    int m_pad0c;       // +0x0c
    void* m_pIgnore;   // +0x10
    void* m_pPad;      // +0x18
    int m_nGroup;      // +0x20
    int m_pad24;       // +0x24
};

struct PSQ_Trace
{
    u8 pad_00[0x30];
    float m_flFraction; // +0x30
    u8 pad_34[0x05];
    u8 m_bStartSolid;   // +0x39
    u8 pad_3a[0x06];
}; // sizeof = 0x40

struct PSQ_TraceBig
{
    u8 pad_00[0x39];
    u8 m_bStartSolid;   // +0x39
    u8 pad_3a[0x146];
}; // sizeof = 0x180

struct PSQ_IEngineTrace
{
    virtual void vfunc0() = 0;
    virtual void TraceRay_Simple(void* pRay, u32 fMask, void* pIgnore, PSQ_TraceBig* pTrace) = 0; // +0x08
    virtual void vfunc2() = 0;
    virtual void TraceRay(void* pRay, u32 fMask, PSQ_TraceFilter* pFilter, PSQ_Trace* pTrace) = 0; // +0x18
};

struct PSQ_LightParams
{
    float m_vecPos[3];    // +0x00
    float m_flRadius;     // +0x0c
    float m_flOne;        // +0x10
    float m_flBias;       // +0x14
    u8 m_bUseRadius;      // +0x18
    u8 m_bFlag1;          // +0x19
    u8 m_bFlag2;          // +0x1a
    u8 m_bFlag3;          // +0x1b
};

extern "C" float PSQ_QueryLight(void* pObj, const PSQ_LightParams* pParams);

struct PSQ_HandleEntry
{
    u8 pad_00[0x10044];
    int m_nState;       // +0x10044
    volatile long m_nRefCount; // +0x10048
    u8 pad_1004c[0x34];
    void* m_csLock;     // +0x10080 (CRITICAL_SECTION)
    u8 pad_10088[0x1ba];
    u8 m_nFlag;         // +0x10242
};

struct PSQ_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct PSQ_CBaseHandle
{
    u16 m_Index;
    u16 m_Serial;
};

struct PSQ_Mat4x4
{
    u8 data[0x40];
};

struct PSQ_Self49
{
    u8 pad_00[0x10];
    PSQ_Mat4x4 m_Matrices[2]; // +0x10
    int m_nWidth;             // +0x90
    int m_nHeight;            // +0x94
};

extern void* g_pPSQEngine;
extern PSQ_IEngineTrace* g_pPSQTrace;
extern void* g_pPSQTraceFilterVtbl;
extern u8* g_pPSQConVarState;
extern u8 g_PSQHandleTable[];
extern void* g_PSQFreeList;
extern void* g_PSQGlobalLock;
extern PSQ_CBaseHandle g_PSQLocalPlayerHandle;
extern PSQ_CEntInfo g_PSQEntList[];
extern int g_PSQFovScaleOffset;
extern void* g_pPSQDisplayInfo;

extern "C" void PSQ_RayInit(void* pRay, const float* pStart, const float* pEnd);
extern "C" void PSQ_AdjustTrace(PSQ_Trace* pTrace, const float* pEnd);
extern "C" void PSQ_FreeSlot(void* pFreeList, int idx);
extern "C" float C_Player_GetFOV(void* pPlayer);
extern "C" float PSQ_GetBaseFovScale(void);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lpCriticalSection);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lpCriticalSection);






// @decomp va=0x14083f9d0 symbol=C_ParticleSystemQuery_vfunc49 status=cleaned name=C_ParticleSystemQuery::vfunc_49 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystemQuery_vfunc49(PSQ_Self49* self)
{
    u8* pDisp = (u8*)g_pPSQDisplayInfo;
    typedef void (__fastcall* GetSizeFn)(void*, int*, int*);
    typedef bool (__fastcall* HasMatFn)(void*, u8);
    typedef PSQ_Mat4x4* (__fastcall* GetMatFn)(void*, u8);

    (*(GetSizeFn*)(*(u8**)pDisp + 0x78))(pDisp, &self->m_nWidth, &self->m_nHeight);
    for (int i = 0; i != 2; ++i)
    {
        if ((*(HasMatFn*)(*(u8**)g_pPSQDisplayInfo + 0x88))(g_pPSQDisplayInfo, (u8)i))
        {
            PSQ_Mat4x4* pM = (*(GetMatFn*)(*(u8**)g_pPSQDisplayInfo + 0x80))(g_pPSQDisplayInfo, (u8)i);
            self->m_Matrices[i] = *pM;
        }
        else
        {
            memset(&self->m_Matrices[i], 0, sizeof(PSQ_Mat4x4));
        }
    }
}
