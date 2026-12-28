#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client entity float helpers, bitstream reads, and slider sync
// ---------------------------------------------------------------------------

struct CL5_VObj { void* vtbl; };

struct CL5_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL5_EntInfo g_CL5EntList[];

struct CL5_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};

struct CL5_HandleSlot
{
    u64 m_pad00;
    u8* m_pEnt;
    u64 m_pad10[2];
};

extern u8*            g_pCL5ConVar_86D;
extern u8*            g_pCL5ConVar_86D_B;
extern int            g_nCL5Off_86D;
extern float*         g_pCL5Globals;
extern int            g_nCL5Off_91E;
extern u32            g_CL5BitMasks[33];
extern float          g_flCL5Last_A;
extern float          g_flCL5Last_B;
extern u64            g_uCL5Zero_A;
extern u64            g_uCL5Zero_B;
extern CL5_VObj*      g_pCL5Timer;
extern CL5_VecPtr     g_CL5Vec_787;
extern CL5_HandleSlot g_CL5HandleTable[];
extern CL5_VObj*      g_pCL5Cvar;
extern u8             g_CL5StaticCvar[0x40];
extern u8             g_bCL5StaticCvarFlag;

static __forceinline u8* CL5_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL5_EntInfo* info = &g_CL5EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

struct CL5_BitBuf { u32* m_pDataIn; u32* m_pDataEnd; u32 m_nCurVal; int m_nBitsLeft; u8 pad[0x10]; u8 m_bOverflow; };

// @decomp va=0x140869210 symbol=CL5_869210 status=cleaned name=sub_140869210 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL5_869210(u8* self)
{
    if (!self[0x3ae0])
    {
        u8* ent = CL5_ResolveHandle(*(u32*)(self + 0x3adc));
        if (!ent || ent[0x730])
            return false;
    }
    float lim = *(float*)(self + 0x3b1c);
    if (lim > 0.0f && *(float*)(self + 0x1d18) - *(float*)(self + 0x3b08) > lim)
        return false;
    if (self[0x2c7c] && *(float*)(self + 0x3b0c) > 0.0f && *(float*)(self + 0x1d18) > *(float*)(self + 0x3b0c))
        return false;
    return true;
}








