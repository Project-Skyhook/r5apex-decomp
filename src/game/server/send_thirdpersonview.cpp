// @decomp-flags /GA
// SendTable property initializer for DT_ThirdPersonView.
#include "tier0/platform.h"

namespace Send_DT_ThirdPersonView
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
extern "C" Table SendTable_14279FFA0;
}
using namespace Send_DT_ThirdPersonView;

// @decomp va=0x140dc9420 symbol=SendInit_DT_ThirdPersonView status=cleaned name=DT_ThirdPersonView::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ThirdPersonView()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_thirdPersonEntViewOffset.x", 0x300008, 4, 16, 0x8, nullptr, 1, 128, -1024.0f, 1023.96875f, 32.0f },
        { "m_thirdPersonEntViewOffset.y", 0x30000c, 4, 16, 0x8, nullptr, 1, 128, -1024.0f, 1023.96875f, 32.0f },
        { "m_thirdPersonEntViewOffset.z", 0x300010, 4, 16, 0x0, nullptr, 1, 128, -1024.0f, 1024.0f, 31.99951171875f },
        { "m_thirdPersonEntShouldViewAnglesFollowThirdPersonEnt", 0x14, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntPitchIsFreelook", 0x15, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntYawIsFreelook", 0x16, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntUseFixedDist", 0x17, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntFixedClientOnly", 0x18, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntPushedInByGeo", 0x19, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntDrawViewmodel", 0x1a, 1, 1, 0x1, Proxy_14034F770 },
        { "m_thirdPersonEntBlendEaseInDuration", 0x20, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntBlendTotalDuration", 0x1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntBlendEaseOutDuration", 0x24, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntFixedPitch", 0x28, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntFixedYaw", 0x2c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntFixedDist", 0x30, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntFixedHeight", 0x34, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntMinYaw", 0x38, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntMaxYaw", 0x3c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntMinPitch", 0x40, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntMaxPitch", 0x44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntSpringToCenterRate", 0x48, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntLookaheadLowerEntSpeed", 0x4c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntLookaheadUpperEntSpeed", 0x50, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntLookaheadMaxAngle", 0x54, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntLookaheadLerpAheadRate", 0x58, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_thirdPersonEntLookaheadLerpToCenterRate", 0x5c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_14279FFA0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 27;
    table.name = "DT_ThirdPersonView";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 28; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
