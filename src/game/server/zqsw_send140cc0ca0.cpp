// Server world: registers DT_BaseAnimating network send-table properties.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_BaseAnimating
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
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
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
            if (codec <= 2 || (options & 0x40000))
                size = width;
            bits = nbits;
            if (codec > 2 && !(options & 0x40000))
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
            type = kind;
            offset = at;
            name = label;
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
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        table = base;
        name = label;
        type = 10;
        offset = at;
        int options = flags;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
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
extern "C" Table Base_1423A3C20;
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_140CC48B0();
extern "C" void Proxy_140CC4980();
extern "C" void Proxy_140CC49D0();
extern "C" Table Base_14239F240;
extern "C" Table Base_14238B280;
extern "C" void Proxy_140CBF660();
extern "C" Table Base_1423A19E0;
extern "C" void Proxy_140CBF5F0();
extern "C" Table Base_1423A21B0;
extern "C" void Proxy_140CBF6E0();
extern "C" Table SendTable_1423A44F0;
}
using namespace Send_DT_BaseAnimating;

// @decomp va=0x140cc0ca0 symbol=SendInit_DT_BaseAnimating status=cleaned name=SendInit_DT_BaseAnimating subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseAnimating()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("DT_BaseAnimating", &Base_1423A3C20, 0x0, 0x500),
        Property("m_nForceBone", 0xb1c, 4, 8, 0x0, nullptr),
        SendVector_14034FA00("m_vecForce", 0x100b20, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_nSkin", 0xb2c, 4, 10, 0x0, nullptr),
        Property("m_skinMod", 0xb30, 2, 16, 0x0, Proxy_14034F780),
        Property("m_nBody", 0xb34, 4, 32, 0x0, nullptr),
        Property("m_camoIndex", 0xb38, 4, 10, 0x0, nullptr),
        Property("m_flModelScale", 0xb44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_flPoseParameter", 0xd08, 4, 12, Property("m_flPoseParameter", 0xd08, 4, 12, 0x208, nullptr, 1, 3, 0.0f, 1.99951171875f, 2048.0f), Proxy_14034F7D0, 3),
        Property("m_animSequence", 0xfe0, 4, 12, 0x1, Proxy_140CC48B0, 0, 10),
        Property("m_animModelIndex", 0xfe8, 4, 13, 0x0, nullptr),
        Property("m_bSequenceFinished", 0xcf4, 1, 1, 0x1, Proxy_14034F770),
        Property("m_lockedAnimDeltaYaw", 0xcf8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_animPlaybackRate", 0xff4, 4, 10, 0x8, Proxy_140CC4980, 1, 10, 0.0f, 127.875f, 8.0f),
        Property("m_animFrozen", 0xff8, 1, 1, 0x1, Proxy_14034F770),
        Property("m_bClientSideRagdoll", 0x498, 1, 1, 0x1, Proxy_14034F770),
        Property("m_nRagdollImpactFXTableId", 0xb48, 4, BitsForCount(128) + 1, 0x1, nullptr),
        Property("m_flSkyScaleStartValue", 0xb54, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flSkyScaleEndValue", 0xb58, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flSkyScaleStartTime", 0xb4c, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_flSkyScaleEndTime", 0xb50, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_nNewSequenceParity", 0xda4, 4, 4, 0x1, Proxy_140CC49D0, 0, 64),
        Property("serveranimdata", &Base_14239F240, 0x0, Proxy_140CE0620),
        Property("m_SequenceTransitioner", &Base_14238B280, 0xb60, Proxy_140CBF660),
        Property("m_passDamageToParent", 0x4ac, 1, 1, 0x1, Proxy_14034F770),
        Property("m_flEstIkOffset", 0xce0, 4, 12, 0x8, nullptr, 1, 128, -85.0f, 84.95849609375f, 24.094118118286133f),
        Property("m_animActive", 0xdc0, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animCollisionEnabled", 0xdc1, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animPlantingEnabled", 0xdc2, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animNetworkFlags", 0xdbc, 4, 17, 0x1, nullptr),
        Property("m_animRelativeData", &Base_1423A19E0, 0xe38, Proxy_140CBF5F0),
        Property("m_syncingWithEntity", 0xec0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_predictedAnimEventData", &Base_1423A21B0, 0xec8, Proxy_140CBF6E0)
    };
    auto& table = SendTable_1423A44F0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 33;
    table.name = "DT_BaseAnimating";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 34; ++i)
        props[i].owner = &table;
    return 1;
}
