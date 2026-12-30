#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: collision property world-space surrounding bounds.
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct BaseEnt
{
    u8      pad_00[0x230];
    u32     eflags230;
    u8      pad_234[0x1cc];
    u8      mat400[0x30];
    u8      pad_430[0x20];
    Vector origin450;
};

struct CollProp
{
    u8          pad_00[0x08];
    BaseEnt* ent;
    Vector     mins;
    Vector     maxs;
};
} // namespace

static FORCEINLINE bool IsBit(u32 flags, u32 bit)
{
    return (static_cast<u8>(flags >> bit) & 1u) != 0;
}

extern "C" {
bool __fastcall sub_140b75320(CollProp* prop);
void __fastcall sub_140d00790(BaseEnt* ent);
void __fastcall sub_14042f4c0(void* mat, const Vector* mins, const Vector* maxs, Vector* outA, Vector* outB);
}

// @decomp va=0x140b73520 symbol=CollProp_WorldSpaceSurroundingBounds status=cleaned name=sub_140b73520 subsys=particles
extern "C" DECOMP_NOINLINE void CollProp_WorldSpaceSurroundingBounds(CollProp* self, Vector* outMin, Vector* outMax)
{
    self = reinterpret_cast<CollProp*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(self))));
    const Vector* mins = &self->mins;
    const Vector* maxs = &self->maxs;
    if (sub_140b75320(self))
    {
        BaseEnt* ent = self->ent;
        if (IsBit(ent->eflags230, 11))
            sub_140d00790(ent);
        sub_14042f4c0(ent->mat400, mins, maxs, outMin, outMax);
        return;
    }
    BaseEnt* ent = self->ent;
    if (IsBit(ent->eflags230, 11))
        sub_140d00790(ent);
    float lz = mins->z + ent->origin450.z;
    float lx = ent->origin450.x + mins->x;
    float ly = mins->y + ent->origin450.y;
    outMin->z = lz;
    outMin->x = lx;
    outMin->y = ly;
    float hz = maxs->z + ent->origin450.z;
    float hx = ent->origin450.x + maxs->x;
    float hy = maxs->y + ent->origin450.y;
    outMax->z = hz;
    outMax->x = hx;
    outMax->y = hy;
}
