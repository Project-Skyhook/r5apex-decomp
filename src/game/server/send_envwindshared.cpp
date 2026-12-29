// @decomp-flags /GA
// Server SendTable serializer initialization for DT_EnvWindShared.
#include "tier0/platform.h"

namespace Send_DT_EnvWindShared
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
extern "C" Table SendTable_1423CA6E0;
}
using namespace Send_DT_EnvWindShared;

// @decomp va=0x140d34770 symbol=SendInit_DT_EnvWindShared status=cleaned name=DT_EnvWindShared::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_EnvWindShared()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_iMinWind", 0x10, 4, 10, 0x1, nullptr },
        { "m_iMaxWind", 0x14, 4, 10, 0x1, nullptr },
        { "m_iMinGust", 0x1c, 4, 10, 0x1, nullptr },
        { "m_iMaxGust", 0x20, 4, 10, 0x1, nullptr },
        { "m_flMinGustDelay", 0x24, 4, 0, 0x4, nullptr, 1 },
        { "m_flMaxGustDelay", 0x28, 4, 0, 0x4, nullptr, 1 },
        { "m_iGustDirChange", 0x30, 4, 9, 0x1, nullptr },
        { "m_iWindSeed", 0xc, 4, 32, 0x1, nullptr },
        { "m_iInitialWindDir", 0x70, 4, 9, 0x1, nullptr },
        { "m_flInitialWindSpeed", 0x74, 4, 0, 0x4, nullptr, 1 },
        { "m_flStartTime", 0x8, 4, 32, 0x0, nullptr, 9 },
        { "m_flGustDuration", 0x2c, 4, 0, 0x4, nullptr, 1 }
    };
    auto& table = SendTable_1423CA6E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 12;
    table.name = "DT_EnvWindShared";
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
