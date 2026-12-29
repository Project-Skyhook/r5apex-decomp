// Server send init dt base animating overlay.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_BaseAnimatingOverlay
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
extern "C" Table Base_1423A44F0;
extern "C" Table Base_1423A5710;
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
extern "C" Table SendTable_14239FCD0;
}
using namespace Send_DT_BaseAnimatingOverlay;

// @decomp va=0x140cccea0 symbol=SendInit_DT_BaseAnimatingOverlay status=cleaned name=SendInit_DT_BaseAnimatingOverlay subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseAnimatingOverlay()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_BaseAnimatingOverlay", &Base_1423A44F0, 0x0, 0x500 },
        { "overlay_vars", &Base_1423A5710, 0x0, Proxy_140CE0620 },
        SendArray_140350190("m_animOverlayIsActive", 0x13b5, 1, 9, Property("m_animOverlayIsActive", 0x13b5, 1, 1, 0x1, Proxy_14034F770), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayModelIndex", 0x13c0, 4, 9, Property("m_animOverlayModelIndex", 0x13c0, 4, 13, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlaySequence", 0x13e4, 4, 9, Property("m_animOverlaySequence", 0x13e4, 4, 12, 0x1, nullptr, 0, 9), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartTime", 0x142c, 4, 9, Property("m_animOverlayStartTime", 0x142c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartCycle", 0x1450, 4, 9, Property("m_animOverlayStartCycle", 0x1450, 4, 10, 0x0, nullptr, 1, 10, 0.0f, 1.0f, 1023.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayPlaybackRate", 0x1474, 4, 9, Property("m_animOverlayPlaybackRate", 0x1474, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayWeight", 0x1498, 4, 9, Property("m_animOverlayWeight", 0x1498, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayOrder", 0x14bc, 4, 9, Property("m_animOverlayOrder", 0x14bc, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayAnimTime", 0x14e0, 4, 9, Property("m_animOverlayAnimTime", 0x14e0, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeInDuration", 0x1504, 4, 9, Property("m_animOverlayFadeInDuration", 0x1504, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeOutDuration", 0x1528, 4, 9, Property("m_animOverlayFadeOutDuration", 0x1528, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_14239FCD0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_BaseAnimatingOverlay";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    return 1;
}
