// @decomp-flags /GA
// Server SendTable serializer initialization for DT_PhysicsProp.
#include "tier0/platform.h"

namespace Send_DT_PhysicsProp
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
extern "C" Table Base_1427AF4A0;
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1427AEA70;
}
using namespace Send_DT_PhysicsProp;

// @decomp va=0x140dfd950 symbol=SendInit_DT_PhysicsProp status=cleaned name=DT_PhysicsProp::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PhysicsProp()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_PhysicsProp", &Base_1427AF4A0, 0x0, 0x500 },
        { "m_flPoseParameter", "DT_BaseAnimating" },
        { "m_animPlaybackRate", "DT_BaseAnimating" },
        { "m_animFrozen", "DT_BaseAnimating" },
        { "m_bAwake", 0x1424, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ignoresCollisionWithPlayers", 0x1425, 1, 1, 0x1, Proxy_14034F770 },
        { "m_isRolling", 0x1426, 1, 1, 0x1, Proxy_14034F770 },
        { "m_networkTableRollSoundId", 0x1428, 4, 10, 0x1, nullptr },
        { "m_iPhysicsMode", 0x1278, 4, 2, 0x1, nullptr },
        { "m_fMass", 0x142c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_collisionMins", 0x101434, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_collisionMaxs", 0x101440, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128)
    };
    auto& table = SendTable_1427AEA70;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 12;
    table.name = "DT_PhysicsProp";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 13; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
