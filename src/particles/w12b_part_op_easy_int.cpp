// Side A particles: exact-matched small non-FP leaf methods and helpers.

#include "tier0/platform.h"
#include <intrin.h>

extern "C" {
struct EntDirtyMgrW12B
{
    u8 pad[0x78];
    u8* m_pSlots;
};
extern EntDirtyMgrW12B* g_pEntDirtyMgrW12B;

struct GlobalStateW12B
{
    u8 pad[0x18e2];
    u8 m_bFlag;
    u8 pad2[0x52d];
};
extern GlobalStateW12B* g_pGlobalStateW12B;

void EntityClearFlagW12B(void* pEnt, u32 nFlag);
}

static __forceinline void MarkEntityDirtyW12B(void* pEnt)
{
    s16 idx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pEnt) + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(g_pEntDirtyMgrW12B->m_pSlots + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<volatile short*>(pFlags), 0x200);
    }
}

// @decomp va=0x140b5a100 symbol=Ent_SetFlagBit11W12B status=cleaned name=Entity::SetFlagBit11 subsys=particles
extern "C" void Ent_SetFlagBit11W12B(u8* pEnt, bool bClear)
{
    if (bClear)
    {
        u32 nOld = *reinterpret_cast<u32*>(pEnt + 0xc8);
        if (nOld & 0x800u)
        {
            u32 nNew = nOld & ~0x800u;
            if (nOld != nNew)
            {
                MarkEntityDirtyW12B(pEnt);
                *reinterpret_cast<u32*>(pEnt + 0xc8) = nNew;
            }
        }
        return;
    }
    EntityClearFlagW12B(pEnt, 0x800u);
}

// @decomp va=0x140b3d900 symbol=Ent_CheckGlobalFlagW12B status=cleaned name=Entity::CheckGlobalFlag subsys=particles
extern "C" bool Ent_CheckGlobalFlagW12B(u8* pSelf)
{
    s32 nIdx = *reinterpret_cast<s32*>(pSelf + 0x5b40);
    return g_pGlobalStateW12B[nIdx].m_bFlag != 0 && (*reinterpret_cast<u32*>(pSelf + 0x64a8) & 0x800u) != 0;
}

// @decomp va=0x140b35470 symbol=AttrHash_LookupW12B status=cleaned name=AttrHash::Lookup subsys=particles
extern "C" void* AttrHash_LookupW12B(u8* pTable, u32 nKey)
{
    u8* pBuckets = *reinterpret_cast<u8**>(pTable + 0x4208);
    u32 nIdx = (((nKey + 1u) * 0x9e3779b9u) / 62617u) & 0x3fffu;
    return pBuckets + static_cast<size_t>(nIdx) * 0x10;
}
