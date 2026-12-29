// @decomp-flags /GA
// Server SendTable serializer initialization for DT_ScriptMoverTrainNode.
#include "tier0/platform.h"

namespace Send_DT_ScriptMoverTrainNode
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
extern "C" Table Base_14238CFB0;
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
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
extern "C" Table SendTable_14238A860;
}
using namespace Send_DT_ScriptMoverTrainNode;

// @decomp va=0x140c2d400 symbol=SendInit_DT_ScriptMoverTrainNode status=cleaned name=DT_ScriptMoverTrainNode::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ScriptMoverTrainNode()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f },
        { "m_firstChildEntityLink", 0xac0, 4, 14, 0x1, nullptr },
        { "m_firstParentEntityLink", 0xac4, 4, 14, 0x1, nullptr },
        { "m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr },
        { "m_numSmoothPoints", 0xb10, 4, 32, 0x0, nullptr },
        { "m_trainNodeMakeSmoothPointsParity", 0xb14, 1, 4, 0x1, Proxy_14034F770 },
        { "m_tangentType", 0xb18, 4, 32, 0x0, nullptr },
        { "m_perfectCircularRotation", 0xb1c, 1, 1, 0x1, Proxy_14034F770 }
    };
    auto& table = SendTable_14238A860;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptMoverTrainNode";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
