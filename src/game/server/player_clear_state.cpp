// @decomp-flags /fp:precise
// Source Engine particles: CNetworkVar / edict-dirty entity setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x64];
    u8*   m_pEdicts;
};

struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 value;
};

template<size_t Offset>
struct CNetBoolField
{
    u8 m_val;
    FORCEINLINE void Set(u8 v)
    {
        if (m_val != v)
        {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                **reinterpret_cast<void***>(outer))(outer, this);
            m_val = v;
        }
    }
};
} // namespace

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
extern ConVarInt*  g_pConVar_1423729b8;
}

static FORCEINLINE void MarkEdictDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        _InterlockedOr16(&flags[idx], 0x200);
    }
}

// @decomp va=0x140ba8250 symbol=Comp_ClearState_140BA8250 status=cleaned name=sub_140ba8250 subsys=particles
extern "C" DECOMP_NOINLINE void Comp_ClearState_140BA8250(u8* self)
{
    u8* ent = *reinterpret_cast<u8**>(self + 0x08);
    if (ent[0x67c5] != 0)
    {
        MarkEdictDirty(ent);
        ent[0x67c5] = 0;
        const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(ent));
        ent = reinterpret_cast<u8*>(_mm_cvtsi128_si64(address));
        if (ent[0x6386] != 0)
        {
            ent[0x6386] = 0;
            ent[0x638f] = 1;
        }
        if (g_pConVar_1423729b8->value != 0)
        {
            u8* ent2 = *reinterpret_cast<u8**>(self + 0x08);
            reinterpret_cast<CNetBoolField<0x5aa8 - 0x5a90>*>(ent2 + 0x5aa8)->Set(0);
        }
    }
}
