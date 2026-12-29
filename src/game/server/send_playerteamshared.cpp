// @decomp-flags /GA
// Server SendTable serializer initialization for DT_PlayerTeamShared.
#include "tier0/platform.h"

namespace Send_DT_PlayerTeamShared
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_14238CFB0;
struct Property
{
    int type, bits;
    Table* owner;
    u64 padding;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad, mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0)
    {
        Reset();
        if (kind == 1 || kind == 2)
        {
            name = label;
            mode = 0;
            type = kind;
            bits = 0;
            offset = at;
            size = width;
            flags = options;
            padding = 0;
            proxy = fn;
            encoding = 128;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = 128;
            return;
        }

        if (nbits == 24)
        {
            size = width;
            name = label;
        }
        else
        {
            name = label;
            size = width;
        }
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = 128;
            return;
        }

        encoding = nbits == 24 ? 96 : 128;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Table SendTable_1427AAE80;
}
using namespace Send_DT_PlayerTeamShared;

// @decomp va=0x140dcf6c0 symbol=SendInit_DT_PlayerTeamShared status=cleaned name=DT_PlayerTeamShared::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerTeamShared()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_lastTimeDamagedByOtherPlayer", 0x69c8, 4, 32, 0x0, nullptr, 9 },
        { "m_lastTimeDamagedByNPC", 0x69cc, 4, 32, 0x0, nullptr, 9 },
        { "m_lastTimeDidDamageToOtherPlayer", 0x69d0, 4, 32, 0x0, nullptr, 9 },
        { "m_lastTimeDidDamageToNPC", 0x69d4, 4, 32, 0x0, nullptr, 9 },
        { "m_healResources_healthTarget", 0x60d4, 4, 19, 0x1, nullptr }
    };
    auto& table = SendTable_1427AAE80;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 5;
    table.name = "DT_PlayerTeamShared";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 6; ++i)
        props[i].owner = &table;
    return 1;
}
