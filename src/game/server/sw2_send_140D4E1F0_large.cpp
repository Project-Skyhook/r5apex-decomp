// Server send init dt breakable surface.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_BreakableSurface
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
        int options = flags;
        name = label;
        type = 10;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (fn == Proxy_14034F7D0)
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
extern "C" Table SendTable_1423A6D20;
}
using namespace Send_DT_BreakableSurface;

// @decomp va=0x140d4e1f0 symbol=SendInit_DT_BreakableSurface status=cleaned name=SendInit_DT_BreakableSurface subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BreakableSurface()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("DT_BreakableSurface", &Base_1423A3C20, 0x0, 0x500),
        Property("m_nNumWide", 0xc10, 4, 8, 0x1, nullptr),
        Property("m_nNumHigh", 0xc14, 4, 8, 0x1, nullptr),
        Property("m_flPanelWidth", 0xc18, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flPanelHeight", 0xc1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_vNormal", 0x100c20, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vUp", 0x100c2c, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vCorner", 0x100c38, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_bIsBroken", 0xc44, 1, 1, 0x1, Proxy_14034F770),
        Property("m_nSurfaceType", 0xc48, 4, 2, 0x1, nullptr),
        SendArray_140350190("m_RawPanelBitVec", 0x10b8, 1, 256, Property("m_RawPanelBitVec", 0x10b8, 1, 1, 0x1, Proxy_14034F770), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1423A6D20;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_BreakableSurface";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}
