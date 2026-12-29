// @decomp-flags /GA
// Client RecvTable initializer for DT_WeaponX_PredictingClientOnly.
#include "tier0/platform.h"

namespace Receive_DT_WeaponX_PredictingClientOnly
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
extern "C" Table Base_141F303B0;
struct Prop
{
    int type, offset, flags, size, extra, bits;
    void* data;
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

    FORCEINLINE Prop(const char* label, int kind, int at, int width, Proxy fn = nullptr)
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
        if (!kind)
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
        bits = kind == 9 ? 8 : 0;
        proxy = fn;
    }

    FORCEINLINE Prop(const char* label)
    {
        Reset();
        tableProxy = Proxy_1405A8010;
        table = &Base_141F303B0;
        offset = 0;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_142345780;
}
using namespace Receive_DT_WeaponX_PredictingClientOnly;

// @decomp va=0x140a2a860 symbol=Init_DT_WeaponX_PredictingClientOnly status=cleaned name=Init_DT_WeaponX_PredictingClientOnly subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_WeaponX_PredictingClientOnly()
{
    Recv_142345780.size = 0x6440;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_lastRegenTime", 9, 0x1658, 4, Proxy_1405A7B90 },
        { "m_cooldownEndTime", 9, 0x165c, 4, Proxy_1405A7B90 },
        { "m_stockPileWasDraining", 0, 0x1660, 1, Proxy_1405A7E00 },
        { "m_weaponIsCharging", 0, 0x1661, 1, Proxy_1405A7E00 },
        { "m_weaponChargeLevelIncreasedAnimPlaying", 0, 0x1662, 1, Proxy_1405A7E00 },
        { "m_lastChargeLevel", 0, 0x1664, 4 },
        { "m_chargeEnergyDepleteStepCounter", 0, 0x1668, 4 },
        { "m_burstFireCount", 0, 0x166c, 4 },
        { "m_burstFireIndex", 0, 0x1670, 4 },
        { "m_shotCount", 0, 0x1674, 4 },
        { "m_animModelIndexPredictingClientOnly", 0, 0x16a4, 4 },
        { "m_animSequencePredictingClientOnly", 0, 0x16a8, 4 },
    };
    InitTable_1405A7AA0(&Recv_142345780, props + 1, 12, "DT_WeaponX_PredictingClientOnly");
    return 1;
}
