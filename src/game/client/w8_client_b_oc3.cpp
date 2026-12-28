#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client 1-call helpers, status effects, and pool utilities
// ---------------------------------------------------------------------------

struct OC3_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern OC3_EntInfo g_OC3EntList[];

struct OC3_Vec3 { float x, y, z; };
extern OC3_Vec3   g_OC3DefVec_88F;
extern OC3_Vec3   g_OC3DefVec_87A;
extern const char g_szOC3Warn_88F_A[], g_szOC3Warn_88F_B[];
extern int        g_nOC3Idx_867, g_nOC3Idx_8A0_A, g_nOC3Idx_8A0_B;
extern float      g_flOC3Thresh_867, g_flOC3Min_8A0;
extern int        g_nOC3Max_905;
extern u8         g_bOC3Warned_905A, g_bOC3Warned_905B;
extern const char g_szOC3Warn_8B1[], g_szOC3Warn_888[], g_szOC3Warn_87A_A[], g_szOC3Warn_87A_B[], g_szOC3Warn_883[];
extern u8         g_OC3Base_888[];
extern const char* g_OC3Names_888[];
extern const char g_szOC3Empty[];
struct OC3_VObj { void* vtbl; };
extern OC3_VObj*  g_pOC3Mgr_883;
extern volatile s64 g_nOC3WriteIdx, g_nOC3ReadIdx;
extern u32        g_OC3RingBuf[0x4000];
struct OC3_PoolA
{
    u8* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    int m_pad1c;
    int m_FirstFree;
    int m_NumFree;
};
extern OC3_PoolA  g_OC3PoolA;
struct OC3_PoolB
{
    u8* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    u16 m_Size;
    u16 m_pad1a;
    u16 m_FirstFree;
    u16 m_NumFree;
};
extern OC3_PoolB  g_OC3PoolB;
extern u8         g_OC3Visited_912[];
struct OC3_TreeNode { u8 pad[0x0c]; u32 packed; u8 pad10[0x10]; };
extern OC3_TreeNode* g_pOC3Nodes_912;

extern "C" void  OC3_Call_88E9C0(u8* self);
extern "C" void  OC3_Call_88FC70(u8* self);
extern "C" float OC3_Call_890AE0(u8* self);
extern "C" void  OC3_Call_89D7C0(void* p, int idx, float* outA, float* outB, u8 flag);
extern "C" float OC3_Call_8A0680(float val, float lo);
extern "C" void  OC3_Call_89E300(u8* pTarget, u8 a, u8 b);
extern "C" void  OC3_Call_621D70(u8* self);
extern "C" void  OC3_Call_61E720(u8* self);
extern "C" void  OC3_Call_8A6910(u8* self);
extern "C" void  OC3_Call_8ACD80(void);
extern "C" void  OC3_Warning(const char* fmt, ...);
extern "C" int   OC3_Call_8EB4D0(void* tbl, const void* key);
extern "C" int*  OC3_Call_901340(void* unused, int idx);
extern "C" u16*  OC3_Call_9015C0(void* unused, u16 idx);
extern "C" void  OC3_Call_905FF0(u8* self, u8* pItem, int idx, u64 zero);

static __forceinline u8* OC3_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    OC3_EntInfo* info = &g_OC3EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}


extern "C" void OC3_88FD30(u8* self);
struct OC3_RingItem { u64 val; int status; int pad; };
struct OC3_RangeArr { int cur[4]; int max[4]; };
struct OC3_HashKey { u64 key; u64 pad; };

// @decomp va=0x14088fec0 symbol=OC3_88FEC0 status=cleaned name=sub_14088fec0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC3_88FEC0(u8* self)
{
    if (self[0x1534])
    {
        OC3_Warning(g_szOC3Warn_88F_A);
        return;
    }
    if (!self[0x1440])
    {
        OC3_Warning(g_szOC3Warn_88F_B);
        return;
    }
    OC3_Call_88FC70(self);
    OC3_88FD30(self);
}


// @decomp va=0x140867f10 symbol=OC3_867F10 status=cleaned name=sub_140867f10 subsys=client_entities
extern "C" DECOMP_NOINLINE bool OC3_867F10(u8* self)
{
    if (!self)
        return false;
    if ((self[0x2cac] & 1) || (self[0x98] & 0x10) || (self[0x3ad8] & 2))
        return true;
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(self, g_nOC3Idx_867, &a, &b, 0);
    return a > g_flOC3Thresh_867;
}

// @decomp va=0x140905980 symbol=OC3_905980 status=cleaned name=sub_140905980 subsys=client_entities
extern "C" DECOMP_NOINLINE float OC3_905980(void* p, int idx)
{
    if (idx < 0 || idx >= g_nOC3Max_905)
    {
        if (!g_bOC3Warned_905A)
            g_bOC3Warned_905A = 1;
        return 0.0f;
    }
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(p, idx, &a, &b, 0);
    return a;
}

// @decomp va=0x1409059e0 symbol=OC3_9059E0 status=cleaned name=sub_1409059e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float OC3_9059E0(void* p, int idx)
{
    if (idx < 0 || idx >= g_nOC3Max_905)
    {
        if (!g_bOC3Warned_905B)
            g_bOC3Warned_905B = 1;
        return 0.0f;
    }
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(p, idx, &a, &b, 0);
    return b;
}




// @decomp va=0x14089bcc0 symbol=StatusEffectPlugin_vfunc21 status=cleaned name=C_StatusEffectPlugin::vfunc_21 subsys=client_entities
extern "C" DECOMP_NOINLINE void StatusEffectPlugin_vfunc21(u8* self)
{
    u8* pTarget = OC3_ResolveHandle(*(u32*)(self + 0x424));
    if (pTarget && *(u8**)(pTarget + 0x9d0) != nullptr)
    {
        OC3_Call_89E300(pTarget, 0, 1);
        *(u8**)(pTarget + 0x9d0) = nullptr;
    }
    OC3_Call_61E720(self);
}









// @decomp va=0x1408839f0 symbol=OC3_8839F0 status=cleaned name=sub_1408839f0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* OC3_8839F0(u8* self)
{
    u16 idx = *(u16*)(self + 0x1310);
    if (idx == 0xff)
    {
        OC3_Warning(g_szOC3Warn_883, 0xff);
        return g_szOC3Empty;
    }
    int id = (int)idx;
    if (id == 0xffff || id == 0xff)
        return g_szOC3Empty;
    typedef const char* (__fastcall* GetFn)(OC3_VObj*, int);
    return (*(GetFn*)((u8*)g_pOC3Mgr_883->vtbl + 0x50))(g_pOC3Mgr_883, id);
}

struct OC3_HashBucket { u8* mem; u64 pad[3]; };
struct OC3_HashHolder { u64 vtbl; OC3_HashBucket* buckets; };



// @decomp va=0x140912df0 symbol=OC3_912DF0 status=cleaned name=sub_140912df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC3_912DF0(u64* bits, u32 idx)
{
    bits[idx >> 6] |= (1ull << (idx & 0x3f));
    u32 packed = g_pOC3Nodes_912[idx].packed;
    u32 count = packed & 0xffu;
    u32 base = (packed >> 8) & 0x3fffffu;
    for (u32 i = 0; i < count; ++i)
        OC3_912DF0(bits, base + i);
}
