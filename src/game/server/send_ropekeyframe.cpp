// @decomp-flags /GA
// SendTable property initializer for DT_RopeKeyframe.
#include "tier0/platform.h"

namespace Send_DT_RopeKeyframe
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
extern "C" Table SendTable_142388F10;
}
using namespace Send_DT_RopeKeyframe;

// @decomp va=0x140c132e0 symbol=SendInit_DT_RopeKeyframe status=cleaned name=DT_RopeKeyframe::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_RopeKeyframe()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_hStartPoint", 0xc90, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_hEndPoint", 0xc94, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_hPrevPoint", 0xc98, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_iStartAttachment", 0xc9c, 2, 8, 0x1, Proxy_14034F780 },
        { "m_iEndAttachment", 0xc9e, 2, 8, 0x1, Proxy_14034F780 },
        { "m_Slack", 0xb20, 4, 13, 0x0, nullptr },
        { "m_ropeLength", 0xb50, 4, 15, 0x1, nullptr },
        { "m_constraintIterations", 0xb54, 4, 3, 0x1, nullptr },
        { "m_ropeDampening", 0xb58, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_fLockedPoints", 0xb5c, 4, 4, 0x1, nullptr },
        { "m_lockDirectionCutoffLength", 0xb60, 4, 15, 0x1, nullptr },
        { "m_lockDirectionStrength", 0xb64, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_nChangeCount", 0xb4c, 1, 8, 0x1, Proxy_14034F770 },
        { "m_RopeFlags", 0xb10, 4, 14, 0x1, nullptr },
        { "m_nSegments", 0xb2c, 4, 4, 0x1, nullptr },
        { "m_bConstrainBetweenEndpoints", 0xb30, 1, 1, 0x1, Proxy_14034F770 },
        { "m_iRopeMaterialModelIndex", 0xb40, 4, 17, 0x0, nullptr },
        { "m_subdivStackCount", 0xb44, 4, 5, 0x1, nullptr },
        { "m_subdivSliceCount", 0xb48, 4, 4, 0x1, nullptr },
        { "m_TextureScale", 0xb28, 4, 10, 0x0, nullptr, 1, 128, 0.10000000149011612f, 10.0f, 103.33333587646484f },
        { "m_Width", 0xb24, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flScrollSpeed", 0xb6c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ropeZiplineAutoDetachDistance", 0xb70, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ziplineSagEnable", 0xb74, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineSagHeight", 0xb78, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ziplineMoveSpeedScale", 0xc70, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_wiggleFadeStartTime", 0xca0, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_wiggleEndTime", 0xca4, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_wiggleMaxLen", 0xca8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_wiggleMagnitude", 0xcac, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_wiggleSpeed", 0xcb0, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_localOrigin", 0x500554, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr },
        { "m_fadeDist", 0x5c4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_142388F10;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 40;
    table.name = "DT_RopeKeyframe";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 41; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
