#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client entity accessors, vgui helpers, and hash lookups
// ---------------------------------------------------------------------------

struct CL4_VObj { void* vtbl; };

struct CL4_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL4_EntInfo g_CL4EntList[];

extern float*     g_pCL4Globals;
extern CL4_VObj*  g_pCL4Sound;
extern const char g_szCL4WarnEmpty[];
extern const char g_szCL4WarnMissing[];
extern u8*        g_pCL4Arr_8D4;
extern CL4_VObj*  g_pCL4Target_8CE;
extern CL4_VObj*  g_pCL4Mgr_92C;
extern u8*        g_pCL4Flyout;
extern u8*        g_pCL4ConVar_789;
extern CL4_VObj*  g_pCL4Engine_789;
extern const char g_szCL4Cmd_789[];
extern CL4_VObj*  g_pCL4StrMgr;
extern int        g_nCL4Off_866;
extern CL4_VObj   g_CL4MsgPool;
extern const char g_szCL4MsgName[];

extern "C" void CL4_Warning(const char* fmt, ...);
extern "C" void CL4_Call_84C570(void* p);
extern "C" void CL4_Call_93BD40(u8* pFlyout, void* ctx);
extern "C" void __declspec(dllimport) InitializeCriticalSection(void* lpCS);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lpCS);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lpCS);

static __forceinline u8* CL4_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL4_EntInfo* info = &g_CL4EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

struct CL4_Slab;
struct CL4_SlabMgr
{
    CL4_VObj* pool;
    u32       pad08;
    u32       cursor;
    CL4_Slab* cur;
};




struct CL4_Slab { CL4_Slab* next; u32 endOff; };
struct CL4_Bucket { u8* m_pMemory; u8 pad[0x10]; int m_Size; int m_pad; };

// @decomp va=0x140869de0 symbol=CL4_869DE0 status=cleaned name=sub_140869de0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL4_869DE0(u8* self)
{
    u8* ent = CL4_ResolveHandle(*(u32*)(self + 0x2998));
    if (!ent)
        return false;
    typedef bool (__fastcall* BoolFn)(u8*);
    if (!(*(BoolFn*)(*(u8**)ent + 0x4e0))(ent))
        return false;
    return *(int*)(ent + 0xa0c) == 2;
}

// @decomp va=0x1408b26f0 symbol=CL4_8B26F0 status=cleaned name=sub_1408b26f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_8B26F0(const char* name)
{
    if (!name || !name[0])
    {
        CL4_Warning(g_szCL4WarnEmpty);
        return;
    }
    typedef int (__fastcall* PrecacheFn)(CL4_VObj*, const char*);
    if (!(*(PrecacheFn*)((u8*)g_pCL4Sound->vtbl + 0x10))(g_pCL4Sound, name))
        CL4_Warning(g_szCL4WarnMissing, name);
}

// @decomp va=0x140930490 symbol=GridButtonListPanel_vfunc113 status=cleaned name=GridButtonListPanel::vfunc_113 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_vfunc113(u8* self, int delta)
{
    u8* pBar = *(u8**)(self + 0x300);
    typedef int (__fastcall* GetValFn)(u8*);
    int val = (*(GetValFn*)(*(u8**)pBar + 0x780))(pBar);
    int step = (*(int*)(self + 0x328) + *(int*)(self + 0x318)) * delta;
    typedef void (__fastcall* SetValFn)(u8*, int);
    u8* pBar2 = *(u8**)(self + 0x300);
    (*(SetValFn*)(*(u8**)pBar2 + 0x778))(pBar2, val - step);
}



// @decomp va=0x1408ced60 symbol=CL4_8CED60 status=cleaned name=sub_1408ced60 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_8CED60(void* a, void* b, int c, int d, int e, u8 f, float g)
{
    if (!g_pCL4Target_8CE)
        return;
    typedef void (__fastcall* Fn)(CL4_VObj*, void*, void*, int, int, int, u8, float);
    (*(Fn*)((u8*)g_pCL4Target_8CE->vtbl + 0x28))(g_pCL4Target_8CE, a, b, c, d, e, f, g);
}


