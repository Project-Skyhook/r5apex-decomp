// @decomp-flags /GA
// Side A particles: DT_CPropDoor SendTable initializer

#include "tier0/platform.h"

namespace Send_DT_CPropDoor_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_140CE0520();
extern "C" void Proxy_140CE0690();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" Table Base_1423A5C20;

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
extern "C" Table SendTable_142372FF0;
} // namespace Send_DT_CPropDoor_W12

using namespace Send_DT_CPropDoor_W12;

// @decomp va=0x140b78f20 symbol=SendInit_DT_CPropDoor status=cleaned name=sub_140b78f20 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_CPropDoor()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f },
        { "m_localAngles", 0x300560, 12, 17, 0x40008, Proxy_140CE0520, 2, 1, 0.0f, 359.99725f, 364.0889f },
        { "m_closedAngle", 0x1360, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_angle", 0x1364, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startAngle", 0x1368, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startAngleVel", 0x136c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startMoveTime", 0x1370, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_isLocked", 0x1374, 1, 1, 0x1, Proxy_14034F770 },
        { "m_oppositeDoor", 0x1378, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_interactingPlayer", 0x13c8, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_interactingPlayerWantsOpen", 0x13cc, 1, 1, 0x1, Proxy_14034F770 },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr },
        { "m_usableType", 0x624, 4, 21, 0x1, nullptr },
        { "m_nSkin", 0xb2c, 4, 10, 0x0, nullptr },
        { "m_skinMod", 0xb30, 2, 16, 0x0, Proxy_14034F780 },
        { "HighlightSettings", &Base_1423A5C20, 0x0, 0x0, Proxy_140CE0690 }
    };
    Table& table = SendTable_142372FF0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 21;
    table.name = "DT_CPropDoor";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 22; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
