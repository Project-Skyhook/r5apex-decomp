// Server send init dt current data local player.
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

namespace Send_DT_CurrentData_LocalPlayer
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
            size = width;
            bits = nbits;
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
static DECOMP_NOINLINE Property SendQuaternion_14034FC80(const char* name, int offset, int width, int, int, float low, float high, Proxy, byte codec)
{
    Property p(name, offset, width, 32, 4, nullptr, 1, codec, low, high);
    p.type = 6;
    SetRange(p);
    if (p.flags & 0x1026)
        p.bits = 0;
    return p;
}
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_14034F6E0();

__declspec(dllexport) Property MakeRotation(const char* name, int offset, int size, float low, float high, byte codec)
{
    return SendQuaternion_14034FC80(name, offset, size, 32, 4, low, high, nullptr, codec);
}

extern "C" Table SendTable_1427B6FC0;
}
using namespace Send_DT_CurrentData_LocalPlayer;

// @decomp va=0x140dcbc80 symbol=SendInit_DT_CurrentData_LocalPlayer status=cleaned name=SendInit_DT_CurrentData_LocalPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_CurrentData_LocalPlayer()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_viewConeAngleMin", 0x8, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f },
        { "m_viewConeAngleMax", 0x14, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f },
        SendVector_14034FA00("m_stepSmoothingOffset", 0x20, 12, 32, 4, 0.0f, -121121.125f, nullptr, 35),
        SendVector_14034FA00("m_vecPunchBase_Angle", 0x10002c, 12, 32, 65536, 0.0f, -121121.125f, nullptr, 64),
        SendVector_14034FA00("m_vecPunchBase_AngleVel", 0x100038, 12, 32, 65536, 0.0f, -121121.125f, nullptr, 64),
        SendVector_14034FA00("m_vecPunchWeapon_Angle", 0x100044, 12, 32, 65536, 0.0f, -121121.125f, nullptr, 64),
        SendVector_14034FA00("m_vecPunchWeapon_AngleVel", 0x100050, 12, 32, 65536, 0.0f, -121121.125f, nullptr, 64),
        SendArray_140350190("m_pushedFixedPointOffset", 0x5c, 4, 3, Property("m_pushedFixedPointOffset", 0x5c, 4, 15, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_pushedFixedPointOffsetReplayCompensated", 0x68, 4, 3, Property("m_pushedFixedPointOffsetReplayCompensated", 0x68, 4, 15, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendQuaternion_14034FC80("m_localGravityRotation", 0x74, 16, 32, 4, 0.0f, -121121.125f, nullptr, 128)
    };
    auto& table = SendTable_1427B6FC0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 10;
    table.name = "DT_CurrentData_LocalPlayer";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 11; ++i)
        props[i].owner = &table;
    return 1;
}
