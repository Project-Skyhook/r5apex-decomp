#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
#pragma pack(push, 4)
struct Angles
{
    union { double xy; struct { float pitch, yaw; }; };
    union { unsigned zBits; float roll; };
};
#pragma pack(pop)

struct Player
{
    struct Methods
    {
        void* reserved[151];
        bool (*HasAlternateView)(Player*);
    }* methods;
    byte reserved0[0x1ebc - sizeof(void*)];
    Angles viewAngles;
    byte reserved1[0x3a92 - 0x1ec8];
    bool alternateViewEnabled;
    bool alternateViewValid;
};

struct Entry
{
    Player* player;
    u32 serial;
    byte reserved[20];
};

union PlayerHandle
{
    u32 raw;
    struct { u16 index, serial; };
};

extern "C" volatile PlayerHandle g_LocalPlayer_141732B04;
extern "C" Entry g_entries_141F33F58[];
extern "C" void GetAlternateView_140856C10(Player*, Angles*);

static DECOMP_FORCEINLINE Player* Resolve()
{
    const u32 handle = g_LocalPlayer_141732B04.raw;
    if (handle == 0xffffffff)
        return nullptr;
    auto* entry = &g_entries_141F33F58[static_cast<u16>(handle)];
    if (entry->serial != g_LocalPlayer_141732B04.serial)
        return nullptr;
    return entry->player;
}
}

// @decomp va=0x14071b800 symbol=GetWorldViewAngles status=cleaned name=CPrediction::GetWorldViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void GetWorldViewAngles(void*, Angles* out)
{
    Angles angles;
    Player* player = Resolve();
    if (player)
    {
        if (player->methods->HasAlternateView(player) && player->alternateViewEnabled
            && player->methods->HasAlternateView(player) && player->alternateViewValid)
        {
            GetAlternateView_140856C10(player, &angles);
        }
        else
        {
            const double xy = player->viewAngles.xy;
            const unsigned z = player->viewAngles.zBits;
            static_cast<volatile Angles&>(angles).xy = xy;
            static_cast<volatile Angles&>(angles).zBits = z;
        }
    }
    else
    {
        angles.roll = 0.0f;
        angles.yaw = 0.0f;
        angles.pitch = 0.0f;
    }
    out->pitch = angles.pitch;
    out->yaw = angles.yaw;
    out->roll = angles.roll;
    _ReadBarrier();
}
