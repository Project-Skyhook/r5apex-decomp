// @decomp-flags /GA
// SendTable property initializer for DT_MovieDisplay.
#include "tier0/platform.h"

namespace Send_DT_MovieDisplay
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
extern "C" Table Base_1423A3C20;
extern "C" void Proxy_14034F7C0();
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
        if (kind == 1 || kind == 2)
        {
            name = label;
            mode = scale;
            type = kind;
            bits = nbits;
            offset = at;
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

        if (nbits == 24)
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

        encoding = nbits == 24 ? 96 : 128;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
    }
    FORCEINLINE Property(const char* label)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        table = &Base_1423A3C20;
        tableProxy = Proxy_14034F7D0;
        flags |= 0x500;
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
extern "C" Table SendTable_1423DC130;
}
using namespace Send_DT_MovieDisplay;

// @decomp va=0x140d6bb90 symbol=SendInit_DT_MovieDisplay status=cleaned name=DT_MovieDisplay::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_MovieDisplay()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_MovieDisplay" },
        { "m_bEnabled", 0xb10, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bLooping", 0xb11, 1, 1, 0x1, Proxy_14034F770 },
        { "m_szMovieFilename", 0xbac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_szGroupName", 0xc38, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_szExternalAudioFilename", 0xcc0, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_bStretchToFill", 0xb12, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bLetterbox", 0xb13, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bPausesWithClient", 0xb14, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bForcedSlave", 0xb16, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bUseCustomUVs", 0xb18, 1, 1, 0x1, Proxy_14034F770 },
        { "m_flUMin", 0xb1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flUMax", 0xb20, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flVMin", 0xb24, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flVMax", 0xb28, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_1423DC130;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 15;
    table.name = "DT_MovieDisplay";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 16; ++i)
        props[i].owner = &table;
    return 1;
}
