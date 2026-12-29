// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Client entity factory functions (LTCG).
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW3cFactories
{
struct IMemAlloc
{
    virtual void  Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

struct StrDict
{
    u8     m_pad00[0x08];
    void** m_pEntries;
    u16    m_wMaxCount;
    u8     m_pad12[0x14];
    u16    m_wHighWater;
};

struct FactObj6cf
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x518 - 0x30];
    void*  m_pSym518;
    u8     m_pad520[0xA40 - 0x520];
};
} // namespace AgW3cFactories

using namespace AgW3cFactories;

extern "C"
{
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern StrDict    g_SymTable_1647ccf48;

extern void* g_vtbl_6cf0_1413f8260;
extern void* g_vtbl_6cf1_1413fb490;
extern void* g_vtbl_6cf2_1413ee4a8;
extern void* g_vtbl_6cf3_1413fc270;
extern void* g_vtbl_6cf4_1413fd490;

extern IMemAlloc* InitMemAlloc_140462930();
extern void       MemSet_14119FFD0(void* dst, s32 val, size_t n);
extern void       Hardpoint_Ctor_1406CF960(void* self);
extern u16        SymFind_140480FF0(StrDict* dict, const char** name);
extern u16*       SymGetKey_140481D30(StrDict* dict, u16 idx);
extern void*      SymInsert_14047BDA0(StrDict* dict, const char* name);
}

namespace AgW3cFactories
{
static FORCEINLINE void* MemAllocZero(size_t size)
{
    IMemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    void* mem = alloc->Alloc(size);
    MemSet_14119FFD0(mem, 0, size);
    return mem;
}

template <typename T>
static FORCEINLINE void* ReturnAdjusted(T* p, void* result)
{
    if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))))
        return nullptr;
    return result;
}
} // namespace AgW3cFactories

// @decomp va=0x1406cfd30 symbol=CreateHardpointFrontier_1406CFD30 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateHardpointFrontier_1406CFD30(s32 entnum, s32 serialNum)
{
    FactObj6cf* p = static_cast<FactObj6cf*>(MemAllocZero(0xA40));
    if (p)
    {
        Hardpoint_Ctor_1406CF960(p);
        void* res = &p->vtbl18;
        p->vtbl00 = &g_vtbl_6cf0_1413f8260;
        p->vtbl10 = &g_vtbl_6cf1_1413fb490;
        *static_cast<void**>(res) = &g_vtbl_6cf2_1413ee4a8;
        p->vtbl20 = &g_vtbl_6cf3_1413fc270;
        p->vtbl28 = &g_vtbl_6cf4_1413fd490;
        const char* key = "info_hardpoint_frontier";
        u16 idx = SymFind_140480FF0(&g_SymTable_1647ccf48, &key);
        void* sym;
        if (idx < g_SymTable_1647ccf48.m_wMaxCount && idx <= g_SymTable_1647ccf48.m_wHighWater &&
            *SymGetKey_140481D30(&g_SymTable_1647ccf48, idx) != idx &&
            (sym = g_SymTable_1647ccf48.m_pEntries[idx * 2 + 1]) != nullptr)
        {
            p->m_pSym518 = sym;
        }
        else
        {
            p->m_pSym518 = SymInsert_14047BDA0(&g_SymTable_1647ccf48, "info_hardpoint_frontier");
        }
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}
