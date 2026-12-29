// @decomp-flags /GA
// Client RecvTable initializer for DT_WeaponX.
#include "tier0/platform.h"

namespace Receive_DT_WeaponX
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_140744890();
extern "C" Table Base_1422B56A0;
extern "C" Table Base_14233FF30;
extern "C" Table Base_142343670;
extern "C" Table Base_142345780;
extern "C" Table Base_142346160;
struct Prop
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    Table* table;
    const char* name;
    byte reserved[24];
    Proxy proxy, tableProxy;
    int stride, count;
    void* owner;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, sizeof(Prop));
        count = 1;
        stride = -1;
    }

    FORCEINLINE Prop(const char* label, int kind, int at, int width, Proxy fn = nullptr, int options = 0)
    {
        Reset();
        if (!at)
        {
            flags = 0;
            size = width;
            name = label;
            type = kind;
            offset = at;
            extra = 0;
            bits = 0;
            proxy = fn;
            return;
        }
        name = label;
        if (!kind || kind == 7)
        {
            flags = 0;
            extra = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        bits = options;
        proxy = fn;
    }

    FORCEINLINE Prop(const char* label, Table* base, int at, bool isBase = false)
    {
        Reset();
        if (!isBase) name = label;
        table = base;
        offset = at;
        flags = 0;
        if (isBase) name = label;
        type = 10;
        bits = 0;
        tableProxy = Proxy_1405A8010;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_142343190;
}
using namespace Receive_DT_WeaponX;

// @decomp va=0x140a2b2b0 symbol=Init_DT_WeaponX status=cleaned name=Init_DT_WeaponX subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_WeaponX()
{
    Recv_142343190.size = 0x6440;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_WeaponX", &Base_1422B56A0, 0x0, true },
        { "LocalWeaponData", &Base_142343670, 0x0 },
        { "m_iWorldModelIndex", 0, 0x1318, 4 },
        { "m_worldModelIndexOverride", 0, 0x1314, 4 },
        { "m_holsterModelIndex", 0, 0x131c, 4 },
        { "m_droppedModelIndex", 0, 0x1320, 4 },
        { "m_ActiveState", 0, 0x1330, 4 },
        { "m_weaponOwner", 0, 0x1300, 4, Proxy_140744890 },
        { "m_nIdealSequence", 0, 0x1324, 4 },
        { "m_IdealActivity", 0, 0x1328, 4 },
        { "m_weaponActivity", 0, 0x132c, 4 },
        { "m_weaponNameIndex", 0, 0x16a0, 4 },
        { "m_scriptActivated", 0, 0x1695, 1, Proxy_1405A7E00 },
        { "m_isLoadoutPickup", 0, 0x1696, 1, Proxy_1405A7E00 },
        { "m_weapState", 0, 0x1344, 4 },
        { "m_utilityEnt", 0, 0x1698, 4, Proxy_140744890 },
        { "m_allowedToUse", 0, 0x1348, 1, Proxy_1405A7E00 },
        { "m_discarded", 0, 0x1349, 1, Proxy_1405A7E00 },
        { "m_forcedADS", 0, 0x134c, 4 },
        { "m_tossRelease", 0, 0x1350, 1, Proxy_1405A7E00 },
        { "m_customActivity", 0, 0x1354, 4 },
        { "m_customActivitySequence", 0, 0x1358, 4 },
        { "m_customActivityOwner", 0, 0x135c, 4, Proxy_140744890 },
        { "m_customActivityEndTime", 9, 0x1360, 4, Proxy_1405A7B90, 8 },
        { "m_customActivityFlags", 0, 0x1364, 1, Proxy_1405A7E00 },
        { "m_playerData", &Base_142346160, 0x1368 },
        { "m_smartAmmoEnable", 0, 0x1448, 1, Proxy_1405A7E00 },
        { "m_smartAmmo", &Base_14233FF30, 0x1450 },
        { "m_needsReloadCheck", 0, 0x1640, 1, Proxy_1405A7E00 },
        { "m_needsEmptyCycleCheck", 0, 0x1641, 1, Proxy_1405A7E00 },
        { "m_networkedFlags", 0, 0x394, 4 },
        { "m_skinOverride", 0, 0x1644, 4 },
        { "m_skinOverrideIsValid", 0, 0x1648, 1, Proxy_1405A7E00 },
        { "predictingClientOnly", &Base_142345780, 0x0 },
        { "m_shouldPlayIdleAnims", 0, 0x16ac, 1, Proxy_1405A7E00 },
        { "m_oaActiveOverride", 0, 0x16b0, 4 },
        { "m_bClientSideAnimation", 0, 0xff0, 1, Proxy_1405A7E00 },
        { "m_chargeStartTime", 9, 0x164c, 4, Proxy_1405A7B90, 8 },
        { "m_chargeEndTime", 9, 0x1650, 4, Proxy_1405A7B90, 8 },
        { "m_sustainedDischargeEndTime", 9, 0x1678, 4, Proxy_1405A7B90, 8 },
        { "m_sustainedLaserCurrentSpread", 1, 0x167c, 4 },
        { "m_sustainedDischargeIsInPrimaryAttack", 0, 0x1680, 1, Proxy_1405A7E00 },
        { "m_sustainedLaserNextRandomSeed", 0, 0x1681, 1, Proxy_1405A7E00 },
        { "m_lastChargeFrac", 1, 0x1654, 4 },
        { "m_modBitfieldFromPlayer", 0, 0x1684, 4 },
        { "m_modBitfieldInternal", 0, 0x1688, 4 },
        { "m_modBitfieldCurrent", 0, 0x168c, 4 },
        { "m_curSharedEnergyCost", 0, 0x1690, 4 },
        { "m_grappleWeaponNeedsDryfire", 0, 0x1694, 1, Proxy_1405A7E00 },
    };
    InitTable_1405A7AA0(&Recv_142343190, props + 1, 49, "DT_WeaponX");
    return 1;
}
