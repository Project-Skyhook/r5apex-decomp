#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Globals
{
    u8 reserved[0x78];
    u8* edicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x140c076b0 size=135 symbol=Entity_SetIndexedVec_140C076B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetIndexedVec_140C076B0(u8* self, s32 index, const Vector* vec)
{
    if (u32(index) <= 7)
    {
        Vector* dst = reinterpret_cast<Vector*>(self + 0xb38) + index;
        if (memcmp(dst, vec, sizeof(Vector)))
        {
            s16 edict = *reinterpret_cast<s16*>(self + 0x58);
            if (edict != -1)
                _InterlockedOr16(reinterpret_cast<short*>(gpGlobals_14D4EC368->edicts + 0x40) + edict, 0x200);
            dst->x = vec->x;
            dst->y = vec->y;
            dst->z = vec->z;
        }
    }
    else
        DevWarning_8ddb70("Given index %d is not in range [0,%d).\n", index, 8);
}
