// Source Engine/Network: Container purge and destructor helpers

#include "tier0/platform.h"

struct IMemAlloc_GP2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GP2* g_pMemAlloc;
extern "C" IMemAlloc_GP2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GP2* GetMemAlloc_GP2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GP2
{
    void* m_pMemory; // +0x00
    s64   m_nAlloc;  // +0x08
    s64   m_nGrow;   // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_GP2()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAlloc = 0;
        }
    }
};

struct UtlVec32_GP2
{
    UtlMem_GP2 m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_GP2) == 0x20, "UtlVec32_GP2");

struct OuterVec_GP2
{
    UtlVec32_GP2* m_pElems; // +0x00
    s64           m_nAlloc; // +0x08
    s64           m_nGrow;  // +0x10
    s32           m_Size;   // +0x18
};

struct Obj269150_GP2
{
    u64        m_q00;
    UtlMem_GP2 m_Memory; // +0x08
    u64        m_q20;    // +0x20
    u64        m_q28;    // +0x28
    void*      m_p30;    // +0x30
};

struct Obj44f540_GP2
{
    UtlMem_GP2 m_MemA; // +0x00
    UtlMem_GP2 m_MemB; // +0x18
    void*      m_p30;  // +0x30
    u64        m_q38;  // +0x38
};

struct OuterVec48_GP2
{
    struct Elem48 { UtlMem_GP2 m_Memory; s64 m_q18; u64 m_pad20[2]; };
    static_assert(sizeof(Elem48) == 0x30, "Elem48");
    Elem48* m_pElems;
    s64     m_nAlloc;
    s64     m_nGrow;
    s32     m_Size;
};

struct Obj32c7b0_GP2
{
    u8         m_pad00[0x488];
    UtlMem_GP2 m_Mem488;
    u8         m_pad4A0[0x18E8 - 0x4A0];
    UtlMem_GP2 m_Mem18E8;
};

struct Sub214780_GP2
{
    u8  m_pad00[0x4C0];
    u64 m_q4C0;
};

struct Obj214780_GP2
{
    void*          m_pVtable; // +0x00
    u8             m_pad08[0x40];
    Sub214780_GP2* m_p48;     // +0x48
    u64            m_pad50;   // +0x50
    UtlVec32_GP2   m_Vec58;   // +0x58
};

extern "C" {
extern void* g_vtable_14132a020;

// @decomp va=0x14032c7b0 symbol=Obj_Purge_14032c7b0 status=matched name=sub_14032c7b0 subsys=network
void Obj_Purge_14032c7b0(Obj32c7b0_GP2* self)
{
    self->m_Mem18E8.Purge();
    self->m_Mem488.Purge();
}

// @decomp va=0x140214780 symbol=Obj_Dtor_140214780 status=matched name=sub_140214780 subsys=engine_core
void Obj_Dtor_140214780(Obj214780_GP2* self)
{
    self->m_pVtable = &g_vtable_14132a020;
    if (self->m_p48)
        self->m_p48->m_q4C0 = 0;
    self->m_Vec58.ClearAndPurge();
}

// @decomp va=0x1401e93d0 symbol=UtlVec_ClearPurge_1401e93d0 status=matched name=sub_1401e93d0 subsys=engine_core
void UtlVec_ClearPurge_1401e93d0(UtlVec32_GP2* self)
{
    self->ClearAndPurge();
}

// @decomp va=0x1401d1990 symbol=OuterVec_ClearPurge_1401d1990 status=matched name=sub_1401d1990 subsys=engine_core
void OuterVec_ClearPurge_1401d1990(OuterVec_GP2* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
        self->m_pElems[i].ClearAndPurge();
    self->m_Size = 0;
}

} // extern "C"
