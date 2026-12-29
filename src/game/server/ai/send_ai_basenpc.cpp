// @decomp-flags /GA
// SendTable property initializer for DT_AI_BaseNPC.
#include "tier0/platform.h"

namespace Send_DT_AI_BaseNPC
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A0390;
extern "C" Table Base_1427BD5D0;
extern "C" Table Base_1427BFB70;
extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_140CE06B0();
extern "C" void Proxy_140CE0520();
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
            if (codec == 1)
                size = width;
            bits = nbits;
            if (codec != 1)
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

        if (nbits == 24 || (nbits == 32 && width == 4))
        {
            size = width;
            name = label;
        }
        else
        {
            name = label;
            size = width;
        }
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
extern "C" Table SendTable_1427C3240;
}
using namespace Send_DT_AI_BaseNPC;

// @decomp va=0x140eb5a10 symbol=SendInit_DT_AI_BaseNPC status=cleaned name=DT_AI_BaseNPC::InitSendTable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SendInit_DT_AI_BaseNPC()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_AI_BaseNPC", &Base_1423A0390, 0x0, 0x500 },
        { "m_iHealth", 0x48c, 4, 20, 0x0, nullptr },
        { "m_iMaxHealth", 0x488, 4, 20, 0x0, nullptr },
        { "m_lifeState", 0x499, 1, 3, 0x1, Proxy_14034F770 },
        { "m_inventory", &Base_1427BD5D0, 0x1688, 0x100 },
        { "m_fireteamSlotIndex", 0x64b0, 4, 3, 0x1, nullptr },
        { "statuseffectsdata_npc", &Base_1427BFB70, 0x0, 0x500 },
        { "m_title", 0x6560, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_aiSettingsIndex", 0x5b40, 4, 32, 0x0, nullptr },
        { "m_subclass", 0x5b44, 4, 32, 0x0, nullptr },
        { "m_aiSprinting", 0x64a4, 1, 1, 0x1, Proxy_14034F770 },
        { "m_aiNetworkFlags", 0x64a8, 4, 13, 0x1, nullptr },
        { "m_isHologram", 0x64ac, 1, 1, 0x1, Proxy_14034F770 },
        { "m_localOrigin", "DT_BaseEntity" },
        { "m_localAngles", "DT_BaseEntity" },
        { "m_localOrigin", 0x500554, 12, 0, 0x2, Proxy_140CE06B0, 2, 0, 0.0f, -121121.125f, 4294967296.0f },
        { "m_localAngles", 0x300560, 12, 13, 0x40008, Proxy_140CE0520, 2, 1, 0.0f, 359.9560546875f, 22.755556106567383f },
        { "m_hGroundEntity", 0x3c4, 4, 24, 0x1, Proxy_140E05E90, 0, 96 }
    };
    auto& table = SendTable_1427C3240;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 18;
    table.name = "DT_AI_BaseNPC";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 19; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
