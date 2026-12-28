// Source Engine/Network: Composite object destructors and global container teardown

#include "tier0/platform.h"

struct IMemAlloc_GD
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GD* g_pMemAlloc;
extern "C" IMemAlloc_GD* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GD* GetMemAlloc_GD()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GD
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
                GetMemAlloc_GD()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_GD
{
    UtlMem_GD m_Memory; // +0x00
    s32       m_Size;   // +0x18
    u32       m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_GD) == 0x20, "UtlVec32_GD");

struct ElemF0_GD { u8 d[0xF0]; };

struct Obj1e6790_GD
{
    u64         m_q00;
    u64         m_pad04_no; // note: m_Vecs start at +0x08
};

#pragma pack(push, 8)
struct Obj1e6790_Layout_GD
{
    u64         m_q00;
    UtlVec32_GD m_Vec08; // +0x08
    UtlVec32_GD m_Vec28; // +0x28
    UtlVec32_GD m_Vec48; // +0x48
    UtlVec32_GD m_Vec68; // +0x68 (array of 0xF0 elems!)
    UtlVec32_GD m_Vec88; // +0x88
    UtlVec32_GD m_VecA8; // +0xA8
    UtlVec32_GD m_VecC8; // +0xC8
    UtlVec32_GD m_VecE8; // +0xE8
};
#pragma pack(pop)

struct Obj44d8e0_GD
{
    UtlVec32_GD m_Vecs[8]; // +0x00..+0xF0 (0x141f06fc0..0x141f070a0)
    u8          m_Sub[0x40];
    UtlVec32_GD m_Outer;   // +0x128? unused — globals are explicit below
};

struct Obj30c840_GD
{
    void*       m_pVtable00; // +0x00
    void*       m_pVtable08; // +0x08
    u8          m_pad10[0x186A8 - 0x10];
    UtlMem_GD   m_Mem186A8;  // +0x186A8
    u8          m_pad186C0[0x48720 - 0x186C0];
    UtlVec32_GD m_Vec48720;  // +0x48720
    u8          m_pad48740[0x48760 - 0x48740];
    UtlVec32_GD m_Vec48760;  // +0x48760
    u8          m_pad48780[0x487C0 - 0x48780];
    u8          m_Sub487C0[0x10];
};

extern "C" {
extern void Obj_Purge7_1401ea550(void* pElem);
extern void OuterVec32_Purge_1401e2e60(void* pVec);
extern void Obj_Purge_14044f540(void* pObj);
extern void SubDtor_140263650(void* pObj);

extern UtlVec32_GD g_Vec_141f070e8;
extern UtlVec32_GD g_Vec_141f070c8;
extern UtlVec32_GD g_Vec_141f070a0;
extern UtlVec32_GD g_Vec_141f07080;
extern UtlVec32_GD g_Vec_141f07060;
extern UtlVec32_GD g_Vec_141f07040;
extern UtlVec32_GD g_Vec_141f07020;
extern UtlVec32_GD g_Vec_141f07000;
extern UtlVec32_GD g_Vec_141f06fe0;
extern UtlVec32_GD g_Vec_141f06fc0;
extern void*       g_vtable_141344880;
extern void*       g_vtable_141344920;

// @decomp va=0x1401e6790 symbol=Obj_Dtor_1401e6790 status=matched name=sub_1401e6790 subsys=engine_core
void Obj_Dtor_1401e6790(Obj1e6790_Layout_GD* self)
{
    self->m_VecE8.ClearAndPurge();
    self->m_VecC8.ClearAndPurge();
    self->m_VecA8.ClearAndPurge();
    self->m_Vec88.ClearAndPurge();
    for (s32 i = self->m_Vec68.m_Size - 1; i >= 0; --i)
        Obj_Purge7_1401ea550((u8*)self->m_Vec68.m_Memory.m_pMemory + (s64)i * 0xF0);
    self->m_Vec68.ClearAndPurge();
    self->m_Vec48.ClearAndPurge();
    self->m_Vec28.ClearAndPurge();
    self->m_Vec08.ClearAndPurge();
}

// @decomp va=0x14044d8e0 symbol=Glob_Teardown_14044d8e0 status=matched name=sub_14044d8e0 subsys=engine_core
void Glob_Teardown_14044d8e0()
{
    OuterVec32_Purge_1401e2e60(&g_Vec_141f070e8);
    g_Vec_141f070e8.m_Memory.Purge();
    g_Vec_141f070e8.m_Memory.Purge();
    for (s32 i = g_Vec_141f070c8.m_Size - 1; i >= 0; --i)
        Obj_Purge_14044f540((u8*)g_Vec_141f070c8.m_Memory.m_pMemory + (s64)i * 0x40);
    g_Vec_141f070c8.ClearAndPurge();
    *(u64*)&g_Vec_141f070a0.m_Size = 0; g_Vec_141f070a0.m_Memory.Purge();
    *(u64*)&g_Vec_141f07080.m_Size = 0; g_Vec_141f07080.m_Memory.Purge();
    *(u64*)&g_Vec_141f07060.m_Size = 0; g_Vec_141f07060.m_Memory.Purge();
    *(u64*)&g_Vec_141f07040.m_Size = 0; g_Vec_141f07040.m_Memory.Purge();
    *(u64*)&g_Vec_141f07020.m_Size = 0; g_Vec_141f07020.m_Memory.Purge();
    *(u64*)&g_Vec_141f07000.m_Size = 0; g_Vec_141f07000.m_Memory.Purge();
    *(u64*)&g_Vec_141f06fe0.m_Size = 0; g_Vec_141f06fe0.m_Memory.Purge();
    *(u64*)&g_Vec_141f06fc0.m_Size = 0; g_Vec_141f06fc0.m_Memory.Purge();
}

// @decomp va=0x14030c840 symbol=Obj_Dtor_14030c840 status=matched name=sub_14030c840 subsys=network
void Obj_Dtor_14030c840(Obj30c840_GD* self)
{
    SubDtor_140263650(self->m_Sub487C0);
    self->m_Vec48760.ClearAndPurge();
    self->m_Vec48720.ClearAndPurge();
    self->m_Mem186A8.Purge();
    self->m_pVtable08 = &g_vtable_141344880;
    self->m_pVtable00 = &g_vtable_141344920;
}

} // extern "C"
