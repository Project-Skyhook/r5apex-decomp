// @decomp-flags /GA
// Source Engine game/shared: SendInit_DT_ZiplinePhysics implementation.
#include "tier0/platform.h"

namespace Send_DT_ZiplinePhysics
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140FCCE10();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1427C8520;
extern "C" Table Base_1427CDDB0;
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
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
    FORCEINLINE Property(const char* label, const char* source)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        encoding = 128;
        index = -1;
        exclude = source;
        name = label;
        flags |= 0x40;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        int f = flags | options;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            f |= 0x400;
        flags = f;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427CEDD0;
}
using namespace Send_DT_ZiplinePhysics;

// @decomp va=0x140fcd1e0 symbol=SendInit_DT_ZiplinePhysics status=cleaned name=SendInit_DT_ZiplinePhysics subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_ZiplinePhysics()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_isInit", 0x8, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineType", 0xc, 4, 32, 0, nullptr },
        SendVector_14034FA00("m_ziplineStart", 0x10, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_ziplineEnd", 0x1c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        { "ziplinephysicsexclusive", &Base_1427C8520, 0, 0, Proxy_140FCCE10 },
        { "m_springDistance", 0x22c, 4, 0, 4, nullptr, 1 },
        { "m_springDistanceScale", 0x230, 4, 0, 4, nullptr, 1 },
        { "m_outerZiplineEntity", 0x238, 4, 24, 1, Proxy_140E05E90, 0, 96 },
        SendArray_140350190("m_attachedEntities", 0x240, 32, 8, Property(nullptr, &Base_1427CDDB0, 0, 0x500), Proxy_14034F7D0, 128),
        { "m_numAttachedEntities", 0x340, 4, 32, 0, nullptr },
        { "m_ziplineOwner", 0x344, 4, 24, 1, Proxy_140E05E90, 0, 96 }
    };
    auto& table = SendTable_1427CEDD0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ZiplinePhysics";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
