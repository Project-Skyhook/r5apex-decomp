// @decomp-flags /GA
// SendTable property initializer for DT_TEExplosion.
#include "tier0/platform.h"

namespace Send_DT_TEExplosion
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
extern "C" Table Base_1427A4170;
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
extern "C" Table SendTable_1427A6320;
}
using namespace Send_DT_TEExplosion;

// @decomp va=0x140e1f760 symbol=SendInit_DT_TEExplosion status=cleaned name=DT_TEExplosion::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_TEExplosion()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_TEExplosion", &Base_1427A4170, 0x0, 0x500 },
        { "m_fScale", 0x28, 4, 9, 0x0, nullptr, 1, 128, 0.0f, 51.20000076293945f, 9.98046875f },
        { "m_nFrameRate", 0x2c, 4, 8, 0x1, nullptr },
        { "m_nFlags", 0x30, 4, 10, 0x1, nullptr },
        SendVector_14034FA00("m_vecNormal", 0x100034, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        { "m_chMaterialType", 0x40, 1, 8, 0x1, Proxy_14034F770 },
        { "m_nRadius", 0x44, 4, 32, 0x1, nullptr },
        { "m_nMagnitude", 0x4c, 4, 32, 0x1, nullptr },
        { "m_impactEffectTableIndex", 0x50, 4, 32, 0x1, nullptr },
        { "m_surfaceProp", 0x54, 4, 32, 0x0, nullptr },
        { "m_owner", 0x58, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_victim", 0x5c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 }
    };
    auto& table = SendTable_1427A6320;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 12;
    table.name = "DT_TEExplosion";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 13; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
