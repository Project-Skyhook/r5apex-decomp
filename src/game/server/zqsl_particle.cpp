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

namespace Send_DT_ParticleSystem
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

extern "C" void Proxy_140CE06B0();
extern "C" void Proxy_140CE0520();
FORCEINLINE int BitsForCount(unsigned count)
{
    int bits = 0;
    while (count)
    {
        ++bits;
        count >>= 1;
    }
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
            if (codec <= 2 || options == 0x40008)
                size = width;
            bits = nbits;
            if (codec > 2 && options != 0x40008)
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

        if (nbits <= 0)
            nbits = width * 8;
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
extern "C" Table SendTable_1423CA090;
}
using namespace Send_DT_ParticleSystem;

// @decomp va=0x140d72120 symbol=SendInit_DT_ParticleSystem status=cleaned name=SendInit_DT_ParticleSystem subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ParticleSystem()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_localOrigin", 0x500554, 12, 0, 0x2, Proxy_140CE06B0, 2, 128, 0.0f, -121121.125f, 4294967296.0f },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_localAngles", 0x300560, 12, 13, 0x40008, Proxy_140CE0520, 2, 128, 0.0f, 359.9560546875f, 22.755556106567383f },
        { "m_iEffectIndex", 0xb28, 4, 12, 0x0, nullptr },
        { "m_bActive", 0xb20, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bForceRenderAlways", 0xb21, 1, 1, 0x1, Proxy_14034F770 },
        { "m_nStopType", 0xb24, 4, BitsForCount(1) + 1, 0x1, nullptr },
        { "m_flStartTime", 0xb2c, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_bInSkybox", 0xb30, 1, 1, 0x1, Proxy_14034F770 },
        { "m_killForReplay", 0xb31, 1, 1, 0x1, Proxy_14034F770 },
        SendArray_140350190("m_vServerControlPoints", 0xb60, 12, 5, Property("m_vServerControlPoints", 0xb60, 12, 0, 0x4, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_hControlPointEnts", 0xb9c, 4, 5, Property("m_hControlPointEnts", 0xb9c, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("m_controlPointAttachTypes", 0xbb0, 4, 5, Property("m_controlPointAttachTypes", 0xbb0, 4, BitsForCount(56) + 1, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_vServerControlPointColorIds", 0xbc4, 1, 5, Property("m_vServerControlPointColorIds", 0xbc4, 1, 8, 0x1, Proxy_14034F770), Proxy_14034F7D0, 128),
        { "m_parentAttachType", 0xbcc, 4, BitsForCount(56) + 1, 0x0, nullptr },
        { "m_controlPoint1AttachmentIndex", 0xbd0, 4, 5, 0x1, nullptr },
        { "m_iTeamNum", 0x594, 4, 7, 0x1, nullptr },
        { "m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr },
        { "m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128 }
    };
    auto& table = SendTable_1423CA090;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_ParticleSystem";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 26; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
