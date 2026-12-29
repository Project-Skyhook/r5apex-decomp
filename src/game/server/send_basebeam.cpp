// @decomp-flags /GA
// SendTable property initializer for DT_BaseBeam.
#include "tier0/platform.h"

namespace Send_DT_BaseBeam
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
extern "C" Table SendTable_1427B05E0;
}
using namespace Send_DT_BaseBeam;

// @decomp va=0x140e1c040 symbol=SendInit_DT_BaseBeam status=cleaned name=DT_BaseBeam::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseBeam()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_nModelIndex", 0x18, 4, 13, 0x0, nullptr },
        { "m_nHaloIndex", 0x1c, 4, 13, 0x0, nullptr },
        { "m_nStartFrame", 0x20, 4, 8, 0x1, nullptr },
        { "m_nFrameRate", 0x24, 4, 8, 0x1, nullptr },
        { "m_fLife", 0x28, 4, 8, 0x0, nullptr, 1, 128, 0.0f, 25.600000381469727f, 9.9609375f },
        { "m_fWidth", 0x2c, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 128.0f, 7.9921875f },
        { "m_fEndWidth", 0x30, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 128.0f, 7.9921875f },
        { "m_nFadeLength", 0x34, 4, 8, 0x1, nullptr },
        { "m_fAmplitude", 0x38, 4, 8, 0x0, nullptr, 1, 128, 0.0f, 64.0f, 3.984375f },
        { "m_nSpeed", 0x4c, 4, 8, 0x1, nullptr },
        { "r", 0x3c, 4, 8, 0x1, nullptr },
        { "g", 0x40, 4, 8, 0x1, nullptr },
        { "b", 0x44, 4, 8, 0x1, nullptr },
        { "a", 0x48, 4, 8, 0x1, nullptr },
        { "m_nFlags", 0x50, 4, 32, 0x1, nullptr }
    };
    auto& table = SendTable_1427B05E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 15;
    table.name = "DT_BaseBeam";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 16; ++i)
        props[i].owner = &table;
    return 1;
}
