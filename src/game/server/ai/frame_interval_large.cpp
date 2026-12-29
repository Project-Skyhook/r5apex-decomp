// Server AI frame interval check helper.
#include "tier0/platform.h"

namespace AIFrameCheck
{
struct Config { byte pad[0x6c]; int value; };
extern Config* config_1427C13C8;
extern Config* config_1427BE668;
extern Config* config_1427C2588;
struct Engine { void** methods; };
extern Engine* engine_14D4EC388;
struct NPC
{
    void** methods;
    byte pad[0x5a6c - 8];
    int state;
    byte pad2[0x5ab0 - 0x5a70];
    int activity;
    byte pad3[0x5cd8 - 0x5ab4];
    byte flags;
};
}
using namespace AIFrameCheck;

// @decomp va=0x140ec7c30 symbol=AI_CheckFrameInterval_140EC7C30 status=cleaned name=AI_CheckFrameInterval subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckFrameInterval_140EC7C30(NPC* self, unsigned frame)
{
    using Current = unsigned (*)(Engine*);
    using Test = bool (*)(NPC*);
    if (config_1427C13C8->value && (self->flags & 8) && self->state != 6)
        return true;
    if (reinterpret_cast<Current>(engine_14D4EC388->methods[64])(engine_14D4EC388) - frame <= 8)
        return false;
    if (config_1427BE668->value && config_1427C2588->value)
        return true;
    if (reinterpret_cast<Test>(self->methods[85])(self))
        return true;
    if (self->activity == 20 || self->activity == 11)
        return false;
    return true;
}
