// Server send init dt current data player.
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

namespace Send_DT_CurrentData_Player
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
static DECOMP_NOINLINE Property SendAngle_14034FDB0(const char* name, int offset, int, int bits, int flags, Proxy, byte codec)
{
    Property p(name, offset, 4, bits, flags | 8, Proxy_14034F6A0, 1, codec, 0, 360);
    SetRange(p);
    return p;
}
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);

__declspec(dllexport) Property MakeAngle(const char* name, int offset, int bits, int flags, byte codec)
{
    return SendAngle_14034FDB0(name, offset, 4, bits, flags, nullptr, codec);
}

extern "C" Table SendTable_1427AFA50;
}
using namespace Send_DT_CurrentData_Player;

// @decomp va=0x140dcb7d0 symbol=SendInit_DT_CurrentData_Player status=cleaned name=SendInit_DT_CurrentData_Player subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_CurrentData_Player()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_traversalAnimProgress", 0xc, 4, 12, 0x10000, nullptr, 1, 128, 0.0f, 1.0f, 4095.0f },
        { "m_flHullHeight", 0x8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_sprintTiltFrac", 0x10, 4, 10, 0x10008, nullptr, 1, 128, -1.0f, 0.998046875f, 512.0f },
        SendAngle_14034FDB0("m_angEyeAngles.x", 0x300014, 4, 11, 66048, nullptr, 2),
        SendAngle_14034FDB0("m_angEyeAngles.y", 0x300018, 4, 11, 66048, nullptr, 2),
        SendArray_140350190("m_ammoPoolCount", 0x20, 4, 8, Property("m_ammoPoolCount", 0x20, 4, 16, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427AFA50;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 6;
    table.name = "DT_CurrentData_Player";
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
