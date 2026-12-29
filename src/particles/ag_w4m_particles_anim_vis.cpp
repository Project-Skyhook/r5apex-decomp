// Particle animating entity visibility flag check.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4mAnimVis
{
struct EntInfo48
{
    void* ptr;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");
extern "C" EntInfo48 g_EntList_14241F1A8[];

struct AnimVisEnt
{
    u8 pad00[0x310];
    u32 parent310;
    u8 pad314[0xaa8];
    u32 flagsDBC;
    u8 bDC0;
    u8 padDC1[3];
    u8 bDC4;
};
} // namespace AgW4mAnimVis

using namespace AgW4mAnimVis;

// @decomp va=0x140b46cb0 symbol=CheckAnimVisFlags_140B46CB0 status=cleaned name=sub_140b46cb0 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckAnimVisFlags_140B46CB0(AnimVisEnt* self)
{
    if (!self->bDC0)
        return false;
    if (self->bDC4)
        return false;
    u32 f = self->flagsDBC;
    u32 m = f & 0x408u;
    if (m == 0x408u)
        return true;
    if (m == 0)
        return false;
    u32 h = self->parent310;
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* e = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            return ((f >> 10) & 1u) != 0;
    }
    return ((f >> 3) & 1u) != 0;
}
