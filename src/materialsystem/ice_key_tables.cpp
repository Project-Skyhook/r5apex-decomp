// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
extern "C" u32 g_bitTables_167210BC0[4][1024];
extern "C" const u32 g_bitSeed0_14130B680[4];
extern "C" const u32 g_bitSeed1_14130B690[4];
extern "C" const u32 g_bitSeed2_14130B6A0[4];
extern "C" const u32 g_bitSeed3_14130B6B0[4];
extern "C" const u32 g_bitXor0_14130B770[4];
extern "C" const u32 g_bitXor1_14130B780[4];
extern "C" const u32 g_bitXor2_14130B790[4];
extern "C" const u32 g_bitXor3_14130B7A0[4];
extern "C" const u32 g_bitBasis_14130D7B0[32];
extern "C" u32 IceKey_gf_exp7_140429DE0(u32 a, u32 b);

static FORCEINLINE u32 BitExpand_429F00(u32 bits)
{
    unsigned outBits;
    _addcarry_u32(0, 0, 0, &outBits);
    u32 out = outBits;
    const u32* p = g_bitBasis_14130D7B0;
    while (bits)
    {
        if (bits & 1)
            out |= *p;
        ++p;
        bits >>= 1;
    }
    return out;
}

// @decomp va=0x140429f00 symbol=BitExpand_InitTables_140429F00 status=cleaned name=IceKey_InitTables subsys=rendering
extern "C" DECOMP_NOINLINE void BitExpand_InitTables_140429F00()
{
    for (s32 i = 0; i < 1024; ++i)
    {
        u32 hi = static_cast<u8>(static_cast<s32>(i) >> 1);
        s32 slot = ((static_cast<s32>(i) >> 8) & 2) | (i & 1);
        g_bitTables_167210BC0[0][i] = BitExpand_429F00(IceKey_gf_exp7_140429DE0(g_bitXor0_14130B770[slot] ^ hi, g_bitSeed0_14130B680[slot]) << 24);
        g_bitTables_167210BC0[1][i] = BitExpand_429F00(IceKey_gf_exp7_140429DE0(g_bitXor1_14130B780[slot] ^ hi, g_bitSeed1_14130B690[slot]) << 16);
        g_bitTables_167210BC0[2][i] = BitExpand_429F00(IceKey_gf_exp7_140429DE0(g_bitXor2_14130B790[slot] ^ hi, g_bitSeed2_14130B6A0[slot]) << 8);
        g_bitTables_167210BC0[3][i] = BitExpand_429F00(IceKey_gf_exp7_140429DE0(g_bitXor3_14130B7A0[slot] ^ hi, g_bitSeed3_14130B6B0[slot]));
    }
}