// @decomp va=0x14092cbf0 symbol=CL4_92CBF0 status=cleaned name=sub_14092cbf0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_92CBF0(u8* self)
{
    u16 h = *(u16*)(self + 0x2dc);
    if (h != 0xFFFF)
    {
        *(u16*)(self + 0x2dc) = 0xFFFF;
        typedef void (__fastcall* Fn)(CL4_VObj*, u16);
        (*(Fn*)((u8*)g_pCL4Mgr_92C->vtbl + 0x48))(g_pCL4Mgr_92C, h);
    }
    self[0x2fc] = 0;
}

// @decomp va=0x14093dab0 symbol=CL4_93DAB0 status=cleaned name=sub_14093dab0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_93DAB0(u8* ctx)
{
    u8* pFly = g_pCL4Flyout;
    if (!pFly)
        return;
    typedef bool (__fastcall* BoolFn)(u8*);
    if (!(*(BoolFn*)(*(u8**)pFly + 0x138))(pFly))
        return;
    u8* pOld = g_pCL4Flyout;
    g_pCL4Flyout = nullptr;
    CL4_Call_93BD40(pOld, ctx);
}


// @decomp va=0x14087a230 symbol=CL4_87A230 status=cleaned name=sub_14087a230 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87A230(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(float*)(self + (s64)idx * 4 + 0xb0c);
    return 0.0f;
}

// @decomp va=0x14087a300 symbol=CL4_87A300 status=cleaned name=sub_14087a300 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87A300(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(float*)(self + (s64)idx * 4 + 0xb74);
    return 0.0f;
}

// @decomp va=0x14087f7e0 symbol=CL4_87F7E0 status=cleaned name=sub_14087f7e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87F7E0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(float*)(self + (s64)idx * 4 + 0xac8);
    return 0.0f;
}

// @decomp va=0x14087f960 symbol=CL4_87F960 status=cleaned name=sub_14087f960 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87F960(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(float*)(self + (s64)idx * 4 + 0xa88);
    return 0.0f;
}


// @decomp va=0x14087a2b0 symbol=CL4_87A2B0 status=cleaned name=sub_14087a2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL4_87A2B0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(int*)(self + (s64)idx * 4 + 0xb40);
    return 0;
}

// @decomp va=0x14087f8b0 symbol=CL4_87F8B0 status=cleaned name=sub_14087f8b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL4_87F8B0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(int*)(self + (s64)idx * 4 + 0xaa8);
    return 0;
}

// @decomp va=0x1408acc20 symbol=CL4_8ACC20 status=cleaned name=sub_1408acc20 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CL4_8ACC20(u8* self)
{
    u8* base = self + 0x10040;
    u8* it = base + 0x224;
    for (int i = 0; i < 0x2000; ++i)
    {
        InitializeCriticalSection(it - 0x1e4);
        *(u64*)(it + 0) = 0xFFFFFFFFFFFFFFFFull;
        *(u64*)(it + 8) = 0xFFFFFFFFFFFFFFFFull;
        it += 0x240;
    }
    InitializeCriticalSection(self + 0x490060);
    *(u32*)(self + 0x490044) = 0x1fff;
    *(u32*)(self + 0x490040) = 0;
    *(u32*)(self + 0x490058) = 0;
    *(u32*)(self + 0x490048) = 0x240;
    *(u32*)(self + 0x49004c) = 0x2000;
    *(u8**)(self + 0x490050) = base;
    for (u32 i = 0; i < 0x1fff; ++i)
    {
        *(u32*)base = i + 1;
        base += 0x240;
    }
    *(u32*)base = 0x2000;
    return self;
}



struct CL4_HashTable
{
    CL4_Bucket* m_Buckets;
    s64         m_nAlloc;
    s64         m_nGrow;
    u32         m_nBucketCount;
    u32         m_pad1c;
    bool (__fastcall* m_Compare)(const void*, const void*);
    u32  (__fastcall* m_Hash)(const void*);
    u8          m_bPowerOfTwo;
    u8          m_pad31[3];
    u32         m_nMask;
};


