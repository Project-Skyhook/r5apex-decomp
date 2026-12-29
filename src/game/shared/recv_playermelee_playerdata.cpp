// @decomp-flags /GA
// Client RecvTable initializer for DT_PlayerMelee_PlayerData.
#include "tier0/platform.h"

namespace Receive_DT_PlayerMelee_PlayerData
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
extern "C" Table Recv_142342290;
}
using namespace Receive_DT_PlayerMelee_PlayerData;

// @decomp va=0x1409de5b0 symbol=Init_DT_PlayerMelee_PlayerData status=cleaned name=Init_DT_PlayerMelee_PlayerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_PlayerMelee_PlayerData()
{
    Recv_142342290.size = 0x38;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "meleeAttackParity", 0, 0x8, 4 },
        { "attackActive", 0, 0xc, 1, Proxy_1405A7E00 },
        { "attackRecoveryShouldBeQuick", 0, 0xd, 1, Proxy_1405A7E00 },
        { "isSprintAttack", 0, 0xe, 1, Proxy_1405A7E00 },
        { "attackStartTime", 9, 0x10, 4, Proxy_1405A7B90 },
        { "attackHitEntity", 0, 0x14, 4, Proxy_140744890 },
        { "attackHitEntityTime", 9, 0x18, 4, Proxy_1405A7B90 },
        { "attackLastHitNonWorldEntity", 9, 0x1c, 4, Proxy_1405A7B90 },
        { "scriptedState", 0, 0x20, 4 },
        { "pendingMeleePress", 0, 0x24, 1, Proxy_1405A7E00 },
        { "lungeBoost", 2, 0x28, 12 },
    };
    InitTable_1405A7AA0(&Recv_142342290, props + 1, 11, "DT_PlayerMelee_PlayerData");
    return 1;
}
