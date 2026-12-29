// @decomp-flags /GA
// Server SendTable initializer for DT_WeaponX.
#include "tier0/platform.h"

namespace Send_DT_WeaponX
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
extern "C" Table Base_1423A44F0;
extern "C" Table Base_1427CE8C0;
extern "C" Table Base_1427D21E0;
extern "C" Table Base_1427D3980;
extern "C" Table Base_1427D4100;
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140FED710();
extern "C" void Proxy_140FED670();
extern "C" void Proxy_140FED5A0();
extern "C" void Proxy_140FED7A0();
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
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        int options = flags;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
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
extern "C" Table SendTable_1427D1CD0;
}
using namespace Send_DT_WeaponX;

// @decomp va=0x140ff06f0 symbol=SendInit_DT_WeaponX status=cleaned name=SendInit_DT_WeaponX subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_WeaponX()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_WeaponX", &Base_1423A44F0, 0x0, Proxy_14034F7D0 },
        { "LocalWeaponData", &Base_1427D21E0, 0x0, Proxy_140FED710 },
        { "m_iWorldModelIndex", 0x1208, 4, 13, 0x0, nullptr },
        { "m_worldModelIndexOverride", 0x1204, 4, 13, 0x0, nullptr },
        { "m_holsterModelIndex", 0x120c, 4, 13, 0x0, nullptr },
        { "m_droppedModelIndex", 0x1210, 4, 13, 0x0, nullptr },
        { "m_ActiveState", 0x1220, 4, 2, 0x1, nullptr },
        { "m_weaponOwner", 0x11f0, 4, 24, 0x10001, Proxy_140E05E90, 0, 96 },
        { "m_nIdealSequence", 0x1214, 4, 13, 0x0, nullptr },
        { "m_IdealActivity", 0x1218, 4, 32, 0x0, nullptr },
        { "m_weaponActivity", 0x121c, 4, 32, 0x0, nullptr },
        { "m_weaponNameIndex", 0x1590, 4, 8, 0x1, nullptr },
        { "m_scriptActivated", 0x1585, 1, 1, 0x10001, Proxy_14034F770 },
        { "m_isLoadoutPickup", 0x1586, 1, 1, 0x1, Proxy_14034F770 },
        { "m_weapState", 0x1234, 4, 5, 0x1, nullptr },
        { "m_utilityEnt", 0x1588, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_allowedToUse", 0x1238, 1, 1, 0x1, Proxy_14034F770 },
        { "m_discarded", 0x1239, 1, 1, 0x1, Proxy_14034F770 },
        { "m_forcedADS", 0x123c, 4, 16, 0x0, nullptr },
        { "m_tossRelease", 0x1240, 1, 2, 0x1, Proxy_14034F770 },
        { "m_customActivity", 0x1244, 4, 32, 0x0, nullptr },
        { "m_customActivitySequence", 0x1248, 4, 13, 0x0, nullptr },
        { "m_customActivityOwner", 0x124c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_customActivityEndTime", 0x1250, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_customActivityFlags", 0x1254, 1, 6, 0x1, Proxy_14034F770 },
        { "m_playerData", &Base_1427D4100, 0x1258, Proxy_140FED670 },
        { "m_smartAmmoEnable", 0x1338, 1, 1, 0x1, Proxy_14034F770 },
        { "m_smartAmmo", &Base_1427CE8C0, 0x1340, Proxy_140FED5A0 },
        { "m_needsReloadCheck", 0x1530, 1, 1, 0x1, Proxy_14034F770 },
        { "m_needsEmptyCycleCheck", 0x1531, 1, 1, 0x1, Proxy_14034F770 },
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr },
        { "m_skinOverride", 0x1534, 4, 5, 0x1, nullptr },
        { "m_skinOverrideIsValid", 0x1538, 1, 1, 0x1, Proxy_14034F770 },
        { "predictingClientOnly", &Base_1427D3980, 0x0, Proxy_140FED7A0 },
        { "m_shouldPlayIdleAnims", 0x159c, 1, 1, 0x1, Proxy_14034F770 },
        { "m_oaActiveOverride", 0x15a0, 4, 32, 0x0, nullptr },
        { "m_bClientSideAnimation", 0xda0, 1, 1, 0x1, Proxy_14034F770 },
        { "m_chargeStartTime", 0x153c, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_chargeEndTime", 0x1540, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_sustainedDischargeEndTime", 0x1568, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_sustainedLaserCurrentSpread", 0x156c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_sustainedDischargeIsInPrimaryAttack", 0x1570, 1, 1, 0x1, Proxy_14034F770 },
        { "m_sustainedLaserNextRandomSeed", 0x1571, 1, 8, 0x1, Proxy_14034F770 },
        { "m_lastChargeFrac", 0x1544, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_modBitfieldFromPlayer", 0x1574, 4, 32, 0x1, nullptr },
        { "m_modBitfieldInternal", 0x1578, 4, 32, 0x1, nullptr },
        { "m_modBitfieldCurrent", 0x157c, 4, 32, 0x1, nullptr },
        { "m_curSharedEnergyCost", 0x1580, 4, 16, 0x1, nullptr },
        { "m_grappleWeaponNeedsDryfire", 0x1584, 1, 1, 0x1, Proxy_14034F770 },
        { "m_SequenceTransitioner", "DT_BaseAnimating" }
    };
    auto& table = SendTable_1427D1CD0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 50;
    table.name = "DT_WeaponX";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 51; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
