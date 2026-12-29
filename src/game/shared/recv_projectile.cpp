// @decomp-flags /GA
// Client RecvTable initializer for DT_Projectile.
#include "tier0/platform.h"

namespace Receive_DT_Projectile
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_140744890();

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

};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_14233A7F0;
}
using namespace Receive_DT_Projectile;

// @decomp va=0x1409e30c0 symbol=Init_DT_Projectile status=cleaned name=Init_DT_Projectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_Projectile()
{
    Recv_14233A7F0.size = 0x2800;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_cellX", 0, 0x48, 4, nullptr, 16 },
        { "m_cellY", 0, 0x4c, 4, nullptr, 16 },
        { "m_cellZ", 0, 0x50, 4, nullptr, 16 },
        { "m_localOrigin", 2, 0x54, 12, nullptr, 16 },
        { "m_localAngles", 2, 0x428, 12, nullptr, 1 },
        { "m_nModelIndex", 0, 0x60, 4, nullptr, 16 },
        { "m_CollisionGroup", 0, 0x4d8, 4 },
        { "m_PredictableID", 0, 0x764, 4, Proxy_1405A7E20 },
        { "m_hOwnerEntity", 0, 0x43c, 4, Proxy_140744890 },
        { "m_weaponDataIsSet", 0, 0x1300, 1, Proxy_1405A7E00 },
        { "m_forceAdjustToGunBarrelDisabled", 0, 0x1301, 1, Proxy_1405A7E00 },
        { "m_weaponClassIndex", 0, 0x1304, 4 },
        { "m_destructionDistance", 1, 0x1308, 4 },
        { "m_passThroughDepthTotal", 0, 0x130c, 4 },
        { "m_impactEffectTable", 0, 0x131c, 4 },
        { "m_reducedEffects", 0, 0x1320, 1, Proxy_1405A7E00 },
        { "m_modBitfield", 0, 0x1310, 4 },
        { "m_overrideMods", 0, 0x1314, 4 },
        { "m_projectileTrailIndex", 0, 0x1318, 4 },
        { "m_projectileCreationTimeServer", 9, 0x1324, 4, Proxy_1405A7B90, 8 },
        { "m_weaponSource", 0, 0x1328, 4, Proxy_140744890 },
        { "m_vecVelocity", 2, 0x41c, 12 },
        { "m_networkedFlags", 0, 0x394, 4 },
        { "m_iTeamNum", 0, 0x3f0, 4 },
        { "m_realmsBitMask", 7, 0x9e8, 8 },
    };
    InitTable_1405A7AA0(&Recv_14233A7F0, props + 1, 25, "DT_Projectile");
    return 1;
}
