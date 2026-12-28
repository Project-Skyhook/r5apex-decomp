// Large server-side world update and struct assignment routines.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <float.h>

struct DistTarget_CB7
{
    u8 pad00[0x554];
    Vector m_vecOrigin; // +0x554
    u8 pad560[0x5b0];
    f32 m_flDistSq;     // +0xb10
    u8 m_bDisabled;     // +0xb14
};

struct UtlVecDist_CB7
{
    DistTarget_CB7** m_pMemory; // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_nGrow;                // +0x10
    s32 m_Size;                 // +0x18
};

extern "C" UtlVecDist_CB7 g_DistTargetList_CB7;

// @decomp va=0x140cb7bf0 symbol=DistTargets_UpdateDistances_cb7bf0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void DistTargets_UpdateDistances_cb7bf0(const Vector* origin)
{
    s64 count = g_DistTargetList_CB7.m_Size;
    for (s64 i = 0; i < count; ++i)
    {
        DistTarget_CB7* ent = g_DistTargetList_CB7.m_pMemory[i];
        f32 distSq;
        if (!ent->m_bDisabled)
        {
            f32 dx = ent->m_vecOrigin.x - origin->x;
            f32 dy = ent->m_vecOrigin.y - origin->y;
            f32 dz = ent->m_vecOrigin.z - origin->z;
            distSq = dy * dy + dx * dx + dz * dz;
        }
        else
        {
            distSq = FLT_MAX;
        }
        ent->m_flDistSq = distSq;
    }
}

struct Elem20_E22
{
    u8 m_Data[0x14];
};

struct BlockE0_E22
{
    Elem20_E22 m_Items[10]; // +0x00..+0xc7 (10 * 0x14 = 0xc8)
    s64 m_nCount;           // +0xc8
    u32 m_nVal0;            // +0xd0
    u32 m_nVal1;            // +0xd4
    u32 m_nVal2;            // +0xd8
    u32 m_nVal3;            // +0xdc

    FORCEINLINE BlockE0_E22& operator=(const BlockE0_E22& other)
    {
        if (this != &other)
        {
            s64 n = other.m_nCount;
            m_nCount = (n != 0) ? n : 0;
            for (s64 i = 0; i < n; ++i)
                m_Items[i] = other.m_Items[i];
        }
        m_nVal0 = other.m_nVal0;
        m_nVal1 = other.m_nVal1;
        m_nVal2 = other.m_nVal2;
        m_nVal3 = other.m_nVal3;
        return *this;
    }
};

struct State_E220D0
{
    BlockE0_E22 m_Blocks[30]; // +0x00..+0x1a3f
    u32 m_nExtra0;            // +0x1a40
    u32 m_nExtra1;            // +0x1a44
    u8 m_Flags[0x38];         // +0x1a48..+0x1a7f
};
