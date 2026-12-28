// Source Engine Core: Vector element removal and object destructors

#include "tier0/platform.h"

struct IMemAlloc_GB
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GB* g_pMemAlloc;
extern "C" IMemAlloc_GB* CreateGlobalMemAlloc();
extern "C" void* memmove_14119e100(void* dst, const void* src, size_t n);

static FORCEINLINE IMemAlloc_GB* GetMemAlloc_GB()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GB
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
                GetMemAlloc_GB()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_GB
{
    UtlMem_GB m_Memory; // +0x00
    s32       m_Size;   // +0x18
    u32       m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct BikElem78_GB
{
    UtlMem_GB m_Mem00;  // +0x00
    u64       m_q18;    // +0x18
    UtlMem_GB m_Mem20;  // +0x20
    u8        m_pad38[0x40];
};
static_assert(sizeof(BikElem78_GB) == 0x78, "BikElem78_GB");

struct BikVec_GB
{
    BikElem78_GB* m_pMemory; // +0x00
    s64           m_nAlloc;  // +0x08
    s64           m_nGrow;   // +0x10
    s32           m_Size;    // +0x18
};

struct Obj1f5f60_GB
{
    void*        m_pVtable00; // +0x00
    void*        m_pVtable08; // +0x08
    u8           m_pad10[0x10];
    u8           m_Sub20[0x66]; // +0x20
    u16          m_wFlags86;  // +0x86
    u8           m_Lock88[0x58]; // +0x88
    UtlVec32_GB  m_VecE0;     // +0xE0
};

extern "C" {
extern void Sub_140470fb0(void* p);
extern void __declspec(dllimport) __stdcall Lock_1412969a0(void* pLock);
extern void Sub_140480d40(void* p);
extern void* g_vtable_141326118;
extern void* g_vtable_14136bc08;
extern void* g_vtable_141324a78;

// @decomp va=0x1401f5f60 symbol=Obj_Dtor_1401f5f60 status=matched name=sub_1401f5f60 subsys=engine_core
void Obj_Dtor_1401f5f60(Obj1f5f60_GB* self)
{
    self->m_VecE0.ClearAndPurge();
    self->m_pVtable08 = &g_vtable_141326118;
    if (self->m_wFlags86 & 2)
    {
        Sub_140470fb0(&self->m_pVtable08);
        self->m_wFlags86 |= 1;
    }
    Lock_1412969a0(self->m_Lock88);
    self->m_pVtable08 = &g_vtable_14136bc08;
    Sub_140480d40(self->m_Sub20);
    self->m_pVtable00 = &g_vtable_141324a78;
}

} // extern "C"
