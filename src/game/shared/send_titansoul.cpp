// @decomp-flags /GA
// Server SendTable initializer for DT_TitanSoul.
#include "tier0/platform.h"

namespace Send_DT_TitanSoul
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
extern "C" Table Base_1427D58D0;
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
    FORCEINLINE Property(const char* label)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        table = &Base_1427D58D0;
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
extern "C" Table SendTable_1427D5FC0;
}
using namespace Send_DT_TitanSoul;

// @decomp va=0x141034d90 symbol=SendInit_DT_TitanSoul status=cleaned name=SendInit_DT_TitanSoul subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_TitanSoul()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_titan", 0xd00, 4, 24, 0x1, Proxy_140E05E90 },
        { "m_shieldHealth", 0xab8, 4, 32, 0x0, nullptr },
        { "m_shieldHealthMax", 0xabc, 4, 32, 0x0, nullptr },
        { "m_lastRodeoHitTime", 0xb3c, 4, 32, 0x0, nullptr, 9 },
        { "m_stance", 0xb40, 4, 4, 0x1, nullptr },
        { "m_playerSettingsNum", 0xb48, 8, 64, 0x1, nullptr, 7 },
        { "m_doomed", 0xb50, 1, 1, 0x1, Proxy_14034F770 },
        { "m_invalidHealthBarEnt", 0xb51, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bEjecting", 0xb52, 1, 1, 0x1, Proxy_14034F770 },
        { "m_isValidRodeoTarget", 0xb53, 1, 1, 0x1, Proxy_14034F770 },
        { "m_nextCoreChargeAvailable", 0xb54, 4, 32, 0x0, nullptr, 9 },
        { "m_coreChargeExpireTime", 0xb58, 4, 32, 0x0, nullptr, 9 },
        { "m_coreChargeStartTime", 0xb5c, 4, 32, 0x0, nullptr, 9 },
        { "m_coreUseDuration", 0xb60, 4, 32, 0x0, nullptr, 9 },
        { "m_damageComboLatestUpdateTime", 0xb64, 4, 32, 0x0, nullptr, 9 },
        { "m_damageComboStartHealth", 0xb68, 4, 32, 0x0, nullptr },
        { "statuseffectsdata_soul" },
        { "m_bossPlayer", 0x620, 4, 24, 0x1, Proxy_140E05E90 },
        { "m_titanSoulScriptNetData", 0xb10, 4, 24, 0x1, Proxy_140E05E90 },
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr }
    };
    auto& table = SendTable_1427D5FC0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 20;
    table.name = "DT_TitanSoul";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 21; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
