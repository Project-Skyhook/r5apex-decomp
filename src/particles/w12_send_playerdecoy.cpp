// @decomp-flags /GA
// Side A particles: DT_PlayerDecoy SendTable initializer

#include "tier0/platform.h"

namespace Send_DT_PlayerDecoy_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" Table Base_1423A44F0;

static FORCEINLINE int NumBitsForSignedCount(unsigned int n)
{
    int bits = 0;
    while (n)
    {
        ++bits;
        n >>= 1;
    }
    bits += 1;
    return bits <= 0 ? 32 : bits;
}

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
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
extern "C" Table SendTable_1423922D0;
} // namespace Send_DT_PlayerDecoy_W12

using namespace Send_DT_PlayerDecoy_W12;

// @decomp va=0x140bd8a20 symbol=SendInit_DT_PlayerDecoy status=cleaned name=sub_140bd8a20 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerDecoy()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_PlayerDecoy", &Base_1423A44F0, 0x0, 0x500 },
        { "m_currentState", 0x11f0, 4, NumBitsForSignedCount(7), 0x1, nullptr },
        { "m_decoyFlags", 0x11f4, 4, 11, 0x1, nullptr },
        { "m_lastPulseTime", 0x11f8, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_currentClass", 0x1200, 8, 64, 0x20001, nullptr, 7, 128 },
        { "m_classModsActive", 0x1208, 8, 64, 0x1, nullptr, 7, 128 },
        { "m_iHealth", 0x48c, 4, 20, 0x0, nullptr },
        { "m_iMaxHealth", 0x488, 4, 20, 0x0, nullptr },
        { "m_cloakEndTime", 0x104, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInEndTime", 0x108, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_cloakFadeOutStartTime", 0x10c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInDuration", 0x110, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerAmount", 0x114, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerEndTime", 0x118, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_nameVisibilityFlags", 0x100, 4, 4, 0x1, nullptr }
    };
    Table& table = SendTable_1423922D0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 15;
    table.name = "DT_PlayerDecoy";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 16; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
