// @decomp-flags /GA
// Server SendTable initializer for DT_WeaponX_LocalWeaponData.
#include "tier0/platform.h"

namespace Send_DT_WeaponX_LocalWeaponData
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
struct Property
{
    int type, bits;
    Table* owner;
    u64 padding;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad, mode;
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
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0)
    {
        Reset();
        if (kind == 1 || kind == 2)
        {
            name = label;
            mode = 0;
            type = kind;
            bits = 0;
            offset = at;
            size = width;
            flags = options;
            padding = 0;
            proxy = fn;
            encoding = 128;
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
            encoding = 128;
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
            encoding = 128;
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
extern "C" Table SendTable_1427D21E0;
}
using namespace Send_DT_WeaponX_LocalWeaponData;

// @decomp va=0x140ff0090 symbol=SendInit_DT_WeaponX_LocalWeaponData status=cleaned name=SendInit_DT_WeaponX_LocalWeaponData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_WeaponX_LocalWeaponData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_ammoInClip", 0x1224, 4, 10, 0x1, nullptr },
        { "m_ammoInStockpile", 0x1228, 4, 16, 0x1, nullptr },
        { "m_lifetimeShots", 0x122c, 4, 11, 0x0, nullptr },
        { "m_bInReload", 0x123a, 1, 1, 0x1, Proxy_14034F770 },
        { "m_lastPrimaryAttack", 0x11f4, 4, 32, 0x80000, nullptr, 9 },
        { "m_nextReadyTime", 0x11f8, 4, 32, 0x80000, nullptr, 9 },
        { "m_nextPrimaryAttackTime", 0x11fc, 4, 32, 0x80000, nullptr, 9 },
        { "m_attackTimeThisFrame", 0x1200, 4, 32, 0x80000, nullptr, 9 },
        { "m_nNextThinkTick", 0xc4, 4, 32, 0x0, nullptr },
        { "m_flTimeWeaponIdle", 0x1230, 4, 32, 0x80000, nullptr, 9 }
    };
    auto& table = SendTable_1427D21E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 10;
    table.name = "DT_WeaponX_LocalWeaponData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 11; ++i)
        props[i].owner = &table;
    return 1;
}
