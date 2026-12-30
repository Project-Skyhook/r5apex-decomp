#include "game/server/entity_output_variant.h"
#include "game/server/entity_handle_cast.h"

namespace
{
using EntityOutput::Variant;
struct Globals
{
    u8 reserved[0x10];
    float currentTime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void Fire_140D0D140(void*, Variant, u8*, u8*, float);
extern "C" void Think_140E0FF80(u8*);
extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);
}

// @decomp va=0x140e29c20 size=192 symbol=Entity_FireOutput_140E29C20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_FireOutput_140E29C20(u8* self)
{
    u8* activator = ServerHandles::ResolveEntity<u8>(*reinterpret_cast<u32*>(self + 0xd2c));
    Variant data;
    Fire_140D0D140(self + 0xd30, data, activator, self, 0.0f);
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    self[0xd28] = 1;
    if (u8(flags >> 7) & 1)
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = Think_140E0FF80;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->currentTime, nullptr);
    }
}
