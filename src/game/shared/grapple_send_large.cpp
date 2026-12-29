// @decomp-flags /GA
// Server SendTable initializer for DT_GrappleData.
#include "tier0/platform.h"

namespace Send_DT_GrappleData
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

static FORCEINLINE int BitsRequired(unsigned value)
{
    int bits = 0;
    do
    {
        ++bits;
        value >>= 1;
    } while (value);
    return bits;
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
        if (kind != 2 && kind != 1) { if (nbits <= 0) nbits = 32; }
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
    FORCEINLINE Property(const char* label, int elements, int bytes)
    {
        Reset();
        type = 5;
        count = elements;
        stride = bytes;
        name = label;
        proxy = Proxy_1401B3280;
        extra = nullptr;
        length = nullptr;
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
extern "C" Table SendTable_1427D0AB0;
}
using namespace Send_DT_GrappleData;

// @decomp va=0x140f96970 symbol=SendInit_DT_GrappleData status=cleaned name=SendInit_DT_GrappleData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_GrappleData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendVector_14034FA00("m_grappleVel", 0x8, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_grapplePoints", 0x14, 12, 0, 0x10004, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f },
        { "m_grapplePoints", 4, 12 },
        { "m_grapplePointCount", 0x44, 4, BitsRequired(4), 0x10001, nullptr },
        { "m_grappleAttached", 0x48, 1, 1, 0x10001, Proxy_14034F770 },
        { "m_grapplePulling", 0x49, 1, 1, 0x10001, Proxy_14034F770 },
        { "m_grappleSwinging", 0x4a, 1, 1, 0x10001, Proxy_14034F770 },
        { "m_grappleRetracting", 0x4b, 1, 1, 0x10001, Proxy_14034F770 },
        { "m_grappleForcedRetracting", 0x4c, 1, 1, 0x1, Proxy_14034F770 },
        { "m_grappleGracePeriodFinished", 0x4d, 1, 1, 0x1, Proxy_14034F770 },
        { "m_grappleUsedPower", 0x50, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_grappleActivateTime", 0x54, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_grapplePullTime", 0x58, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_grappleAttachTime", 0x5c, 4, 32, 0x90000, nullptr, 9, 128 },
        { "m_grappleDetachTime", 0x60, 4, 32, 0x90000, nullptr, 9, 128 },
        { "m_grappleMeleeTarget", 0x64, 4, 24, 0x10001, Proxy_140E05E90, 0, 96 },
        { "m_grappleAutoAimTarget", 0x68, 4, 24, 0x10001, Proxy_140E05E90, 0, 96 },
        { "m_grappleHasGoodVelocity", 0x6c, 1, 1, 0x1, Proxy_14034F770 },
        { "m_grappleLastGoodVelocityTime", 0x70, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_grappleSwingDetachLowSpeed", 0x74, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_grappleSwingHoldTime", 0x78, 4, 32, 0x80000, nullptr, 9, 128 }
    };
    auto& table = SendTable_1427D0AB0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 21;
    table.name = "DT_GrappleData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 22; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
