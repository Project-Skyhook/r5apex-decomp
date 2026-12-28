// @decomp-flags /GA
// Side A particles: DT_BaseViewModel SendTable initializer

#include "tier0/platform.h"
#include <string.h>

namespace Send_DT_BaseViewModel_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F790();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" Table Base_1423A5710;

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
        memset(this, 0, 128);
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
        encoding = 128;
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
extern "C" Table SendTable_1423491A0;
} // namespace Send_DT_BaseViewModel_W12

using namespace Send_DT_BaseViewModel_W12;

// @decomp va=0x140b6aa10 symbol=SendInit_DT_BaseViewModel status=cleaned name=sub_140b6aa10 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseViewModel()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_flModelScale", 0xb44, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_hWeapon", 0x15b8, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nBody", 0xb34, 4, 32, 0x0, nullptr },
        { "m_animSequence", 0xfe0, 4, 12, 0x1, nullptr },
        { "m_animModelIndex", 0xfe8, 4, 13, 0x0, nullptr },
        { "m_animStartTime", 0xfec, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_animStartCycle", 0xff0, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 1.0f, 1023.0f },
        { "m_animPlaybackRate", 0xff4, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 128.0f, 7.9921875f },
        { "m_bSequenceFinished", 0xcf4, 1, 1, 0x1, Proxy_14034F770 },
        { "m_animFrozen", 0xff8, 1, 1, 0x1, Proxy_14034F770 },
        { "m_isAdsTransition", 0x15b6, 1, 1, 0x1, Proxy_14034F770 },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_viewModelOwner", 0x15b0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        SendArray_140350190("m_tracerAttachments", 0x15bc, 4, 2, Property("m_tracerAttachments", 0x15bc, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_tracerAttachmentsScoped", 0x15c4, 4, 2, Property("m_tracerAttachmentsScoped", 0x15c4, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        { "m_nNewSequenceParity", 0xda4, 4, 4, 0x1, nullptr },
        { "m_nResetEventsParity", 0xda8, 4, 4, 0x1, nullptr },
        { "m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770 },
        { "m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790 },
        { "m_projectileIsVisible", 0x15b4, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bBlockEventLayer", 0x15b5, 1, 1, 0x1, Proxy_14034F770 },
        SendArray_140350190("m_animOverlayIsActive", 0x13b5, 1, 9, Property("m_animOverlayIsActive", 0x13b5, 1, 1, 0x1, Proxy_14034F770, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayModelIndex", 0x13c0, 4, 9, Property("m_animOverlayModelIndex", 0x13c0, 4, 13, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlaySequence", 0x13e4, 4, 9, Property("m_animOverlaySequence", 0x13e4, 4, 12, 0x1, nullptr, 0, 10), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartTime", 0x142c, 4, 9, Property("m_animOverlayStartTime", 0x142c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartCycle", 0x1450, 4, 9, Property("m_animOverlayStartCycle", 0x1450, 4, 10, 0x0, nullptr, 1, 10, 0.0f, 1.0f, 1023.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayPlaybackRate", 0x1474, 4, 9, Property("m_animOverlayPlaybackRate", 0x1474, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayWeight", 0x1498, 4, 9, Property("m_animOverlayWeight", 0x1498, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayOrder", 0x14bc, 4, 9, Property("m_animOverlayOrder", 0x14bc, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayAnimTime", 0x14e0, 4, 9, Property("m_animOverlayAnimTime", 0x14e0, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeInDuration", 0x1504, 4, 9, Property("m_animOverlayFadeInDuration", 0x1504, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeOutDuration", 0x1528, 4, 9, Property("m_animOverlayFadeOutDuration", 0x1528, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_overlayEventParity", 0x13ac, 1, 9, Property("m_overlayEventParity", 0x13ac, 1, 4, 0x1, Proxy_14034F770, 0, 128), Proxy_14034F7D0, 128),
        { "overlay_vars", &Base_1423A5710, 0x0, 0x500 }
    };
    Table& table = SendTable_1423491A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 35;
    table.name = "DT_BaseViewModel";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 36; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
