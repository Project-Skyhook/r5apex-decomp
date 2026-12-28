// Shared weapon/combat entity scalar deleting destructors.

#include "tier0/platform.h"

struct IMemAllocWD
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocWD* g_pMemAlloc;
extern "C" IMemAllocWD* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void CBaseEntity_Dtor_WD(void* self);
extern "C" void C_BaseEntity_Dtor_WD(void* self);
extern "C" void SubDtor_e81700_WD(void* p);
extern "C" void SubDtor_edfd70_WD(void* p);
extern "C" void CNPCBase_Dtor_WD(void* p);

FORCEINLINE IMemAllocWD* GetMemAllocWD()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

FORCEINLINE void FreeEntityWD(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocWD()->Free(self);
        else
            operator_delete_sized(self, sz);
    }
}

template <typename T>
struct CUtlVectorWD
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_Size;             // +0x18

    FORCEINLINE void FindAndFastRemove(T elem)
    {
        for (s32 i = 0; i < m_Size; ++i)
        {
            if (m_pMemory[i] == elem)
            {
                if (i != -1 && m_Size > 0)
                {
                    if (i != m_Size - 1)
                        m_pMemory[i] = m_pMemory[m_Size - 1];
                    m_Size--;
                }
                return;
            }
        }
    }

    FORCEINLINE void Purge()
    {
        m_Size = 0;
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAllocWD()->Free(m_pMemory);
                m_pMemory = NULL;
            }
            m_nAllocationCount = 0;
        }
    }

    FORCEINLINE void PurgeMemoryOnly()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAllocWD()->Free(m_pMemory);
                m_pMemory = NULL;
            }
            m_nAllocationCount = 0;
        }
    }
};

// --- CVortexSphere::vfunc_1 (198B) ---
struct CVortexSphereNode
{
    void* m_pVTable;              // +0x00
    u8 pad_08[0xb40];
    CVortexSphereNode* m_pPrev;   // +0xb48
    CVortexSphereNode* m_pNext;   // +0xb50
};

extern "C" void* g_pVTable_CVortexSphere;
extern "C" CVortexSphereNode* g_pVortexSphereHead;

// --- CNPC_Marvin::vfunc_1 (224B) ---
extern "C" void* g_pVTable_Marvin_A0;
extern "C" void* g_pVTable_Marvin_A1;
extern "C" void* g_pVTable_Marvin_B0;
extern "C" void* g_pVTable_Marvin_B1;
extern "C" void* g_pVTable_Marvin_C0;
extern "C" void* g_pVTable_Marvin_C1;

// @decomp va=0x14102d050 symbol=CNPC_Marvin_ScalarDtor status=matched name=CNPC_Marvin::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Marvin_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* subA = p + 0x6a00;
    *(void**)(subA + 0x00) = &g_pVTable_Marvin_A0;
    *(void**)(subA + 0x10) = &g_pVTable_Marvin_A1;
    SubDtor_e81700_WD(subA);
    u8* subB = p + 0x69b0;
    *(void**)(subB + 0x00) = &g_pVTable_Marvin_B0;
    *(void**)(subB + 0x10) = &g_pVTable_Marvin_B1;
    SubDtor_e81700_WD(subB);
    u8* subC = p + 0x6878;
    *(void**)(subC + 0x00) = &g_pVTable_Marvin_C0;
    *(void**)(subC + 0x10) = &g_pVTable_Marvin_C1;
    SubDtor_e81700_WD(subC);
    SubDtor_edfd70_WD(p + 0x6790);
    CNPCBase_Dtor_WD(self);
    FreeEntityWD(self, flags, 0x6a50);
    return self;
}

// --- C_VortexSphere::vfunc_1 (242B) ---
struct C_VortexSphereNode
{
    void* m_pVTable0;             // +0x00
    u8 pad_08[0x08];
    void* m_pVTable1;             // +0x10
    void* m_pVTable2;             // +0x18
    void* m_pVTable3;             // +0x20
    void* m_pVTable4;             // +0x28
    u8 pad_30[0xa08];
    C_VortexSphereNode* m_pPrev;  // +0xa38
    C_VortexSphereNode* m_pNext;  // +0xa40
};

extern "C" void* g_pVTable_C_VortexSphere_0;
extern "C" void* g_pVTable_C_VortexSphere_1;
extern "C" void* g_pVTable_C_VortexSphere_2;
extern "C" void* g_pVTable_C_VortexSphere_3;
extern "C" void* g_pVTable_C_VortexSphere_4;
extern "C" C_VortexSphereNode* g_pClientVortexSphereHead;

// --- C_Zipline::vfunc_1 (283B) ---
struct IZiplineSub
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0;
    virtual void Cleanup() = 0; // +0x68
};

extern "C" void* g_pVTable_C_Zipline_0;
extern "C" void* g_pVTable_C_Zipline_1;
extern "C" void* g_pVTable_C_Zipline_2;
extern "C" void* g_pVTable_C_Zipline_3;
extern "C" void* g_pVTable_C_Zipline_4;
extern "C" CUtlVectorWD<void*> g_ClientZiplineList;

// @decomp va=0x140a0e8e0 symbol=C_Zipline_ScalarDtor status=matched name=C_Zipline::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_C_Zipline_0;
    *(void**)(p + 0x10) = &g_pVTable_C_Zipline_1;
    *(void**)(p + 0x18) = &g_pVTable_C_Zipline_2;
    *(void**)(p + 0x20) = &g_pVTable_C_Zipline_3;
    *(void**)(p + 0x28) = &g_pVTable_C_Zipline_4;
    g_ClientZiplineList.FindAndFastRemove(self);
    IZiplineSub* sub = *(IZiplineSub**)(p + 0xe38);
    if (sub)
    {
        sub->Cleanup();
        *(IZiplineSub**)(p + 0xe38) = NULL;
    }
    C_BaseEntity_Dtor_WD(self);
    FreeEntityWD(self, flags, 0x1040);
    return self;
}

// --- C_WallrunCurve::vfunc_1 (288B) ---
struct C_WallrunCurveWD
{
    u8 pad_00[0xa48];
    CUtlVectorWD<void*> m_Vec; // +0xa48
};

// --- CWallrunCurve::vfunc_1 (288B) ---
struct CWallrunCurveWD
{
    u8 pad_00[0xb28];
    CUtlVectorWD<void*> m_Vec; // +0xb28
};

// --- CZipline::vfunc_1 (315B) ---
extern "C" void* g_pVTable_CZipline;
extern "C" CUtlVectorWD<void*> g_ServerZiplineList;
extern "C" void Zipline_RemoveHelper(void* self, void* target);
extern "C" void Zipline_SubVecDtor(void* vec);
