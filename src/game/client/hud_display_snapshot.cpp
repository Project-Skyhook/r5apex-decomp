// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct DisplayState
{
    u8 reserved[0x3b4c];
    int fields[36];
};
struct DisplaySnapshot
{
    u8 reserved[0x48];
    int fields[36];
};
}

// @decomp va=0x140966820 symbol=CopyDisplayFields_140966820 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CopyDisplayFields_140966820(const DisplayState* state, DisplaySnapshot* snapshot)
{
    for (size_t i = 0; i < 2; ++i)
    {
        snapshot->fields[i * 18 + 0] = state->fields[i * 18 + 0];
        snapshot->fields[i * 18 + 1] = state->fields[i * 18 + 1];
        snapshot->fields[i * 18 + 2] = state->fields[i * 18 + 2];
        snapshot->fields[i * 18 + 3] = state->fields[i * 18 + 3];
        snapshot->fields[i * 18 + 4] = state->fields[i * 18 + 4];
        snapshot->fields[i * 18 + 5] = state->fields[i * 18 + 5];
        snapshot->fields[i * 18 + 6] = state->fields[i * 18 + 6];
        snapshot->fields[i * 18 + 7] = state->fields[i * 18 + 7];
        snapshot->fields[i * 18 + 8] = state->fields[i * 18 + 8];
        snapshot->fields[i * 18 + 9] = state->fields[i * 18 + 9];
        snapshot->fields[i * 18 + 10] = state->fields[i * 18 + 10];
        snapshot->fields[i * 18 + 11] = state->fields[i * 18 + 11];
        snapshot->fields[i * 18 + 12] = state->fields[i * 18 + 12];
        snapshot->fields[i * 18 + 13] = state->fields[i * 18 + 13];
        snapshot->fields[i * 18 + 14] = state->fields[i * 18 + 14];
        snapshot->fields[i * 18 + 15] = state->fields[i * 18 + 15];
        snapshot->fields[i * 18 + 16] = state->fields[i * 18 + 16];
        snapshot->fields[i * 18 + 17] = state->fields[i * 18 + 17];
    }
}
