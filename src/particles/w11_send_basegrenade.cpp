// @decomp-flags /GA
// Side A particles: DT_BaseGrenade SendTable initializer

#include "tier0/platform.h"

namespace Send_DT_BaseGrenade_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" Table Base_1427C8C10;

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
extern "C" Table SendTable_1423710E0;
} // namespace Send_DT_BaseGrenade_W11

using namespace Send_DT_BaseGrenade_W11;

// @decomp va=0x140b63350 symbol=SendInit_DT_BaseGrenade status=cleaned name=sub_140b63350 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseGrenade()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_BaseGrenade", &Base_1427C8C10, 0x0, 0x500 },
        { "m_DmgRadius", 0x24a4, 4, 4, 0x10, nullptr, 1, 128, 63.9375f, 1023.0f, 0.015640274f },
        { "m_doesExplode", 0x24a1, 1, 1, 0x1, Proxy_14034F770 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_baseTakeDamage", 0x4a4, 1, 3, 0x1, Proxy_14034F770 },
        { "m_invulnerableToDamageCount", 0x4a8, 4, 32, 0x1, nullptr },
        { "m_cloakEndTime", 0x104, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInEndTime", 0x108, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_cloakFadeOutStartTime", 0x10c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInDuration", 0x110, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerAmount", 0x114, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerEndTime", 0x118, 4, 32, 0x0, nullptr, 9, 128 },
        SendVector_14034FA00("m_ziplineGrenadeExpectedEndPosition", 0x2530, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128)
    };
    Table& table = SendTable_1423710E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 17;
    table.name = "DT_BaseGrenade";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 18; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
