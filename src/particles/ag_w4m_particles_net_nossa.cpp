// @decomp-flags /fp:precise /d2SSAOptimizer-
// Particle entity networked field setter.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4mParticlesNetNossa
{
struct EntityList
{
    u8 reserved[0x78];
    s16* flags;
};
} // namespace AgW4mParticlesNetNossa

extern "C" AgW4mParticlesNetNossa::EntityList* g_pEntityList_14D4EC368;

// @decomp va=0x140b5e8c0 symbol=Net_SetField3A4_140B5E8C0 status=cleaned name=Net_SetField3A4 subsys=particles
extern "C" DECOMP_NOINLINE void Net_SetField3A4_140B5E8C0(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x3a4) == value)
        return;
    int index = *reinterpret_cast<const u16*>(entity + 0x58);
    if ((s16)index != -1)
        _InterlockedOr16(g_pEntityList_14D4EC368->flags + (s16)index + 32, 0x200);
    *reinterpret_cast<u32*>(entity + 0x3a4) = value;
}
