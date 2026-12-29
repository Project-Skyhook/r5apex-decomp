// Server send init dt predicted anim event data.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_PredictedAnimEventData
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
extern "C" Table SendTable_1423A21B0;
}
using namespace Send_DT_PredictedAnimEventData;

// @decomp va=0x140cc0680 symbol=SendInit_DT_PredictedAnimEventData status=cleaned name=SendInit_DT_PredictedAnimEventData subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PredictedAnimEventData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_predictedAnimEventTimes", 0x8, 4, 8, Property("m_predictedAnimEventTimes", 0x8, 4, 32, 0x80000, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_predictedAnimEventIndices", 0x28, 4, 8, Property("m_predictedAnimEventIndices", 0x28, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        { "m_predictedAnimEventCount", 0x48, 4, 32, 0x0, nullptr },
        { "m_predictedAnimEventTarget", 0x4c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_predictedAnimEventSequence", 0x50, 4, 13, 0x0, nullptr },
        { "m_predictedAnimEventModel", 0x54, 4, 32, 0x0, nullptr },
        { "m_predictedAnimEventsReadyToFireTime", 0x58, 4, 32, 0x80000, nullptr, 9, 128 }
    };
    auto& table = SendTable_1423A21B0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 7;
    table.name = "DT_PredictedAnimEventData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 8; ++i)
        props[i].owner = &table;
    return 1;
}
