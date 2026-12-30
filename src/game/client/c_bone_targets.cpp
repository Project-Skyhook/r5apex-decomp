// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo) == 0x20, "EntInfo size");

extern "C" EntInfo g_EntList_141F33F58[];
extern "C" u8* g_pGlobals_14171F448;
extern "C" bool GetBoneTarget_1407694B0(void* ent, u32 bone, bool flag, void* out);

static __forceinline void* EntGetRaw(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntList_141F33F58[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}

struct TargetRec
{
    u8 pad00[0x54];
    u32 flags54;
    u8 pad58[0x04];
    u8 outA5C[0x0C];
    u8 outB68[0x0C];
    u8 pad74[0x74];
    u32 failTimeE8;
    u8 padEC[0x34];
    u32 hEntA120;
    u32 hEntB124;
    u8 pad128[0x20];
    u32 boneA148;
    u32 boneB14C;
};

}

// @decomp va=0x14076d490 symbol=UpdateBoneTargets_76d490 status=cleaned name=UpdateBoneTargets subsys=client_entities
extern "C" DECOMP_NOINLINE bool UpdateBoneTargets_76d490(void* /*unused*/, TargetRec* rec)
{
    u32 flags = rec->flags54;
    if (flags & 1)
    {
        u32 handle;
        _addcarry_u32(0, rec->hEntA120, 0, &handle);
        if (GetBoneTarget_1407694B0(EntGetRaw(handle), rec->boneA148, ((flags >> 10) & 1) != 0, rec->outA5C))
            rec->flags54 |= (1u << 11);
        else if (!(rec->flags54 & (1u << 14)))
            rec->flags54 &= ~1u;
        if (!(rec->flags54 & (1u << 11)))
            return false;
    }
    flags = rec->flags54;
    if (flags & 2)
    {
        if (GetBoneTarget_1407694B0(EntGetRaw(rec->hEntB124), rec->boneB14C, ((flags >> 10) & 1) != 0, rec->outB68))
        {
            rec->flags54 |= (1u << 12);
        }
        else
        {
            if (!(rec->flags54 & (1u << 14)))
            {
                rec->flags54 &= ~2u;
                rec->failTimeE8 = *reinterpret_cast<const u32*>(g_pGlobals_14171F448 + 0x10);
            }
            return false;
        }
    }
    return true;
}
