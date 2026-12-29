// @decomp-flags /GA
// Client RecvTable initializer for DT_WeaponX_LocalWeaponData.
#include "tier0/platform.h"

namespace Receive_DT_WeaponX_LocalWeaponData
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
        name = label;
        if (!kind)
        {
            flags = 0;
            extra = 0;
            size = width;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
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
extern "C" Table Recv_142343670;
}
using namespace Receive_DT_WeaponX_LocalWeaponData;

// @decomp va=0x140a2add0 symbol=Init_DT_WeaponX_LocalWeaponData status=cleaned name=Init_DT_WeaponX_LocalWeaponData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_WeaponX_LocalWeaponData()
{
    Recv_142343670.size = 0x6440;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_ammoInClip", 0, 0x1334, 4 },
        { "m_ammoInStockpile", 0, 0x1338, 4 },
        { "m_lifetimeShots", 0, 0x133c, 4 },
        { "m_bInReload", 0, 0x134a, 1, Proxy_1405A7E00 },
        { "m_lastPrimaryAttack", 9, 0x1304, 4, Proxy_1405A7B90 },
        { "m_nextReadyTime", 9, 0x1308, 4, Proxy_1405A7B90 },
        { "m_nextPrimaryAttackTime", 9, 0x130c, 4, Proxy_1405A7B90 },
        { "m_attackTimeThisFrame", 9, 0x1310, 4, Proxy_1405A7B90 },
        { "m_nNextThinkTick", 0, 0x50c, 4 },
        { "m_flTimeWeaponIdle", 9, 0x1340, 4, Proxy_1405A7B90 },
    };
    InitTable_1405A7AA0(&Recv_142343670, props + 1, 10, "DT_WeaponX_LocalWeaponData");
    return 1;
}
