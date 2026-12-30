// Server networked entity byte and handle field refresh setters.
#include "tier0/platform.h"
#include "game/server/weapon_clip_network.h"

namespace NetworkScript
{
static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    NetworkScript::MarkNetworkChange(entity + 0x58);
}
}

using namespace NetworkScript;

extern "C" void RefreshHandle_140D36CF0(u8*, u8*);

// @decomp va=0x140c23fe0 symbol=NetworkEntity_SetByte_140C23FE0 status=cleaned name=NetworkEntity_SetByte subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetworkEntity_SetByte_140C23FE0(u8* self, u8 value)
{
    if (self[0x14e0] != value)
    {
        NetworkStateChanged(self);
        self[0x14e0] = value;
    }
    using Refresh = void(*)(u8*);
    reinterpret_cast<Refresh>((*reinterpret_cast<void***>(self))[0x9c0/8])(self);
}

// @decomp va=0x140c24020 symbol=NetworkEntity_SetByte_140C24020 status=cleaned name=NetworkEntity_SetByte subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetworkEntity_SetByte_140C24020(u8* self, u8 value)
{
    if (self[0x1590] != value)
    {
        NetworkStateChanged(self);
        self[0x1590] = value;
    }
    using Refresh = void(*)(u8*);
    reinterpret_cast<Refresh>((*reinterpret_cast<void***>(self))[0x9c0/8])(self);
}

// @decomp va=0x140d09ad0 symbol=NetworkEntity_SetHandle_140D09AD0 status=cleaned name=NetworkEntity_SetHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetworkEntity_SetHandle_140D09AD0(u8* self, u64 value)
{
    u64& handle = *reinterpret_cast<u64*>(self + 0x238);
    if (handle != value)
    {
        NetworkStateChanged(self);
        handle = value;
    }
    RefreshHandle_140D36CF0(self, self);
}
