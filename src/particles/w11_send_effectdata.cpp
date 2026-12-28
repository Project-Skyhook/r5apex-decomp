// @decomp-flags /GA
// Side A particles: DT_EffectData SendTable initializer

#include "tier0/platform.h"

namespace Send_DT_EffectData_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();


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
extern "C" void Proxy_140E05E90();
extern "C" Table SendTable_14236CF60;
} // namespace Send_DT_EffectData_W11

using namespace Send_DT_EffectData_W11;

// @decomp va=0x140b856e0 symbol=SendInit_DT_EffectData status=cleaned name=sub_140b856e0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_EffectData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_vOrigin.x", 0x0, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vOrigin.y", 0x4, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vOrigin.z", 0x8, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.x", 0xc, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.y", 0x10, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.z", 0x14, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vAngles", 0x24, 12, 7, 0x40008, Proxy_14034F6E0, 2, 128, 0.0f, 357.1875f, 0.35555556f },
        { "m_vNormal", 0x18, 12, 0, 0x20, nullptr, 2, 128, 0.0f, -121121.125f, 0.0f },
        { "m_effectFlags", 0x30, 4, 11, 0x1, nullptr },
        { "m_flMagnitude", 0x40, 4, 12, 0x8, nullptr, 1, 128, 0.0f, 1022.75024f, 4.00391f },
        { "m_flScale", 0x3c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_nAttachmentIndex", 0x48, 4, 8, 0x0, nullptr },
        { "m_attachmentIndexForViewmodel", 0x4c, 4, 8, 0x0, nullptr },
        { "m_nSurfaceProp", 0x50, 1, 8, 0x1, Proxy_14034F770 },
        { "m_iEffectName", 0x84, 4, 10, 0x1, nullptr },
        { "m_nDamageType", 0x54, 4, 32, 0x1, nullptr },
        { "m_sharedInt32_A", 0x60, 4, 20, 0x1, nullptr },
        { "m_effectEntHandle", 0x34, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_otherEntHandle", 0x38, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nOtherEntIndex", 0x58, 4, 14, 0x1, nullptr },
        { "m_sharedInt32_B", 0x64, 4, 32, 0x1, nullptr },
        { "m_iImpactEffectTableIndex", 0x68, 4, 9, 0x0, nullptr },
        { "m_nColor", 0x6c, 1, 8, 0x1, Proxy_14034F770 },
        { "m_flRadius", 0x44, 4, 10, 0x8, nullptr, 1, 128, 0.0f, 1022.001f, 1.0009775f },
        { "m_persistentWeaponEffect", 0x80, 1, 1, 0x1, Proxy_14034F770 }
    };
    Table& table = SendTable_14236CF60;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_EffectData";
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
