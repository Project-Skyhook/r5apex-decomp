// @decomp-flags /d2Loop1
#include "tier0/platform.h"

namespace
{
struct ModVector
{
    u16 items[40];
    s64 count;
};

struct ModOwner
{
    u8 pad00[0x1298];
    ModVector mods;
};
} // namespace

extern "C" u16 g_ModTable_142371A50[];
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE s64 FindModifier(const ModVector* vec, s64 count, s32 id)
{
    for (s64 i = 0; i < count; ++i)
    {
        if (vec->items[i] == g_ModTable_142371A50[id])
            return i;
    }
    return -1;
}

// @decomp va=0x140bd97e0 symbol=ParticleEnt_RemoveModifier_140BD97E0 status=cleaned name=sub_140bd97e0 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleEnt_RemoveModifier_140BD97E0(ModOwner* self, s32 id)
{
    ModVector* vec = &self->mods;
    s64 count = vec->count;
    s64 i = FindModifier(vec, count, id);
    if (i == -1)
        return;

    s64 rem = count - i - 1;
    if (rem > 0)
    {
        MoveBytes_14119E100(&vec->items[i], &vec->items[i + 1], static_cast<size_t>(rem) * sizeof(u16));
        count = vec->count;
    }
    vec->count = count - 1;
}
