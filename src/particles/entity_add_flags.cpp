#include "tier1/utlvector.h"
#include <intrin.h>

namespace
{
struct DirtyFlagTable
{
    u8  pad_00[0x40];
    u16 flags[1];
};

struct GlobalVars
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty; // +0x78
};

struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 value;
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" ConVarInt* g_CvarFlags_142364c08;
extern "C" CUtlVector<u16> g_EntIdxVec_165c56230;

static FORCEINLINE void MarkDirty(s16 idx)
{
    if (idx != -1)
    {
        DirtyFlagTable* dt = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(reinterpret_cast<short*>(&dt->flags[idx]), 0x200);
    }
}
}

extern "C" void UtlMem2_Grow(CUtlMemory<u16>* memory, s64 count);
extern "C" void EntDB1_AdvanceRing8(u8* entity);
extern "C" void Ent_OnFlag20_140d649b0(u8* entity);

static FORCEINLINE void QueueEffectIndex(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 8);
    u16 idx = (h != 0xffffffffu) ? static_cast<u16>(h) : 0xffffu;
    CUtlVector<u16>& list = g_EntIdxVec_165c56230;
    const int pos = list.Count();
    s64 grow = pos + 1 - list.m_Memory.NumAllocated();
    if (grow > 0)
        UtlMem2_Grow(&list.m_Memory, grow);
    ++list.m_Size;
    list[pos] = idx;
}

// @decomp va=0x140b59db0 symbol=Ent_AddFlagsC8_140B59DB0 status=cleaned name=sub_140b59db0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_AddFlagsC8_140B59DB0(u8* self, u32 flags)
{
    u32 cur = *reinterpret_cast<u32*>(self + 0xc8);
    if ((cur & flags) == flags && g_CvarFlags_142364c08->value != 0)
        return;
    u32 next = cur | flags;
    if (cur != next)
    {
        MarkDirty(*reinterpret_cast<s16*>(self + 0x58));
        *reinterpret_cast<u32*>(self + 0xc8) = next;
    }
    u32 bit8 = flags & 8;
    if (bit8)
    {
        QueueEffectIndex(self);
    }
    const bool isPlayer = reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(self))[0x2e8 / 8])(self);
    u8* player = isPlayer ? self : nullptr;
    if (bit8 && player)
        EntDB1_AdvanceRing8(player);
    if (flags & 0x20)
    {
        s16 di = *reinterpret_cast<s16*>(self + 0x58);
        _InterlockedOr16(reinterpret_cast<short*>(&g_pGlobals_14d4ec368->dirty->flags[di]), 0x40);
        Ent_OnFlag20_140d649b0(self);
    }
}

// @decomp va=0x140b59cd0 symbol=Ent_SetEffects_140B59CD0 status=cleaned name=sub_140b59cd0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_SetEffects_140B59CD0(u8* self, u32 effects)
{
    if (effects == *reinterpret_cast<u32*>(self + 0xc8))
        return;
    _ReadWriteBarrier();
    MarkDirty(*reinterpret_cast<s16*>(self + 0x58));
    *reinterpret_cast<u32*>(self + 0xc8) = effects;
    if (effects & 8)
    {
        QueueEffectIndex(self);
        const bool isPlayer = reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(self))[0x2e8 / 8])(self);
        if (isPlayer)
            EntDB1_AdvanceRing8(self);
    }
}
