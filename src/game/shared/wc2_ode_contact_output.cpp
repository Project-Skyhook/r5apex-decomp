// Source Engine game/shared: WriteContactNormal and WriteContactPoint helpers.
#include "tier0/platform.h"

struct ContactOutput
{
    f32 position[3];
    u32 pad_0c;
    f32 normal[3];
    u32 pad_1c;
    f32 depth;
};

// @decomp va=0x140a802e0 symbol=WriteContactNormal_140A802E0 status=cleaned name=WriteContactNormal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WriteContactNormal_140A802E0(
    u8** output, const f32* normal, f32 depth, const s32* stride)
{
    auto* contact = reinterpret_cast<volatile ContactOutput*>(*output);
    contact->normal[0] = -normal[0];
    contact->normal[1] = -normal[1];
    contact->normal[2] = -normal[2];
    contact->depth = depth;
    *output += *stride;
}

// @decomp va=0x140a80320 symbol=WriteContactPoint_140A80320 status=cleaned name=WriteContactPoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WriteContactPoint_140A80320(
    u8** output, const f32* position, const f32* normal, f32 depth, const s32* stride)
{
    auto* contact = reinterpret_cast<volatile ContactOutput*>(*output);
    contact->position[0] = position[0];
    contact->position[1] = position[1];
    contact->position[2] = position[2];
    contact->normal[0] = -normal[0];
    contact->normal[1] = -normal[1];
    contact->normal[2] = -normal[2];
    contact->depth = depth;
    *output += *stride;
}
