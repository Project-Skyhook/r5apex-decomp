// Weapon-side tiny integer and EHANDLE helpers.

#include "tier0/platform.h"

struct CEntInfo_WT2
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x30 - 0x0c];
}; // note: 0x20 stride in client/shared list!

struct CEntInfo20_WT2
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x14];
}; // 0x20

struct CEntInfo30_WT2
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo20_WT2 g_ClientEntList_WT2[];
extern "C" CEntInfo30_WT2 g_ServerEntList_WT2[];

static FORCEINLINE void* Resolve20_WT2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo20_WT2* info = &g_ClientEntList_WT2[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

static FORCEINLINE void* Resolve30_WT2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo30_WT2* info = &g_ServerEntList_WT2[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

// @decomp va=0x140aa66a0 symbol=Node_UnlinkAndClear_aa66a0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Node_UnlinkAndClear_aa66a0(u8* self)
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
