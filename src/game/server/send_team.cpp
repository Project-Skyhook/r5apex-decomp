// @decomp-flags /GA
// Server SendTable serializer initialization for DT_Team.
#include "tier0/platform.h"

namespace Send_DT_Team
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

extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_140E12050();
extern "C" void Proxy_140E12080();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE Property(const char* label, int elements, Proxy lengthFn)
    {
        Reset();
        type = 5;
        name = label;
        proxy = Proxy_1401B3280;
        length = lengthFn;
        count = elements;
        stride = 0;
        extra = nullptr;
        encoding = 128;
    }
    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec == 1)
                size = width;
            bits = nbits;
            if (codec != 1)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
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
            encoding = codec;
            return;
        }

        if (nbits == 24 || (nbits == 32 && width == 4))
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
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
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
extern "C" Table SendTable_1427A56F0;
}
using namespace Send_DT_Team;

// @decomp va=0x140e120a0 symbol=SendInit_DT_Team status=cleaned name=DT_Team::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Team()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_iTeamTeamNum", 0xe30, 4, 7, 0x1, nullptr },
        { "m_score", 0xc64, 4, 32, 0x0, nullptr },
        { "m_score2", 0xc68, 4, 32, 0x0, nullptr },
        { "m_kills", 0xc6c, 4, 32, 0x0, nullptr },
        { "m_deaths", 0xc70, 4, 32, 0x0, nullptr },
        { "m_iRoundsWon", 0xc74, 4, 8, 0x0, nullptr },
        { "m_szTeamname", 0xb64, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_reservedPlayerCount", 0xc78, 4, 5, 0x1, nullptr },
        { "m_connectingPlayerCount", 0xc7c, 4, 5, 0x1, nullptr },
        { "m_loadingPlayerCount", 0xc80, 4, 5, 0x1, nullptr },
        { "player_array_element", 0x0, 4, 10, 0x1, Proxy_140E12050 },
        { "\"player_array\"", 128, Proxy_140E12080 }
    };
    auto& table = SendTable_1427A56F0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 12;
    table.name = "DT_Team";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 13; ++i)
        props[i].owner = &table;
    return 1;
}
