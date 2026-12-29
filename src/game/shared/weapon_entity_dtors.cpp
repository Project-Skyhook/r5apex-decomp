// Shared weapon/combat entity scalar deleting destructors and linked-list unlink helper.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void C_BaseEntity_Dtor(void* self);
extern "C" void MarvinSubObj_Dtor(void* p);
extern "C" void MarvinTail_Dtor(void* p);
extern "C" void CNPCBase_Dtor(void* p);

FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

FORCEINLINE void FreeEntityMemory(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc()->Free(self);
        else
            operator_delete_sized(self, sz);
    }
}

template <typename T>
struct CUtlVector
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
};

extern "C" void* g_pVTable_Marvin_A0;
extern "C" void* g_pVTable_Marvin_A1;
extern "C" void* g_pVTable_Marvin_B0;
extern "C" void* g_pVTable_Marvin_B1;
extern "C" void* g_pVTable_Marvin_C0;
extern "C" void* g_pVTable_Marvin_C1;

// Scalar deleting destructor for CNPC_Marvin (0x6A50 bytes): tears down three
// embedded sub-objects, tail state, and base NPC class.
// @decomp va=0x14102d050 symbol=CNPC_Marvin_ScalarDtor status=cleaned name=CNPC_Marvin::ScalarDeletingDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Marvin_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* subA = p + 0x6a00;
    *(void**)(subA + 0x00) = &g_pVTable_Marvin_A0;
    *(void**)(subA + 0x10) = &g_pVTable_Marvin_A1;
    MarvinSubObj_Dtor(subA);
    u8* subB = p + 0x69b0;
    *(void**)(subB + 0x00) = &g_pVTable_Marvin_B0;
    *(void**)(subB + 0x10) = &g_pVTable_Marvin_B1;
    MarvinSubObj_Dtor(subB);
    u8* subC = p + 0x6878;
    *(void**)(subC + 0x00) = &g_pVTable_Marvin_C0;
    *(void**)(subC + 0x10) = &g_pVTable_Marvin_C1;
    MarvinSubObj_Dtor(subC);
    MarvinTail_Dtor(p + 0x6790);
    CNPCBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x6a50);
    return self;
}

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
extern "C" CUtlVector<void*> g_ClientZiplineList;

// Scalar deleting destructor for C_Zipline (0x1040 bytes): removes itself from the
// global client zipline list, cleans up its sub-object, and destroys C_BaseEntity.
// @decomp va=0x140a0e8e0 symbol=C_Zipline_ScalarDtor status=cleaned name=C_Zipline::ScalarDeletingDtor subsys=weapons_and_combat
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
    C_BaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0x1040);
    return self;
}

struct CEntityPtrVec
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_Size;             // +0x18

    FORCEINLINE void FindAndFastRemove(void* elem)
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
};

extern "C" void* g_pVTable_CMissile;
extern "C" CEntityPtrVec g_MissileList;
extern "C" void CMissile_BaseDtor(void* self);

// Scalar deleting destructor for CMissile (0x2560 bytes): unregisters from g_MissileList.
// @decomp va=0x140fc82e0 symbol=CMissile_ScalarDtor status=cleaned name=CMissile::ScalarDeletingDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CMissile_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CMissile;
    g_MissileList.FindAndFastRemove(self);
    CMissile_BaseDtor(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            operator_delete_sized(self, 0x2560);
        }
    }
    return self;
}

extern "C" void* g_pVTable_CTitanSoul;
extern "C" CEntityPtrVec g_TitanSoulList;
extern "C" void CTitanSoul_BaseDtor(void* self);

// Scalar deleting destructor for CTitanSoul (0xD10 bytes): unregisters from g_TitanSoulList.
// @decomp va=0x141035ce0 symbol=CTitanSoul_ScalarDtor status=cleaned name=CTitanSoul::ScalarDeletingDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTitanSoul_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CTitanSoul;
    g_TitanSoulList.FindAndFastRemove(self);
    CTitanSoul_BaseDtor(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            operator_delete_sized(self, 0xd10);
        }
    }
    return self;
}

// @decomp va=0x140aa66a0 symbol=WeaponListNode_UnlinkAndClear status=cleaned name=WeaponListNode::UnlinkAndClear subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(u8* self)
{
    u8* parent = *reinterpret_cast<u8**>(self + 0x00);
    u8* next = *reinterpret_cast<u8**>(self + 0xc0);
    if (*reinterpret_cast<u8**>(parent + 0x38) == self)
    {
        *reinterpret_cast<u8**>(parent + 0x38) = next;
        u8* n2 = *reinterpret_cast<u8**>(self + 0xc0);
        if (n2)
            *reinterpret_cast<u8**>(n2 + 0x28) = nullptr;
    }
    else
    {
        u8* prev = *reinterpret_cast<u8**>(self + 0x28);
        *reinterpret_cast<u8**>(prev + 0xc0) = next;
        u8* n2 = *reinterpret_cast<u8**>(self + 0xc0);
        if (n2)
            *reinterpret_cast<u8**>(n2 + 0x28) = *reinterpret_cast<u8**>(self + 0x28);
    }
    u8* p2 = *reinterpret_cast<u8**>(self + 0x00);
    *reinterpret_cast<u8**>(self + 0xc0) = nullptr;
    *reinterpret_cast<u8**>(self + 0x28) = nullptr;
    (*reinterpret_cast<s32*>(p2 + 0x40))--;
    *reinterpret_cast<u32*>(self + 0x40) |= 4u;
    *reinterpret_cast<u64*>(self + 0x38) = 0;
    *reinterpret_cast<u64*>(self + 0x1b4) = 0;
    *reinterpret_cast<u32*>(self + 0x1b0) = 0;
    *reinterpret_cast<u64*>(self + 0x1c4) = 0;
    *reinterpret_cast<u32*>(self + 0x1c0) = 0;
    *reinterpret_cast<u64*>(self + 0x224) = 0;
    *reinterpret_cast<u32*>(self + 0x220) = 0;
    *reinterpret_cast<u64*>(self + 0x234) = 0;
    *reinterpret_cast<u32*>(self + 0x230) = 0;
}
