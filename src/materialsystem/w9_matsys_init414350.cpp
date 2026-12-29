// @decomp-flags /GA
#include "tier0/platform.h"

namespace W9Matsys5
{
struct ConVar
{
    u8  pad00[0x6c];
    s32 m_nValue;
};

struct TexEntry
{
    u8    pad00[0x58];
};

struct TexSlot
{
    u8    pad00[0x58];
    void* pad58;
    void* ptr60;
};

extern "C" s32 g_Flag1_14D403230;
extern "C" s32 g_Flag2_14D403234;
extern "C" ConVar* g_pConVar1_141883820;
extern "C" ConVar* g_pConVar2_141880B80;
extern "C" void** g_TexPagesPtr_167200638;
extern "C" void* g_TexPages_167200640[0x410];
extern "C" void* g_PageAlias1_14D3FC1A0;
extern "C" void* g_PageAlias2_14D3FC1A8;
extern "C" s16 g_TexBase_141322F70;
extern "C" void* g_InitNames_14130AC70[0x2a];

extern "C" void* AllocPage_140413050(size_t idx);
extern "C" void AllocTex_140412D40(u16* outHandles, s32 count);
}
using namespace W9Matsys5;

// Allocates the 0x410-entry texture page table, caches ConVar settings, and reserves 42 built-in texture slots.
// @decomp va=0x140414350 symbol=InitTexPages_140414350 status=cleaned name=InitTexturePages subsys=rendering
extern "C" DECOMP_NOINLINE void InitTexPages_140414350()
{
    if (!g_Flag1_14D403230)
    {
        g_Flag1_14D403230 = g_pConVar1_141883820->m_nValue;
        g_Flag2_14D403234 = (g_pConVar2_141880B80->m_nValue != 0);
    }

    for (size_t i = 0; i < 0x410; ++i)
        g_TexPages_167200640[i] = AllocPage_140413050(i);

    if (!g_TexPages_167200640[1])
        g_TexPages_167200640[1] = AllocPage_140413050(1);
    g_PageAlias1_14D3FC1A0 = g_TexPages_167200640[1];

    if (!g_TexPages_167200640[1])
        g_TexPages_167200640[1] = AllocPage_140413050(1);
    g_PageAlias2_14D3FC1A8 = g_TexPages_167200640[1];

    u16 handles[0x2a];
    AllocTex_140412D40(handles, 0x2a);
    s32 base = g_TexBase_141322F70;
    for (s32 i = 0; i < 0x2a; ++i)
    {
        u32 idx = (u32)((s32)(s16)handles[i] - base);
        *(void**)((u8*)g_TexPagesPtr_167200638[idx >> 7] + (size_t)(idx & 0x7f) * 0x58 + 0x60) = g_InitNames_14130AC70[i];
    }
}
