// Server-side tiny integer, entity-list, and hierarchy helpers.

#include "tier0/platform.h"

struct CEntInfo_ST3
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_ST3 g_EntList_ST3[];

static FORCEINLINE void* Resolve_ST3(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_ST3* info = &g_EntList_ST3[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

struct PtrVec_d38060
{
    u8 pad00[0x08];
    void** m_pBase;  // +0x08
    u8 pad10[0x10];
    s32 m_nCount;    // +0x20
};

struct StringTable_d6b5d0
{
    u8 pad00[0x58];
    const char* m_pDefault; // +0x58
    u8 pad60[0x18];
    u8* m_pTable;           // +0x78
};

struct TableEntry_d6b5d0
{
    u8 pad00[0x68];
    const char* m_pPrimary;   // +0x68
    u8 pad70[0x08];
    const char* m_pSecondary; // +0x78
};

extern "C" StringTable_d6b5d0* g_pGlobals_d6b5d0;
extern "C" const char g_Empty_d6b5d0[];
extern "C" const char g_Invalid_d6b5d0[];

struct HierNode_ST3
{
    u8 pad00[0x5b4];
    u32 m_Flags;            // +0x5b4
    u8 pad5b8[0x558];
    HierNode_ST3* m_pPrev;  // +0xb10
    HierNode_ST3* m_pNext;  // +0xb18
    HierNode_ST3* m_pAlt;   // +0xb20
};

// @decomp va=0x140caddc0 symbol=Hier_SelectC_caddc0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE HierNode_ST3* Hier_SelectC_caddc0(const u8* ctx, HierNode_ST3* node)
{
    if (ctx[0x66d0])
        return node;
    HierNode_ST3* first = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!first || (first->m_Flags & 1))
        return node;
    HierNode_ST3* second = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!second)
        return nullptr;
    return (second->m_Flags & 1) ? nullptr : second;
}
