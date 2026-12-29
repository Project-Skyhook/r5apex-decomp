// Server send init dt status effect plugin.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_StatusEffectPlugin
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
    FORCEINLINE Property(const char* label, Table* child)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        tableProxy = Proxy_14034F7D0;
        table = child;
        flags |= 0x500;
        encoding = 128;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table g_Base_14238C200;
extern "C" Table g_Base_142390C40;
extern "C" Table SendTable_1423930A0;
}
using namespace Send_DT_StatusEffectPlugin;

// @decomp va=0x140c37330 symbol=SendInit_DT_StatusEffectPlugin status=cleaned name=SendInit_DT_StatusEffectPlugin subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_StatusEffectPlugin()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        SendArray_140350190("m_statusEffectsTimedPluginNV", 0xb10, 24, 1, Property(nullptr, &g_Base_142390C40), Proxy_14034F7D0, 128),
        SendArray_140350190("m_statusEffectsEndlessPluginNV", 0xb28, 16, 1, Property(nullptr, &g_Base_14238C200), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1423930A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_StatusEffectPlugin";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    return 1;
}
