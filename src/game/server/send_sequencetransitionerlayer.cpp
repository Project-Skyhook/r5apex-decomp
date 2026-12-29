// @decomp-flags /GA
// Server SendTable serializer initialization for DT_SequenceTransitionerLayer.
#include "tier0/platform.h"

namespace Send_DT_SequenceTransitionerLayer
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
        if (kind == 1 || kind == 2)
        {
            name = label;
            mode = scale;
            type = kind;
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
            encoding = codec;
            return;
        }

        encoding = codec;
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
extern "C" Table SendTable_14238AD70;
}
using namespace Send_DT_SequenceTransitionerLayer;

// @decomp va=0x140c2ebc0 symbol=SendInit_DT_SequenceTransitionerLayer status=cleaned name=DT_SequenceTransitionerLayer::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_SequenceTransitionerLayer()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_sequenceTransitionerLayerActive", 0x10, 1, 1, 0x1, Proxy_14034F770, 0, 64 },
        { "m_sequenceTransitionerLayerStartCycle", 0x18, 4, 32, 0x0, nullptr, 8, 36 },
        { "m_sequenceTransitionerLayerSequence", 0x1c, 4, 12, 0x1, nullptr, 0, 36 },
        { "m_sequenceTransitionerLayerPlaybackRate", 0x24, 4, 10, 0x8, nullptr, 1, 36, 0.0f, 127.875f, 8.0f },
        { "m_sequenceTransitionerLayerStartTime", 0x28, 4, 32, 0x0, nullptr, 9, 36 },
        { "m_sequenceTransitionerLayerFadeOutDuration", 0x2c, 4, 32, 0x0, nullptr, 8, 64 }
    };
    auto& table = SendTable_14238AD70;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 6;
    table.name = "DT_SequenceTransitionerLayer";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 7; ++i)
        props[i].owner = &table;
    return 1;
}
