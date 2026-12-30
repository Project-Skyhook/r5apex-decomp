// @decomp-flags /fp:precise
// @decomp-ltcg
#include "client_rumble.h"
#include "networksystem/message_reader.h"
#include "tier0/platform.h"

namespace
{
struct LocalPlayer
{
    byte reserved[0x1d18];
    float value;
};
struct Slot
{
    LocalPlayer* player;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_Entities_141F33F58[];
union LocalHandle { u32 value; struct { u16 index, serial; }; };
extern "C" volatile LocalHandle g_LocalPlayer_14172E9CC;

static FORCEINLINE LocalPlayer* GetLocalPlayer()
{
    const u32 handle = g_LocalPlayer_14172E9CC.value;
    if (handle == 0xffffffff)
        return nullptr;
    auto& slot = g_Entities_141F33F58[handle & 0xffff];
    return slot.serial == g_LocalPlayer_14172E9CC.serial ? slot.player : nullptr;
}
}

static DECOMP_NOINLINE void StartRumble_1406C6DA0(void*, int, float time, int effect, byte data, byte flags)
{
    ClientRumble::Start(time, effect, data, flags);
}

// @decomp va=0x1405cc570 symbol=ReadRumbleMessage_1405CC570 status=cleaned name=ReadRumbleMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void ReadRumbleMessage_1405CC570(MessageReader* reader)
{
    const byte effect = reader->Read(8);
    const byte data = reader->Read(8);
    const byte flags = reader->Read(8);
    if (auto* player = GetLocalPlayer())
        StartRumble_1406C6DA0(reader, effect, player->value, effect, data, flags);
}
