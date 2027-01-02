#include "tier0/platform.h"
extern "C" u8 g_FlagGlobal_142348AA1;

// @decomp va=0x140b10780 symbol=Particle_HasActiveChild status=cleaned name=sub_140b10780 subsys=particles
extern "C" DECOMP_NOINLINE bool Particle_HasActiveChild(u8* self)
{
    u8* child = *reinterpret_cast<u8**>(self + 0xb8);
    if (!child)
        return false;
    return (g_FlagGlobal_142348AA1 && child[0]) || *reinterpret_cast<s32*>(child + 0x28) >= 0;
}
