#include "tier0/platform.h"

namespace
{
struct PackedEntity
{
    byte reserved[0x90];
    u32 flags;
};
}

// @decomp va=0x140ce0670 symbol=Entity_GetPackedFlagCount_140CE0670 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_GetPackedFlagCount_140CE0670(void*, const PackedEntity* entity, u8* output, s32* count)
{
    if (!entity || !entity->flags)
        return nullptr;

    *count = ((entity->flags >> 1) & 0x3f) + 1;
    return output;
}
