// @decomp-ltcg
#include "tier1/utlvector.h"

namespace
{
struct PlacementEntity { u8 base[8]; unsigned m_hEnt; };
extern "C" CUtlVector<u32> g_PlacementHelpers_1423A4C60;
extern "C" void PlacementPre_140CF7B80(void*);
extern "C" int32_t PlacementFind_140C7C040(void*, uint32_t*);
extern "C" void MemMove_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140f81370 size=133 symbol=CInfoPlacementHelper_vfunc_134_140F81370 status=cleaned name=CInfoPlacementHelper::vfunc_134 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CInfoPlacementHelper_vfunc_134_140F81370(PlacementEntity* self)
{
    PlacementPre_140CF7B80(self);
    uint32_t h = self ? self->m_hEnt : 0xFFFFFFFFu;
    int32_t idx = PlacementFind_140C7C040(&g_PlacementHelpers_1423A4C60, &h);
    if (idx != -1)
    {
        s64 rem = g_PlacementHelpers_1423A4C60.m_Size - idx - 1;
        if (rem > 0)
            MemMove_14119E100(&g_PlacementHelpers_1423A4C60.m_Memory.m_pMemory[idx],
                &g_PlacementHelpers_1423A4C60.m_Memory.m_pMemory[idx + 1], rem * sizeof(uint32_t));
        --g_PlacementHelpers_1423A4C60.m_Size;
    }
}
