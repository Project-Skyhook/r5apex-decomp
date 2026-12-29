// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sv_world_ops_ga.cpp ---
namespace ag_u0 {
// Server SendTable serializer initialization for DT_BaseCombatCharacter.

namespace Send_DT_BaseCombatCharacter
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140CD2770();
extern "C" void Proxy_140E05E90();
extern "C" Table Base_14239FCD0;
extern "C" Table Table_14239F750;
extern "C" Table Table_14236F520;
extern "C" Table SendTable_1423A0390;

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

    FORCEINLINE Property() {}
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
    struct TArr1 {};
    FORCEINLINE Property(TArr1, const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128)
    {
        Reset();
        name = label;
        count = 1;
        stride = -1;
        index = -1;
        type = kind;
        bits = nbits;
        size = width;
        flags = options;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        encoding = codec;
        offset = at;
    }
    struct TSubDT {};
    FORCEINLINE Property(TSubDT, const char* label, Table* base, int at)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        flags |= 0x100;
        name = label;
        index = -1;
        table = base;
        type = 10;
        offset = at;
        tableProxy = Proxy_14034F7D0;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at = 0, int options = 0, Proxy dtProxy = Proxy_14034F7D0)
    {
        Reset();
        int f = flags;
        name = label;
        count = 1;
        table = base;
        stride = -1;
        index = -1;
        type = 10;
        offset = at;
        tableProxy = dtProxy;
        encoding = 128;
        if (options)
            f |= options;
        if (dtProxy == Proxy_14034F7D0 || dtProxy == Proxy_14034F7E0)
            f |= 0x100;
        int f2 = f | 0x400;
        flags = (dtProxy != Proxy_14034F7D0) ? f : f2;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, const Property*, Proxy, byte);
} // namespace Send_DT_BaseCombatCharacter

using namespace Send_DT_BaseCombatCharacter;

// @decomp va=0x140cd27f0 symbol=SendInit_DT_BaseCombatCharacter status=cleaned name=DT_BaseCombatCharacter::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseCombatCharacter()
{
    __declspec(align(16)) Property argument;
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("DT_BaseCombatCharacter", &Base_14239FCD0, 0x0, 0x500, Proxy_14034F7D0),
        Property("bcc_localdata", &Table_14239F750, 0x0, 0x0, Proxy_140CD2770),
        SendArray_140350190("m_selectedWeapons", 0x16d8, 1, 2, &(argument = Property("m_selectedWeapons", 0x16d8, 1, 8, 0x0, Proxy_14034F770, 0, 128)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_latestPrimaryWeapons", 0x16dc, 4, 2, &(argument = Property("m_latestPrimaryWeapons", 0x16dc, 4, 24, 0x1, Proxy_140E05E90, 0, 96)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_latestPrimaryWeaponsIndexZeroOrOne", 0x16e4, 4, 2, &(argument = Property("m_latestPrimaryWeaponsIndexZeroOrOne", 0x16e4, 4, 24, 0x1, Proxy_140E05E90, 0, 96)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_latestNonOffhandWeapons", 0x16ec, 1, 2, &(argument = Property("m_latestNonOffhandWeapons", 0x16ec, 1, 8, 0x0, Proxy_14034F770, 0, 128)), Proxy_14034F7D0, 128),
        Property("m_lastCycleSlot", 0x16f4, 1, 9, 0x0, Proxy_14034F770, 0, 128),
        SendArray_140350190("m_weaponGettingSwitchedOut", 0x16f8, 4, 2, &(argument = Property("m_weaponGettingSwitchedOut", 0x16f8, 4, 24, 0x1, Proxy_140E05E90, 0, 96)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_showActiveWeapon3p", 0x1700, 1, 2, &(argument = Property("m_showActiveWeapon3p", 0x1700, 1, 1, 0x1, Proxy_14034F770, 0, 128)), Proxy_14034F7D0, 128),
        Property("m_contextAction", 0x17fc, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_weaponPermission", 0x1704, 4, 3, 0x1, nullptr, 0, 128),
        Property("m_weaponDelayEnableTime", 0x1708, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_weaponDisabledFlags", 0x170c, 1, 2, 0x1, Proxy_14034F770, 0, 128),
        Property("m_hudInfo_visibilityTestAlwaysPasses", 0x170d, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_weaponDisabledInScript", 0x170e, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr, 0, 128),
        Property("m_nameVisibilityFlags", 0x100, 4, 4, 0x1, nullptr, 0, 128),
        Property("m_lastFiredTime", 0x15c0, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_lastFiredWeapon", 0x15c4, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_raiseFromMeleeEndTime", 0x15c8, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_sharedEnergyCount", 0x15d8, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_sharedEnergyTotal", 0x15dc, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_sharedEnergyLockoutThreshold", 0x15e0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_lastSharedEnergyRegenTime", 0x15e4, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_sharedEnergyRegenRate", 0x15e8, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_sharedEnergyRegenDelay", 0x15ec, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_lastSharedEnergyTakeTime", 0x15f0, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_phaseShiftTimeStart", 0x15b4, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_phaseShiftTimeEnd", 0x15b8, 4, 32, 0x0, nullptr, 9, 128),
        Property(Property::TSubDT(), "m_minimapData", &Table_14236F520, 0xa60),
        Property("m_cloakEndTime", 0x104, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_cloakFadeInEndTime", 0x108, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_cloakFadeOutStartTime", 0x10c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_cloakFadeInDuration", 0x110, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_cloakFlickerAmount", 0x114, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_cloakFlickerEndTime", 0x118, 4, 32, 0x0, nullptr, 9, 128),
        SendVector_14034FA00("m_deathVelocity", 0x4b0, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_vecViewOffset.x", 0x30056c, 4, 10, 0x10008, nullptr, 1, 128, -128.0f, 127.75f, 4.0f),
        Property("m_vecViewOffset.y", 0x300570, 4, 10, 0x10008, nullptr, 1, 128, -128.0f, 127.75f, 4.0f),
        Property("m_vecViewOffset.z", 0x300574, 4, 11, 0x10008, nullptr, 1, 128, 0.0f, 255.875f, 8.0f),
        Property("m_targetInfoIconName", 0x5908, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
    };
    auto& table = SendTable_1423A0390;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 41;
    table.name = "DT_BaseCombatCharacter";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 42; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace ag_u0

// --- Merged from sv_world_ops_ga_2.cpp ---
namespace ag_u1 {
// Server and world thread-safe local static initializer.

namespace AgW2iTlsStat
{
struct InvalidId
{
    u16 val;
    InvalidId()
    {
        val = static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(0xffff)));
    }
};
} // namespace AgW2iTlsStat

extern "C" {

// @decomp va=0x140c73030 size=91 status=cleaned symbol=Server_GetInvalidId_140C73030
DECOMP_NOINLINE u16 Server_GetInvalidId_140C73030()
{
    static AgW2iTlsStat::InvalidId s_val;
    return s_val.val;
}

} // extern "C"
} // namespace ag_u1
