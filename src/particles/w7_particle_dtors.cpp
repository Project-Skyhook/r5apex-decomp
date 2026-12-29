// Particle-subsystem game rules and entity scalar deleting destructors.

#include "tier0/platform.h"

struct IMemAllocPD
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocPD* g_pMemAlloc;
extern "C" IMemAllocPD* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);

FORCEINLINE void FreeEntityPD(void* self, u32 flags, size_t sz)
{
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
            operator_delete_sized(self, sz);
        }
    }
}

struct CEntityVecPD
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

// --- CGameRules::vfunc_10 (138B) ---
extern "C" void* g_pVTable_CGameRules_Sub;
extern "C" void* g_pVTable_CGameRules_Base;
extern "C" void CAutoGameSystem_Dtor(void* self);

// Scalar deleting destructor for CGameRules; restores vtables, unregisters, and frees memory (sized delete 0x80A8 if flag 4 set).
// @decomp va=0x140bb3f60 symbol=CGameRules_ScalarDtor status=cleaned name=CGameRules::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameRules_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CGameRules_Sub;
    CAutoGameSystem_Dtor(self);
    *(void**)self = &g_pVTable_CGameRules_Base;
    CAutoGameSystem_Dtor(self);
    FreeEntityPD(self, flags, 0x80a8);
    return self;
}

// --- CNPC_Bullseye::vfunc_1 (266B) ---
extern "C" void* g_pVTable_CNPC_Bullseye;
extern "C" void* g_pVTable_CNPC_Bullseye_Sub1;
extern "C" void* g_pVTable_CNPC_Bullseye_Sub2;
extern "C" CEntityVecPD g_BullseyeList;
extern "C" void UtlVector_Purge_PD(void* vec);
extern "C" void CAI_BaseNPC_Dtor_PD(void* self);
