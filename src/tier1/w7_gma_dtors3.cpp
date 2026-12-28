// Source Engine/Network: Channel, message, and container destructors

#include "tier0/platform.h"

struct IMemAlloc_GD3
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GD3* g_pMemAlloc;
extern "C" IMemAlloc_GD3* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GD3* GetMemAlloc_GD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GD3
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_GD3()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_GD3
{
    UtlMem_GD3 m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_GD3) == 0x20, "UtlVec32_GD3");

struct CNetChan_GD3
{
    u8           m_pad00[0x48];
    UtlMem_GD3   m_Mem48;     // +0x48
    u8           m_pad60[0x20];
    UtlMem_GD3   m_Mem80;     // +0x80
    u8           m_pad98[0x20];
    UtlMem_GD3   m_MemB8;     // +0xB8
    u8           m_padD0[0x28];
    UtlVec32_GD3 m_VecF8;     // +0xF8
    u8           m_pad118[0x60];
    UtlVec32_GD3 m_Vec178;    // +0x178
    u8           m_pad198[0x20];
    void*        m_p1B8;      // +0x1B8
};

struct Obj1e39b0_GD3
{
    void*        m_pVtable;  // +0x00
    u8           m_Sub08[8]; // +0x08
    UtlMem_GD3   m_Mem10;    // +0x10
    u8           m_pad28[0x10];
    u8           m_Lock38[0x28]; // +0x38
    u8           m_pad60[0x10];
    UtlVec32_GD3 m_Vec70;    // +0x70
    UtlVec32_GD3 m_Vec90;    // +0x90
    u8           m_padB0[0x08];
    UtlVec32_GD3 m_VecB8;    // +0xB8
};

struct Obj1dae20_GD3
{
    u8           m_pad00[0x1500];
    u64          m_q1500;       // +0x1500
    u8           m_pad1508[0x08];
    UtlVec32_GD3 m_Outer;       // +0x1510
    UtlVec32_GD3 m_Vec1530;     // +0x1530
};

struct Obj47c010_GD3
{
    void*        m_pVtable; // +0x00
    UtlVec32_GD3 m_Vec08;   // +0x08
    UtlVec32_GD3 m_Vec28;   // +0x28
};

struct ClcEnt_GD3
{
    void*        m_pVtable; // +0x00
    u8           m_pad08[0x20];
    UtlVec32_GD3 m_Vec28;   // +0x28
};

extern "C" {
extern void CNetChan_Shutdown_14025f190(void* self, const char* reason, u8 bBad, u8 bUnused);
extern void Delete_14117fcf0(void* p, u32 flags);
extern void NetChan_Purge_14025f840(void* self);
extern void __declspec(dllimport) __stdcall LockCall_1412969a0(void* pLock);
extern void Sub_1401e99f0(void* p);
extern void Sub_1401e9bb0(void* p);
extern void OuterVec_ClearPurge_1401d1990(void* p);
extern void Sub_14047c140(void* p);
extern void FreeSized_1401b3280(void* p, size_t sz);

extern void* g_vtable_141324a78;
extern void* g_vtable_14136bc98;
extern void* g_vtable_141329e00;

struct Tree16_GD3
{
    u64        m_q00;
    UtlMem_GD3 m_Memory; // +0x08
    u16        m_Head;   // +0x20
    u16        m_Root;   // +0x22
    u16        m_w24;    // +0x24
    u16        m_w26;    // +0x26
};

extern UtlVec32_GD3 g_Vec_14173b4d8;
extern UtlVec32_GD3 g_Vec_14173b278;
extern s32          g_Count_14173b254;
extern void       (*g_pfnWarn_14d40e7e8)(const char*, s32);
extern const char   g_Str_14136ba60[];
extern u8           g_Pool_14173b248[0x30];
extern Tree16_GD3   g_Tree_14173b218;
extern void         PoolFree_140479530(void* p);
extern void         TreePurge_140269d60(void* p);

// @decomp va=0x14024c000 symbol=Glob_Teardown_14024c000 status=matched name=sub_14024c000 subsys=engine_core
void Glob_Teardown_14024c000()
{
    g_Vec_14173b4d8.ClearAndPurge();
    g_Vec_14173b278.ClearAndPurge();
    if (g_Count_14173b254 > 0 && g_pfnWarn_14d40e7e8)
        g_pfnWarn_14d40e7e8(g_Str_14136ba60, g_Count_14173b254);
    PoolFree_140479530(g_Pool_14173b248);
    TreePurge_140269d60(&g_Tree_14173b218);
    g_Tree_14173b218.m_Root = 0xFFFF;
    g_Tree_14173b218.m_Memory.Purge();
    g_Tree_14173b218.m_w26 = 0xFFFF;
    g_Tree_14173b218.m_Memory.Purge();
}

// @decomp va=0x14025f5d0 symbol=CNetChan_Dtor status=matched name=CNetChan::~CNetChan subsys=engine_core
void CNetChan_Dtor(CNetChan_GD3* self)
{
    CNetChan_Shutdown_14025f190(self, "NetChannel removed.", 1, 0);
    if (self->m_p1B8)
        Delete_14117fcf0(self->m_p1B8, 1);
    NetChan_Purge_14025f840(self);
    self->m_Vec178.ClearAndPurge();
    self->m_VecF8.ClearAndPurge();
    self->m_MemB8.Purge();
    self->m_Mem80.Purge();
    self->m_Mem48.Purge();
}

// @decomp va=0x1401dae20 symbol=Obj_Dtor_1401dae20 status=matched name=sub_1401dae20 subsys=engine_core
void Obj_Dtor_1401dae20(Obj1dae20_GD3* self)
{
    self->m_Vec1530.ClearAndPurge();
    OuterVec_ClearPurge_1401d1990(&self->m_Outer);
    self->m_Outer.m_Memory.Purge();
    self->m_Outer.m_Memory.Purge();
    self->m_q1500 = 0;
}

// @decomp va=0x14032cbf0 symbol=OuterVec_Dtor_14032cbf0 status=matched name=sub_14032cbf0 subsys=network
UtlVec32_GD3* OuterVec_Dtor_14032cbf0(UtlVec32_GD3* self)
{
    s64 nCount = self->m_Size;
    for (s64 i = 0; i < nCount; ++i)
    {
        UtlVec32_GD3* pElem = (UtlVec32_GD3*)((u8*)self->m_Memory.m_pMemory + i * 0x20);
        pElem->m_Size = 0;
        pElem->m_Memory.Purge();
    }
    OuterVec_ClearPurge_1401d1990(self);
    self->m_Memory.Purge();
    self->m_Memory.Purge();
    Delete_14117fcf0(self, 0x28);
    return self;
}

// @decomp va=0x14047c010 symbol=Obj_Dtor_14047c010 status=matched name=sub_14047c010 subsys=engine_core
void Obj_Dtor_14047c010(Obj47c010_GD3* self)
{
    self->m_pVtable = &g_vtable_14136bc98;
    Sub_14047c140(self);
    self->m_Vec28.ClearAndPurge();
    self->m_Vec08.ClearAndPurge();
}

// @decomp va=0x140302740 symbol=CLC_SetClientEntitlements_vfunc_0 status=matched name=CLC_SetClientEntitlements::vfunc_0 subsys=network
ClcEnt_GD3* CLC_SetClientEntitlements_vfunc_0(ClcEnt_GD3* self, u32 flags)
{
    self->m_Vec28.ClearAndPurge();
    self->m_pVtable = &g_vtable_141329e00;
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_GD3()->Free(self);
        else
            FreeSized_1401b3280(self, 0x48);
    }
    return self;
}

} // extern "C"
