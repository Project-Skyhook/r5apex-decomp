// Server send init dt portal non local player exclusive.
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

namespace Send_DT_PortalNonLocalPlayerExclusive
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
extern "C" void AdjustRange_14034F7F0(float*, float*, int, int);
extern "C" void Proxy_14034F6A0();

inline void SetRange(Property& p)
{
    AdjustRange_14034F7F0(&p.low, &p.high, p.flags, p.bits);
    unsigned count = p.bits == 32 ? 0xfffffffeu : (1u << p.bits) - 1;
    double range = p.high - p.low;
    p.mode = range < 0.001 ? float(count) : float(count / range);
}
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);

static DECOMP_NOINLINE Property SendVectorXY_14034FB50(const char*, int offset, int size, int bits, int flags, float low, float high, Proxy fn, byte codec)
{
    Property p("m_localOrigin", offset, size, bits, flags, fn, 1, codec, low, high);
    p.type = 3;
    SetRange(p);
    if (!(p.flags & 512) && (p.flags & 0x1026))
        p.bits = 0;
    return p;
}
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0BD0();
extern "C" void Proxy_140CE0D10();
extern "C" void Proxy_140E05E90();
__declspec(dllexport) Property MakeOriginXY(int offset, int size, int bits, int flags, float low, float high, Proxy fn, byte codec)
{
    return SendVectorXY_14034FB50("m_localOrigin", offset, size, bits, flags, low, high, fn, codec);
}

extern "C" Table SendTable_1427ACAF0;
}
using namespace Send_DT_PortalNonLocalPlayerExclusive;

// @decomp va=0x140dcf130 symbol=SendInit_DT_PortalNonLocalPlayerExclusive status=cleaned name=SendInit_DT_PortalNonLocalPlayerExclusive subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PortalNonLocalPlayerExclusive()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendVectorXY_14034FB50("m_localOrigin", 0x500554, 12, 11, 81920, 0.0f, -121121.125f, Proxy_140CE0BD0, 7),
        { "m_localOrigin.z", 0x50055c, 4, 11, 0x14000, Proxy_140CE0D10, 1, 8, 0.0f, 2048.0f, 0.99951171875f },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32, 0.0f, 0.0f, 0.0f },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32, 0.0f, 0.0f, 0.0f },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32, 0.0f, 0.0f, 0.0f },
        { "m_pusher", 0x77bc, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_originRelativeToPusher", 0x77c8, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128)
    };
    auto& table = SendTable_1427ACAF0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 7;
    table.name = "DT_PortalNonLocalPlayerExclusive";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 8; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
