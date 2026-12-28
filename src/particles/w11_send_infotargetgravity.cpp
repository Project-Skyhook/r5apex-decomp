// @decomp-flags /GA
// Side A particles: DT_InfoTargetGravity SendTable initializer

#include "tier0/platform.h"

namespace Send_DT_InfoTargetGravity_W11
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
extern "C" Table Base_1423496B0;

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
extern "C" Table SendTable_142372460;
} // namespace Send_DT_InfoTargetGravity_W11

using namespace Send_DT_InfoTargetGravity_W11;

// @decomp va=0x140b70810 symbol=SendInit_DT_InfoTargetGravity status=cleaned name=sub_140b70810 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_InfoTargetGravity()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_InfoTargetGravity", &Base_1423496B0, 0x0, 0x500 },
        { "m_gravityDirectionType", 0xb10, 4, 32, 0x0, nullptr },
        { "m_gravityPair", 0xb18, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
    };
    Table& table = SendTable_142372460;
    table.flags &= ~3;
    table.data = nullptr;
    table.name = "DT_InfoTargetGravity";
    table.precalc = nullptr;
    table.state = 0;
    table.storage[0] = 0;
    table.storage[1] = 0;
    table.storage[2] = 0;
    table.storage[3] = 0;
    table.storage[4] = 0;
    table.storage[5] = 0;
    props[1].owner = &table;
    props[2].owner = &table;
    props[3].owner = &table;
    table.properties = props + 1;
    table.count = 3;
    table.index = -1;
    return 1;
}
