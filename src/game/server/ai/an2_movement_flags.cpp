// Server AI uses configured movement type.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    byte base[0x5b40];
    int settings;
};
struct Settings
{
    byte pad[0x10dc];
    unsigned type;
    byte reserved[0x1e10 - 0x10e0];
};
}
extern "C" Settings* g_AI_MovementSettings;

// @decomp va=0x140ec1370 symbol=UsesConfiguredMovementType status=cleaned name=UsesConfiguredMovementType subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UsesConfiguredMovementType(NPC* self)
{
    return ((1u << g_AI_MovementSettings[self->settings].type) & 0x18001) != 0;
}
