#include "tier0/memalloc.h"
#include <intrin.h>

namespace ClientNpcFactories
{
struct StrDict
{
    u8     m_pad00[0x08];
    void** m_pEntries;
    u16    m_wMaxCount;
    u8     m_pad12[0x14];
    u16    m_wHighWater;
};

#pragma pack(push, 4)
struct ClientTitan
{
    void** volatile vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x518 - 0x30];
    void*  m_ClassName;
    u8     m_pad520[0xA27 - 0x520];
    volatile u8 m_FlagA27;
    u8     m_padA28[0x1A40 - 0xA28];
    s32    m_n1A40;
    u8     m_pad1A44[0x04];
    void*  m_p1A48;
    u8     m_pad1A50[0x1AAC - 0x1A50];
    u64    m_q1AAC;
    u8     m_pad1AB4[0x1B00 - 0x1AB4];
};
#pragma pack(pop)
} // namespace ClientNpcFactories

using namespace ClientNpcFactories;

extern "C"
{
extern StrDict    g_SymTable_1647ccf48;

extern void* g_vtbl_63e0_1413dd5d8;
extern void* g_vtbl_63e1_1413d3c90;
extern void* g_vtbl_63e2_1413cf150;
extern void* g_vtbl_63e3_1413cd460;
extern void* g_vtbl_63e4_1413d04c0;
extern void* g_vtbl_63esub_1413d6f80;

extern void       MemSet_14119FFD0(void* dst, s32 val, size_t n);
extern void       Npc_Ctor_1405DD250(void* self);
extern u16        SymFind_140480FF0(StrDict* dict, const char** name);
extern u16*       SymGetKey_140481D30(StrDict* dict, u16 idx);
extern void*      SymInsert_14047BDA0(StrDict* dict, const char* name);
}

namespace ClientNpcFactories
{
static FORCEINLINE void* MemAllocZero(size_t size)
{
    void* mem = MemAlloc_Get()->AllocImpl(size);
    MemSet_14119FFD0(mem, 0, size);
    return mem;
}

template <typename T>
static FORCEINLINE void* ReturnAdjusted(T* p, void* result)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &address);
    if (!address)
        return nullptr;
    return result;
}
} // namespace ClientNpcFactories

// @decomp va=0x14063ef70 symbol=CreateNpcTitan_14063EF70 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateNpcTitan_14063EF70(s32 entnum, s32 serialNum)
{
    ClientTitan* p = static_cast<ClientTitan*>(MemAllocZero(0x1B00));
    if (p)
    {
        Npc_Ctor_1405DD250(p);
        void* res = &p->vtbl18;
        p->vtbl00 = &g_vtbl_63e0_1413dd5d8;
        p->vtbl10 = &g_vtbl_63e1_1413d3c90;
        p->vtbl18 = &g_vtbl_63e2_1413cf150;
        p->vtbl20 = &g_vtbl_63e3_1413cd460;
        p->vtbl28 = &g_vtbl_63e4_1413d04c0;
        static_cast<volatile ClientTitan*>(p)->m_n1A40 = -1;
        static_cast<volatile ClientTitan*>(p)->m_p1A48 = &g_vtbl_63esub_1413d6f80;
        static_cast<volatile ClientTitan*>(p)->m_q1AAC = 0xFFFFFFFFFFFFFFFFULL;
        const char* key = "npc_titan";
        u16 idx = SymFind_140480FF0(&g_SymTable_1647ccf48, &key);
        void* sym;
        if (idx < g_SymTable_1647ccf48.m_wMaxCount && idx <= g_SymTable_1647ccf48.m_wHighWater &&
            *SymGetKey_140481D30(&g_SymTable_1647ccf48, idx) != idx &&
            (sym = g_SymTable_1647ccf48.m_pEntries[idx * 2 + 1]) != nullptr)
        {
            p->m_ClassName = sym;
        }
        else
        {
            p->m_ClassName = SymInsert_14047BDA0(&g_SymTable_1647ccf48, "npc_titan");
        }
        p->m_FlagA27 = 0;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}
