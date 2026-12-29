// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace Send_DT_WORLD
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A3C20;
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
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
        if (kind == 7)
        {
            size = width;
            name = label;
            type = kind;
            bits = nbits;
            offset = at;
            flags = options;
            encoding = codec;
            proxy = fn;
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

        size = width;
        name = label;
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
    FORCEINLINE Property(const char* label, const char* source)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        encoding = 128;
        index = -1;
        exclude = source;
        name = label;
        flags |= 0x40;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1427A50A0;
}
using namespace Send_DT_WORLD;

// @decomp va=0x140e552f0 symbol=SendInit_DT_WORLD status=cleaned name=SendInit_DT_WORLD subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_WORLD()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_WORLD", &Base_1423A3C20, 0x0, 0x500 },
        SendVector_14034FA00("m_WorldMins", 0x100b10, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_WorldMaxs", 0x100b1c, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        { "m_bStartDark", 0xb28, 1, 1, 1, Proxy_14034F770 },
        { "m_statusEffectsGenerationNV", 0xb2c, 4, 10, 1, nullptr },
        { "m_worldFlags", 0xb30, 4, 1, 1, nullptr },
        { "m_timeshiftArmDeviceSkin", 0xb34, 4, 32, 0, nullptr },
        { "m_spTitanLoadoutUnlocks", 0xb38, 4, 32, 1, nullptr },
        { "m_deathFieldIsActive", 0xb3c, 1, 1, 1, Proxy_14034F770 },
        SendVector_14034FA00("m_deathFieldOrigin", 0x100b40, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        { "m_deathFieldRadiusStart", 0xb4c, 4, 0, 4, nullptr, 1 },
        { "m_deathFieldRadiusEnd", 0xb50, 4, 0, 4, nullptr, 1 },
        { "m_deathFieldTimeStart", 0xb54, 4, 32, 0, nullptr, 9 },
        { "m_deathFieldTimeEnd", 0xb58, 4, 32, 0, nullptr, 9 },
        { "m_teamRelationRulesForPVE", 0xb5c, 1, 1, 1, Proxy_14034F770 },
        SendArray_140350190("m_civilTeamsMask", 0xb60, 8, 2, Property("m_civilTeamsMask", 0xb60, 8, 64, 1, nullptr, 7), Proxy_14034F7D0, 128),
        SendArray_140350190("m_rabidTeamsMask", 0xb70, 8, 2, Property("m_rabidTeamsMask", 0xb70, 8, 64, 1, nullptr, 7), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427A50A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 17;
    table.name = "DT_WORLD";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 18; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
