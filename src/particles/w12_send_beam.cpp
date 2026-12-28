// @decomp-flags /GA
// Side A particles: DT_Beam SendTable initializer

#include "tier0/platform.h"
#include <string.h>

namespace Send_DT_Beam_W12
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
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_140B6CED0();
extern "C" Table Base_142370080;

static FORCEINLINE int NumBitsForSignedCount(unsigned int n)
{
    int bits = 0;
    while (n)
    {
        ++bits;
        n >>= 1;
    }
    bits += 1;
    return bits <= 0 ? 32 : bits;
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
        int f = flags | options;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        if (fn == Proxy_14034F7D0)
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
extern "C" Table SendTable_142373F90;
} // namespace Send_DT_Beam_W12

using namespace Send_DT_Beam_W12;

// @decomp va=0x140b6cfc0 symbol=SendInit_DT_Beam status=cleaned name=sub_140b6cfc0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_Beam()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_nBeamType", 0xb2c, 4, NumBitsForSignedCount(3), 0x1, nullptr },
        { "m_nBeamFlags", 0xb30, 4, 17, 0x1, nullptr },
        { "m_nNumBeamEnts", 0xb24, 4, 5, 0x1, nullptr },
        SendArray_140350190("m_hAttachEntity", 0xb34, 4, 10, Property("m_hAttachEntity", 0xb34, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("m_nAttachIndex", 0xb5c, 4, 10, Property("m_nAttachIndex", 0xb5c, 4, 5, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        { "m_nHaloIndex", 0xb28, 4, 16, 0x1, nullptr },
        { "m_fHaloScale", 0xb90, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_fWidth", 0xb84, 4, 10, 0x10, nullptr, 1, 128, 0.09990235f, 102.3f, 10.009774f },
        { "m_fEndWidth", 0xb88, 4, 10, 0x10, nullptr, 1, 128, 0.09990235f, 102.3f, 10.009774f },
        { "m_fFadeLength", 0xb8c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_fAmplitude", 0xb94, 4, 8, 0x8, nullptr, 1, 128, 0.0f, 63.75f, 4.0f },
        { "m_fStartFrame", 0xb98, 4, 8, 0x8, nullptr, 1, 128, 0.0f, 255.0f, 1.0f },
        { "m_fSpeed", 0xb9c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 100.0f, 2.55f },
        { "m_nRenderFX", 0xdc, 1, 8, 0x1, Proxy_14034F770 },
        { "m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770 },
        { "m_flFrameRate", 0xb10, 4, 10, 0x10, nullptr, 1, 128, -24.951172f, 25.0f, 20.48f },
        { "m_flHDRColorScale", 0xb14, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_flFrame", 0xba0, 4, 20, 0x8, nullptr, 1, 128, 0.0f, 255.99976f, 4096.0f },
        { "m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790 },
        { "m_clrRenderFriendly", 0xb18, 4, 32, 0x1, Proxy_14034F790 },
        { "m_nClipStyle", 0xba4, 4, 3, 0x1, nullptr },
        SendVector_14034FA00("m_vecEndPos", 0x100ba8, 12, 4294967295, 0x2, 0.0f, -121121.125f, nullptr, 128),
        { "m_iTeamNum", 0x594, 4, 32, 0x0, nullptr },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        SendVector_14034FA00("m_localOrigin", 0x500554, 12, 19, 0x0, -65536.0f, 65536.0f, nullptr, 128),
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "beampredictable_id", &Base_142370080, 0x0, 0x0, Proxy_140B6CED0 }
    };
    Table& table = SendTable_142373F90;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 33;
    table.name = "DT_Beam";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 34; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
