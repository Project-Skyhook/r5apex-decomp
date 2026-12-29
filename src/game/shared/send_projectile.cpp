// @decomp-flags /GA
// Server SendTable initializer for DT_Projectile.
#include "tier0/platform.h"

namespace Send_DT_Projectile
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

extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" void Proxy_140CE0520();
extern "C" void Proxy_140E05FE0();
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
extern "C" Table SendTable_1427C8C10;
}
using namespace Send_DT_Projectile;

// @decomp va=0x140fa8fe0 symbol=SendInit_DT_Projectile status=cleaned name=SendInit_DT_Projectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_Projectile()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 3, 0.0f, -121121.125f, 2047.0f },
        { "m_localAngles", 0x300560, 12, 6, 0x40008, Proxy_140CE0520, 2, 2, 0.0f, 354.375f, 0.17777778208255768f },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_CollisionGroup", 0x3a4, 4, 6, 0x1, nullptr },
        { "m_PredictableID", 0x90, 4, 32, 0x1, Proxy_140E05FE0 },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_weaponDataIsSet", 0x11fc, 1, 1, 0x1, Proxy_14034F770 },
        { "m_forceAdjustToGunBarrelDisabled", 0x11fd, 1, 1, 0x1, Proxy_14034F770 },
        { "m_weaponClassIndex", 0x1200, 4, 8, 0x1, nullptr },
        { "m_destructionDistance", 0x1204, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_passThroughDepthTotal", 0x1208, 4, 32, 0x0, nullptr },
        { "m_impactEffectTable", 0x1218, 4, 8, 0x0, nullptr },
        { "m_reducedEffects", 0x121c, 1, 1, 0x1, Proxy_14034F770 },
        { "m_modBitfield", 0x120c, 4, 32, 0x1, nullptr },
        { "m_overrideMods", 0x1210, 4, 32, 0x1, nullptr },
        { "m_projectileTrailIndex", 0x1214, 4, 3, 0x1, nullptr },
        { "m_weaponSource", 0x1224, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_projectileCreationTimeServer", 0x1220, 4, 32, 0x0, nullptr, 9, 128 },
        SendVector_14034FA00("m_vecVelocity", 0x300468, 12, 512, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr },
        { "m_iTeamNum", 0x594, 4, 7, 0x1, nullptr },
        { "m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128 }
    };
    auto& table = SendTable_1427C8C10;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_Projectile";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 26; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
