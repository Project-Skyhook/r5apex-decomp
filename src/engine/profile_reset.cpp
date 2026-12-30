// @decomp-ltcg
#include "engine/fixed_memory_large.h"
#include <intrin.h>

static DECOMP_NOINLINE void GrowFixedMemory24_1402A0F60(void*, s64 requested)
{
    if (requested > 0)
        GrowBlocks<24>(&g_storage_16069FC30, requested);
}

namespace
{
extern "C" {
    extern s32 g_nProfCountA_16069BD18;
    extern s32 g_nProfItemCount_16069FB28;
    extern u8* g_pProfItems_16069FB10;
    extern s32 g_nProfCurFrame_14B383384;
    extern u64 g_nProfStatA_16069FC58;
    extern u64 g_nProfStatB_16069FC68;
    extern u64 g_nProfStatC_16069FC80;
    extern __m128 g_ProfDefault16_16069FC70;
    extern const __m128i g_Empty_1415BE0A0;
    extern s32 g_nProfFrame_16705BB20;
    extern void Engine_PurgeBuffer_16069BD00();
    extern void Prof_DestroyItem_14027B450(void* item);
    extern void Engine_PurgeBuffer_16069FB10();
    extern void ClearGlobalStore_14029AD80();
    extern void FreeList_Clear_14029F620();
}
}

// @decomp va=0x14027ccf0 symbol=Prof_ResetAll_14027CCF0 status=cleaned name=Prof_ResetAll subsys=engine_core
extern "C" DECOMP_NOINLINE void Prof_ResetAll_14027CCF0()
{
    g_nProfCountA_16069BD18 = 0;
    Engine_PurgeBuffer_16069BD00();
    for (s32 i = g_nProfItemCount_16069FB28 - 1; i >= 0; --i)
    {
        Prof_DestroyItem_14027B450(g_pProfItems_16069FB10 + (s64)i * 0x90);
    }
    g_nProfItemCount_16069FB28 = 0;
    Engine_PurgeBuffer_16069FB10();
    ClearGlobalStore_14029AD80();
    FreeList_Clear_14029F620();
    s64 delta = (s64)g_nProfCurFrame_14B383384 - g_storage_16069FC30.allocated;
    g_nProfStatA_16069FC58 = 0;
    g_nProfStatB_16069FC68 = 0;
    _mm_store_ps(reinterpret_cast<float*>(&g_ProfDefault16_16069FC70), _mm_castsi128_ps(_mm_load_si128(&g_Empty_1415BE0A0)));
    g_nProfStatC_16069FC80 = 0;
    GrowFixedMemory24_1402A0F60(nullptr, delta);
    g_nProfStatC_16069FC80 = 0;
    ClearGlobalStore_14029AD80();
    FreeList_Clear_14029F620();
    g_storage_16069FC30.grow = 0x80;
    GrowFixedMemory24_1402A0F60(nullptr, 0x80);
    _mm_store_ps(reinterpret_cast<float*>(&g_ProfDefault16_16069FC70), _mm_castsi128_ps(_mm_load_si128(&g_Empty_1415BE0A0)));
    g_nProfStatA_16069FC58 = 0;
    g_nProfStatC_16069FC80 = 0;
    g_nProfFrame_16705BB20 = 0;
}
