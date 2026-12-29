// Source Engine: Finds a network address pool slot matching an address record.
#include <string.h>
#include "tier0/platform.h"

namespace
{
#pragma pack(push, 4)
struct Address
{
    int type;
    u64 ip[2];
    u16 port;
    byte pad, scope;

    FORCEINLINE bool Equals(const Address& other) const
    {
        if (other.type != type || scope != other.scope)
            return false;
        if (type == 1)
            return true;
        return type == 2 && port == other.port && !memcmp(ip, other.ip, 16);
    }
};
#pragma pack(pop)

struct Slot
{
    Address address;
    byte data[0x1300 - sizeof(Address)];
};
extern "C" int* g_Mode_14173F3E8;
extern "C" Slot g_Slots_1606880C0[4];
extern "C" Slot g_DefaultSlot_160686DC0;
}

// @decomp va=0x140263dd0 symbol=FindAddressSlot_140263DD0 status=cleaned name=FindAddressSlot subsys=engine_core
extern "C" DECOMP_NOINLINE Slot* FindAddressSlot_140263DD0(const Address* address)
{
    if (!g_Mode_14173F3E8[27])
        return g_Slots_1606880C0;
    for (size_t i = 0; i < 4; ++i)
    {
        if (g_Slots_1606880C0[i].address.Equals(*address))
            return &g_Slots_1606880C0[i];
    }
    return &g_DefaultSlot_160686DC0;
}
