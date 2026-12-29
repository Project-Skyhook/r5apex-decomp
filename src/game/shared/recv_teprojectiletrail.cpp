// @decomp-flags /GA
// Client RecvTable initializer for DT_TEProjectileTrail.
#include "tier0/platform.h"

namespace Receive_DT_TEProjectileTrail
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" Table Base_141F1EAB0;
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
        table = &Base_141F1EAB0;
        offset = 0;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_14233F8F0;
}
using namespace Receive_DT_TEProjectileTrail;

// @decomp va=0x1409e7840 symbol=Init_DT_TEProjectileTrail status=cleaned name=Init_DT_TEProjectileTrail subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_TEProjectileTrail()
{
    Recv_14233F8F0.size = 0x58;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_TEProjectileTrail" },
        { "m_owner", 0, 0x28, 4, Proxy_140744890 },
        { "m_startPos", 2, 0x2c, 12 },
        { "m_endPos", 2, 0x38, 12 },
        { "m_weaponClassIndex", 0, 0x44, 4 },
        { "m_modBitfield", 0, 0x48, 4 },
        { "m_projectileTrailIndex", 0, 0x4c, 4 },
        { "m_impactEffectTable", 0, 0x50, 4 },
    };
    InitTable_1405A7AA0(&Recv_14233F8F0, props + 1, 8, "DT_TEProjectileTrail");
    return 1;
}
