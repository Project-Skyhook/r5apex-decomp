// Shared weapon/combat entity scalar deleting destructors (CMissile, CTitanSoul).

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
