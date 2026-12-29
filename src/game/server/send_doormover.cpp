// @decomp-flags /GA
// SendTable property initializer for DT_DoorMover.
#include "tier0/platform.h"

namespace Send_DT_DoorMover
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
extern "C" Table Base_14236ECA0;
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" void Proxy_140CE0520();
extern "C" void Proxy_140E06000();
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
extern "C" Table SendTable_14238A350;
}
using namespace Send_DT_DoorMover;

// @decomp va=0x140c2b860 symbol=SendInit_DT_DoorMover status=cleaned name=DT_DoorMover::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_DoorMover()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f },
        { "m_localAngles", 0x300560, 12, 17, 0x40008, Proxy_140CE0520, 2, 1, 0.0f, 359.99725341796875f, 364.0888977050781f },
        SendVector_14034FA00("m_vecVelocity", 0x300468, 12, 512, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vecAngVelocity", 0x3e8, 12, 512, 4, 0.0f, -121121.125f, nullptr, 128),
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_fadeDist", 0x5c4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr },
        { "m_usableType", 0x624, 4, 21, 0x1, nullptr },
        { "m_usablePriority", 0x628, 4, 3, 0x1, nullptr },
        { "m_usableDistanceOverride", 0x62c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_usableFOV", 0x630, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_usePromptSize", 0x634, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_holdUsePrompt", 0x2c8, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_pressUsePrompt", 0x2d0, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr },
        { "m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_CollisionGroup", 0x3a4, 4, 6, 0x1, nullptr },
        { "m_Collision", &Base_14236ECA0, 0x328, 0x100 },
        { "m_doorFlags", 0x15e0, 4, 32, 0x0, nullptr }
    };
    auto& table = SendTable_14238A350;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 28;
    table.name = "DT_DoorMover";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 29; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
