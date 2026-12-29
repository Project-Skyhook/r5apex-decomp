// Server bind player.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace PlayerNetworkValues
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Entry g_entries_14241F1A8[];

static FORCEINLINE u8* BoundPlayer(u32 handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    auto& slot = g_entries_14241F1A8[u16(handle)];
    if (slot.serial == handle >> 16)
        return slot.entity;
    return nullptr;
}

template<class T>
static FORCEINLINE T& Field(u8* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

struct Message
{
    byte header[9];
    char text[271];
};
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void Report_141057610(void*, const char*);
extern void* g_VM_14D4EA680;
}
using namespace PlayerNetworkValues;

// @decomp va=0x140d07440 symbol=BindPlayer_140D07440 status=cleaned name=BindPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void BindPlayer_140D07440(u8* entity, u8* player)
{
    using Test = bool (*)(u8*);
    if (player && (*reinterpret_cast<Test**>(player))[0x2e8 / 8](player))
    {
        if (BoundPlayer(Field<u32>(entity, 0x620)) != player)
        {
            NetworkStateChanged(entity);
            Field<u32>(entity, 0x620) = Field<u32>(player, 8);
        }
    }
    else
    {
        Message msg;
        Report_141057610(g_VM_14D4EA680, Format_140222110(&msg, "entity handle isn't a player\n")->text);
    }
}
