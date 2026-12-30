// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

namespace Fn14_85B350 {

struct EntInfo {
    u8* m_pEntity; // +0x00
    u32 m_serial;  // +0x08
    u8  pad0C[0x14];
};

struct DataEntry {
    u8  pad0[0x10];
    u8* m_pDesc; // +0x10
};

struct ConVar {
    u8  pad0[0x6C];
    int m_nValue; // +0x6C
};

struct IEnt {
    void** vtbl;
    bool IsPlayer() {
        return ((bool (*)(IEnt*))vtbl[0x4B8 / 8])(this);
    }
    u8* ToPlayer() {
        return ((u8* (*)(IEnt*))vtbl[0x550 / 8])(this);
    }
};

extern "C" {
    extern EntInfo    g_Global_141F33F58[];
    extern DataEntry* g_Global_142327DE8;
    extern ConVar*    g_Global_14232B748;
    extern u32        g_Global_142386118;
}

static __forceinline u8* LookupHandle(u32 h) {
    if (h == ~0u)
        return 0;
    u32 idx = (u16)h;
    if (g_Global_141F33F58[idx].m_serial != (h >> 16))
        return 0;
    return g_Global_141F33F58[idx].m_pEntity;
}

static __forceinline u8* GetWeaponSlot(u8* owner, int i) {
    if ((u32)i >= 9u)
        return 0;
    return LookupHandle(*(u32*)(owner + 0x16B8 + (size_t)i * 4));
}

static __forceinline u8* GetItemSlot(u8* owner, int i) {
    if ((u32)i >= 6u)
        return 0;
    return LookupHandle(*(u32*)(owner + 0x16DC + (size_t)i * 4));
}

static DECOMP_NOINLINE int V_stricmp_140466D30(const void* a, const void* b) {
    const u8* s1 = (const u8*)a;
    const u8* s2 = (const u8*)b;
    for (;;) {
        int c1 = *s1++;
        int c2 = *s2++;
        if (c1 != c2) {
            if (!c2)
                return c1 - c2;
            if (c1 >= 'A' && c1 <= 'Z')
                c1 += 0x20;
            if (c2 >= 'A' && c2 <= 'Z')
                c2 += 0x20;
            if (c1 != c2)
                return c1 - c2;
        } else if (!c1) {
            return 0;
        }
    }
}

static __forceinline u8* FindDupByName(u8* owner, const char* name) {
    for (int i = 0; i < 9; ++i) {
        u8* w = GetWeaponSlot(owner, i);
        if (w && V_stricmp_140466D30(w + 0x16C0, name) == 0)
            return w;
    }
    for (int i = 0; i < 6; ++i) {
        u8* w = GetItemSlot(owner, i);
        if (w && V_stricmp_140466D30(w + 0x16C0, name) == 0)
            return w;
    }
    return 0;
}

} // namespace Fn14_85B350

using namespace Fn14_85B350;

// Checks whether an item or weapon entity can be equipped on a target owner entity.
// @decomp va=0x14085b350 symbol=Func_14085B350 status=cleaned name=CanEquipItem subsys=client_entities
extern "C" DECOMP_NOINLINE bool Func_14085B350(u8* pItem, u8* pOwner)
{
    if (!(*(u64*)(pOwner + 0x9E8) & *(u64*)(pItem + 0x9E8)))
        return false;
    if (*(u32*)(pItem + 0x43C) != ~0u)
        return false;
    if (pOwner[0x2C7C] != 0)
        return false;

    u8* active = LookupHandle(*(u32*)(pOwner + 0x16F4));
    if (active && (*(u32*)(pItem + 0x27E0) - 1) > 4u) {
        u32 activeCat = *(u32*)(active + 0x27E0);
        if ((activeCat - 1) <= 4u && activeCat != 3)
            return false;

        u16 idxA = *(u16*)(active + 0x29D8);
        if (*(u32*)(g_Global_142327DE8[idxA].m_pDesc + 0x264) == 2) {
            u16 idxI = *(u16*)(pItem + 0x29D8);
            if (*(u32*)(g_Global_142327DE8[idxI].m_pDesc + 0x264) != 2)
                return false;
        }

        if (V_stricmp_140466D30(active + 0x16C0, pItem + 0x16C0) == 0) {
            if (*(u32*)(active + 0x168C) == *(u32*)(pItem + 0x168C))
                return false;
        }
    } else {
        int slot = *(int*)(pItem + 0x1A30);
        if ((u32)slot < 6u) {
            u8* existing = LookupHandle(*(u32*)(pOwner + (size_t)slot * 4 + 0x16DC));
            if (existing) {
                if (V_stricmp_140466D30(pItem + 0x16C0, existing + 0x16C0) == 0)
                    return false;
            }
        }
    }

    if (g_Global_14232B748->m_nValue == 0) {
        u8* dup = FindDupByName(pOwner, (const char*)(pItem + 0x16C0));
        if (dup && *(u32*)(dup + 0x168C) == *(u32*)(pItem + 0x168C))
            return false;
    }

    IEnt* ownerEnt = (IEnt*)pOwner;
    if (!ownerEnt->IsPlayer())
        return (pItem[0x58] & 1) == 0;

    u8* player = ownerEnt->ToPlayer();
    u8* info = *(u8**)(pItem + 0x16B8);
    const char* s1 = (const char*)(info + 0x6E4 + *(u16*)(info + 0x25A));
    const char* s2 = *(const char**)(*(u8**)(player + 0x2240) + g_Global_142386118);
    if (strcmp(s1, s2) != 0)
        return false;
    return (pItem[0x58] & 1) == 0;
}
