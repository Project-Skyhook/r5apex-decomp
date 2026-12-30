// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct RenderEntity
{
    byte pad[0xe0];
    byte red;
    byte green;
    byte blue;
};

struct ColorInput
{
    byte pad[0x10];
    float value;
    byte reserved[0x10];
    int type;
};

extern "C" void Entity_SetColorRGB(RenderEntity*, byte red, byte green, byte blue);

static FORCEINLINE int Channel(const ColorInput& input)
{
    float value = input.type == 1 ? input.value : 0.0f;
    return int(value < 0.0f ? 0.0f : value > 255.0f ? 255.0f : value);
}
}

// @decomp va=0x140c32760 size=61 symbol=SetRenderRed_140C32760 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRenderRed_140C32760(RenderEntity* entity, const ColorInput& input)
{
    Entity_SetColorRGB(entity, byte(Channel(input)), entity->green, entity->blue);
}

// @decomp va=0x140c327a0 size=61 symbol=SetRenderGreen_140C327A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRenderGreen_140C327A0(RenderEntity* entity, const ColorInput& input)
{
    Entity_SetColorRGB(entity, entity->red, byte(Channel(input)), entity->blue);
}

// @decomp va=0x140c327e0 size=61 symbol=SetRenderBlue_140C327E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRenderBlue_140C327E0(RenderEntity* entity, const ColorInput& input)
{
    Entity_SetColorRGB(entity, entity->red, entity->green, byte(Channel(input)));
}
