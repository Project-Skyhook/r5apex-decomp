#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <stddef.h>

namespace
{
extern "C" void* ClearMemory_14119FFD0(void*, int, size_t);
extern "C" void InitBaseEntity_1405DD250(void*);

struct SymTable
{
    void* comparator;
    void** m_pEntries;
    u16 m_wMaxCount;
    u8 pad12[0x26 - 0x12];
    u16 m_wHighWater;
};
static_assert(offsetof(SymTable, m_pEntries) == 0x08, "Symbol entries");
static_assert(offsetof(SymTable, m_wMaxCount) == 0x10, "Symbol capacity");
static_assert(offsetof(SymTable, m_wHighWater) == 0x26, "Last allocated symbol");

extern "C" SymTable g_Symbols_1647CCF48;
extern "C" u16 FindSymbol_140480FF0(SymTable*, const char**);
extern "C" u16* SymbolLinks_140481D30(SymTable*, u16);
extern "C" void* AddSymbol_14047BDA0(SymTable*, const char*);

extern "C" u8 g_Methods_1413E0390[];
extern "C" u8 g_Methods_1413D6A80[];
extern "C" u8 g_Methods_1413E4F90[];
extern "C" u8 g_Methods_1413DA3C0[];
extern "C" u8 g_Methods_1413D6250[];

struct Turret
{
    void** vtbl00;
    u8 pad08[8];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad30[0x518 - 0x30];
    void* m_pSym518;
    u8 pad520[0xa27 - 0x520];
    u8 m_flagA27;
    u8 padA28[0x1a50 - 0xa28];
    s64 m_handle1a50;
    s32 m_state1a58;
};

static FORCEINLINE void* MemAllocZero(size_t sz)
{
    void* p = MemAlloc_Get()->AllocImpl(sz);
    ClearMemory_14119FFD0(p, 0, sz);
    return p;
}

static FORCEINLINE void* ReturnAdjusted(Turret* p, void* res)
{
    if (!PointerOps::ThroughSimd(p))
        return nullptr;
    return res;
}
}

// @decomp va=0x14063fc70 symbol=CreateTurret_14063FC70 status=cleaned name=CreateTurret subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateTurret_14063FC70(s32 entnum, s32 serialNum)
{
    Turret* p = static_cast<Turret*>(MemAllocZero(0x1a80));
    if (p)
    {
        InitBaseEntity_1405DD250(p);
        void* res = &p->vtbl18;
        p->vtbl00 = reinterpret_cast<void**>(g_Methods_1413E0390);
        p->vtbl10 = g_Methods_1413D6A80;
        *static_cast<void**>(res) = g_Methods_1413E4F90;
        p->vtbl20 = g_Methods_1413DA3C0;
        p->vtbl28 = g_Methods_1413D6250;
        const char* key = "turret";
        *reinterpret_cast<volatile s64*>(&p->m_handle1a50) = -1;
        u16 idx = FindSymbol_140480FF0(&g_Symbols_1647CCF48, &key);
        void* sym;
        if (idx < g_Symbols_1647CCF48.m_wMaxCount && idx <= g_Symbols_1647CCF48.m_wHighWater &&
            *SymbolLinks_140481D30(&g_Symbols_1647CCF48, idx) != idx &&
            (sym = g_Symbols_1647CCF48.m_pEntries[idx * 2 + 1]) != nullptr)
        {
            p->m_pSym518 = sym;
        }
        else
        {
            p->m_pSym518 = AddSymbol_14047BDA0(&g_Symbols_1647CCF48, "turret");
        }
        p->m_flagA27 = 0;
        p->m_state1a58 = 0;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(PointerOps::ThroughCarry(p)->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}
