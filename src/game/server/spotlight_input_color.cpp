#include "game/server/entity_slot_handle.h"

namespace
{
struct Spotlight
{
    u8 pad[0xb3c];
    ServerHandles::SlotHandle light;
};
struct Input
{
    u8 pad[0x10];
    struct Channels
    {
        unsigned int red : 8;
        unsigned int green : 8;
        unsigned int blue : 8;
        unsigned int alpha : 8;
    } color;
};
extern "C" void SetNetRGB_140B6CC20(void*, int, int, int);
}

// @decomp va=0x140ded9b0 size=93 symbol=Spotlight_InputSetColor_140DED9B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Spotlight_InputSetColor_140DED9B0(Spotlight* self, const Input& input)
{
    auto& light = self->light;
    if (light.index == ~0u || !light.Resolve<false>())
        return;
    auto color = input.color;
    auto entity = light.Resolve<false>();
    SetNetRGB_140B6CC20(entity, color.red, color.green, color.blue);
}
