// @decomp-flags /GA
// Server SendTable initializer for DT_VortexSphere.
#include "tier0/platform.h"

namespace Send_DT_VortexSphere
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
extern "C" Table Base_1423A3C20;
extern "C" void Proxy_140E06000();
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1427C7A60;
}
using namespace Send_DT_VortexSphere;

// @decomp va=0x140fbe060 symbol=SendInit_DT_VortexSphere status=cleaned name=SendInit_DT_VortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_VortexSphere()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_VortexSphere", &Base_1423A3C20, 0x0, 0x500 },
        { "m_spawnflags", 0x5b4, 4, 32, 0x4, nullptr },
        { "m_enabled", 0xb10, 1, 1, 0x1, Proxy_14034F770 },
        { "m_radius", 0xb14, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_height", 0xb18, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_bulletFov", 0xb1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_bulletAbsorbedCount", 0xb20, 4, 5, 0x1, nullptr },
        { "m_projectileAbsorbedCount", 0xb24, 4, 5, 0x1, nullptr },
        { "m_ownerWeapon", 0xb28, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_vortexEffect", 0xb2c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        SendVector_14034FA00("m_vortexLocalAngles", 0xb30, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_gunAttachment", 0xb40, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_iHealth", 0x48c, 4, 20, 0x10000, nullptr }
    };
    auto& table = SendTable_1427C7A60;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_VortexSphere";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
