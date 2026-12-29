// Networked entity SendTable initializers.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <string.h>

// --- send_basegrenade ---
namespace detail_send_basegrenade
{
// DT_BaseGrenade SendTable initializer


namespace Send_DT_BaseGrenade_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" Table Base_1427C8C10;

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1423710E0;
} // namespace Send_DT_BaseGrenade_W11

using namespace Send_DT_BaseGrenade_W11;

// @decomp va=0x140b63350 symbol=SendInit_DT_BaseGrenade status=cleaned name=sub_140b63350 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseGrenade()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_BaseGrenade", &Base_1427C8C10, 0x0, 0x500 },
        { "m_DmgRadius", 0x24a4, 4, 4, 0x10, nullptr, 1, 128, 63.9375f, 1023.0f, 0.015640274f },
        { "m_doesExplode", 0x24a1, 1, 1, 0x1, Proxy_14034F770 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_baseTakeDamage", 0x4a4, 1, 3, 0x1, Proxy_14034F770 },
        { "m_invulnerableToDamageCount", 0x4a8, 4, 32, 0x1, nullptr },
        { "m_cloakEndTime", 0x104, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInEndTime", 0x108, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_cloakFadeOutStartTime", 0x10c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInDuration", 0x110, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerAmount", 0x114, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerEndTime", 0x118, 4, 32, 0x0, nullptr, 9, 128 },
        SendVector_14034FA00("m_ziplineGrenadeExpectedEndPosition", 0x2530, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128)
    };
    Table& table = SendTable_1423710E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 17;
    table.name = "DT_BaseGrenade";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 18; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_basegrenade

// --- send_collisionproperty ---
namespace detail_send_collisionproperty
{
// DT_CollisionProperty SendTable initializer


namespace Send_DT_CollisionProperty_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_140B71E90();
extern "C" void Proxy_140B71EA0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();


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
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_14236ECA0;
} // namespace Send_DT_CollisionProperty_W11

using namespace Send_DT_CollisionProperty_W11;

// @decomp va=0x140b71eb0 symbol=SendInit_DT_CollisionProperty status=cleaned name=sub_140b71eb0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_CollisionProperty()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendVector_14034FA00("m_vecMins", 0x100010, 12, 0, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vecMaxs", 0x10001c, 12, 0, 0x4, 0.0f, -121121.125f, nullptr, 128),
        { "m_nSolidType", 0x2c, 1, 4, 0x1, Proxy_140B71E90 },
        { "m_usSolidFlags", 0x28, 4, 21, 0x1, Proxy_140B71EA0 },
        { "m_nSurroundType", 0x34, 1, 4, 0x1, Proxy_14034F770 },
        { "m_triggerBloat", 0x2d, 1, 8, 0x1, Proxy_14034F770 },
        { "m_collisionDetailLevel", 0x2e, 1, 2, 0x1, Proxy_14034F770 },
        SendVector_14034FA00("m_vecSpecifiedSurroundingMins", 0x100040, 12, 0, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vecSpecifiedSurroundingMaxs", 0x10004c, 12, 0, 0x4, 0.0f, -121121.125f, nullptr, 128)
    };
    Table& table = SendTable_14236ECA0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 9;
    table.name = "DT_CollisionProperty";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 10; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_collisionproperty

// --- send_effectdata ---
namespace detail_send_effectdata
{
// DT_EffectData SendTable initializer


namespace Send_DT_EffectData_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();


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
            size = width;
            bits = nbits;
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" void Proxy_140E05E90();
extern "C" Table SendTable_14236CF60;
} // namespace Send_DT_EffectData_W11

using namespace Send_DT_EffectData_W11;

// @decomp va=0x140b856e0 symbol=SendInit_DT_EffectData status=cleaned name=sub_140b856e0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_EffectData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_vOrigin.x", 0x0, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vOrigin.y", 0x4, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vOrigin.z", 0x8, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.x", 0xc, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.y", 0x10, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vStart.z", 0x14, 4, 19, 0x0, nullptr, 1, 128, -65536.0f, 65536.0f, 3.9999924f },
        { "m_vAngles", 0x24, 12, 7, 0x40008, Proxy_14034F6E0, 2, 128, 0.0f, 357.1875f, 0.35555556f },
        { "m_vNormal", 0x18, 12, 0, 0x20, nullptr, 2, 128, 0.0f, -121121.125f, 0.0f },
        { "m_effectFlags", 0x30, 4, 11, 0x1, nullptr },
        { "m_flMagnitude", 0x40, 4, 12, 0x8, nullptr, 1, 128, 0.0f, 1022.75024f, 4.00391f },
        { "m_flScale", 0x3c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_nAttachmentIndex", 0x48, 4, 8, 0x0, nullptr },
        { "m_attachmentIndexForViewmodel", 0x4c, 4, 8, 0x0, nullptr },
        { "m_nSurfaceProp", 0x50, 1, 8, 0x1, Proxy_14034F770 },
        { "m_iEffectName", 0x84, 4, 10, 0x1, nullptr },
        { "m_nDamageType", 0x54, 4, 32, 0x1, nullptr },
        { "m_sharedInt32_A", 0x60, 4, 20, 0x1, nullptr },
        { "m_effectEntHandle", 0x34, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_otherEntHandle", 0x38, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nOtherEntIndex", 0x58, 4, 14, 0x1, nullptr },
        { "m_sharedInt32_B", 0x64, 4, 32, 0x1, nullptr },
        { "m_iImpactEffectTableIndex", 0x68, 4, 9, 0x0, nullptr },
        { "m_nColor", 0x6c, 1, 8, 0x1, Proxy_14034F770 },
        { "m_flRadius", 0x44, 4, 10, 0x8, nullptr, 1, 128, 0.0f, 1022.001f, 1.0009775f },
        { "m_persistentWeaponEffect", 0x80, 1, 1, 0x1, Proxy_14034F770 }
    };
    Table& table = SendTable_14236CF60;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_EffectData";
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
} // namespace detail_send_effectdata

// --- send_infotarget ---
namespace detail_send_infotarget
{
// DT_InfoTarget SendTable initializer


namespace Send_DT_InfoTarget_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140CE0520();
extern "C" void Proxy_140CE0A30();
extern "C" void Proxy_140E06000();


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
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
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
extern "C" Table SendTable_1423496B0;
} // namespace Send_DT_InfoTarget_W11

using namespace Send_DT_InfoTarget_W11;

// @decomp va=0x140b6fc70 symbol=SendInit_DT_InfoTarget status=cleaned name=sub_140b6fc70 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_InfoTarget()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f },
        { "m_localAngles", 0x300560, 12, 17, 0x40008, Proxy_140CE0520, 2, 1, 0.0f, 359.99725f, 364.0889f },
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "m_iTeamNum", 0x594, 4, 7, 0x1, nullptr },
        { "m_iName", 0x238, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr },
        { "m_instanceNameIndex", 0x244, 4, 12, 0x1, nullptr },
        { "m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128 },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_firstChildEntityLink", 0xac0, 4, 14, 0x1, nullptr },
        { "m_firstParentEntityLink", 0xac4, 4, 14, 0x1, nullptr }
    };
    Table& table = SendTable_1423496B0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 18;
    table.name = "DT_InfoTarget";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 19; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_infotarget

// --- send_infotargetgravity ---
namespace detail_send_infotargetgravity
{
// DT_InfoTargetGravity SendTable initializer


namespace Send_DT_InfoTargetGravity_W11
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
extern "C" Table Base_1423496B0;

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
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
extern "C" Table SendTable_142372460;
} // namespace Send_DT_InfoTargetGravity_W11

using namespace Send_DT_InfoTargetGravity_W11;

// @decomp va=0x140b70810 symbol=SendInit_DT_InfoTargetGravity status=cleaned name=sub_140b70810 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_InfoTargetGravity()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_InfoTargetGravity", &Base_1423496B0, 0x0, 0x500 },
        { "m_gravityDirectionType", 0xb10, 4, 32, 0x0, nullptr },
        { "m_gravityPair", 0xb18, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
    };
    Table& table = SendTable_142372460;
    table.flags &= ~3;
    table.data = nullptr;
    table.name = "DT_InfoTargetGravity";
    table.precalc = nullptr;
    table.state = 0;
    table.storage[0] = 0;
    table.storage[1] = 0;
    table.storage[2] = 0;
    table.storage[3] = 0;
    table.storage[4] = 0;
    table.storage[5] = 0;
    props[1].owner = &table;
    props[2].owner = &table;
    props[3].owner = &table;
    table.properties = props + 1;
    table.count = 3;
    table.index = -1;
    return 1;
}
} // namespace detail_send_infotargetgravity

// --- send_tescriptparticlesystem ---
namespace detail_send_tescriptparticlesystem
{
// DT_TEScriptParticleSystem SendTable initializer


namespace Send_DT_TEScriptParticleSystem_W11
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" Table Base_1423A0940;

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
            size = width;
            bits = nbits;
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_14234B120;
} // namespace Send_DT_TEScriptParticleSystem_W11

using namespace Send_DT_TEScriptParticleSystem_W11;

// @decomp va=0x140b804a0 symbol=SendInit_DT_TEScriptParticleSystem status=cleaned name=sub_140b804a0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_TEScriptParticleSystem()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_TEScriptParticleSystem", &Base_1423A0940, 0x0, 0x500 },
        { "m_effectIndex", 0x18, 4, 11, 0x0, nullptr },
        SendVector_14034FA00("m_origin", 0x10001c, 12, 4294967295, 0x2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_controlPoint1", 0x100034, 12, 4294967295, 0x2, 0.0f, -121121.125f, nullptr, 128),
        { "m_angles", 0x100028, 12, 13, 0x40008, Proxy_14034F6E0, 2, 128, 0.0f, 359.95605f, 22.755556f }
    };
    Table& table = SendTable_14234B120;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 5;
    table.name = "DT_TEScriptParticleSystem";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 6; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_tescriptparticlesystem

// --- send_baseviewmodel ---
namespace detail_send_baseviewmodel
{
// DT_BaseViewModel SendTable initializer


namespace Send_DT_BaseViewModel_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F790();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" Table Base_1423A5710;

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
        memset(this, 0, 128);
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1423491A0;
} // namespace Send_DT_BaseViewModel_W12

using namespace Send_DT_BaseViewModel_W12;

// @decomp va=0x140b6aa10 symbol=SendInit_DT_BaseViewModel status=cleaned name=sub_140b6aa10 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseViewModel()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_flModelScale", 0xb44, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_hWeapon", 0x15b8, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nBody", 0xb34, 4, 32, 0x0, nullptr },
        { "m_animSequence", 0xfe0, 4, 12, 0x1, nullptr },
        { "m_animModelIndex", 0xfe8, 4, 13, 0x0, nullptr },
        { "m_animStartTime", 0xfec, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_animStartCycle", 0xff0, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 1.0f, 1023.0f },
        { "m_animPlaybackRate", 0xff4, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 128.0f, 7.9921875f },
        { "m_bSequenceFinished", 0xcf4, 1, 1, 0x1, Proxy_14034F770 },
        { "m_animFrozen", 0xff8, 1, 1, 0x1, Proxy_14034F770 },
        { "m_isAdsTransition", 0x15b6, 1, 1, 0x1, Proxy_14034F770 },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_viewModelOwner", 0x15b0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        SendArray_140350190("m_tracerAttachments", 0x15bc, 4, 2, Property("m_tracerAttachments", 0x15bc, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_tracerAttachmentsScoped", 0x15c4, 4, 2, Property("m_tracerAttachmentsScoped", 0x15c4, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        { "m_nNewSequenceParity", 0xda4, 4, 4, 0x1, nullptr },
        { "m_nResetEventsParity", 0xda8, 4, 4, 0x1, nullptr },
        { "m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770 },
        { "m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790 },
        { "m_projectileIsVisible", 0x15b4, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bBlockEventLayer", 0x15b5, 1, 1, 0x1, Proxy_14034F770 },
        SendArray_140350190("m_animOverlayIsActive", 0x13b5, 1, 9, Property("m_animOverlayIsActive", 0x13b5, 1, 1, 0x1, Proxy_14034F770, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayModelIndex", 0x13c0, 4, 9, Property("m_animOverlayModelIndex", 0x13c0, 4, 13, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlaySequence", 0x13e4, 4, 9, Property("m_animOverlaySequence", 0x13e4, 4, 12, 0x1, nullptr, 0, 10), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartTime", 0x142c, 4, 9, Property("m_animOverlayStartTime", 0x142c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartCycle", 0x1450, 4, 9, Property("m_animOverlayStartCycle", 0x1450, 4, 10, 0x0, nullptr, 1, 10, 0.0f, 1.0f, 1023.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayPlaybackRate", 0x1474, 4, 9, Property("m_animOverlayPlaybackRate", 0x1474, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayWeight", 0x1498, 4, 9, Property("m_animOverlayWeight", 0x1498, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayOrder", 0x14bc, 4, 9, Property("m_animOverlayOrder", 0x14bc, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayAnimTime", 0x14e0, 4, 9, Property("m_animOverlayAnimTime", 0x14e0, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeInDuration", 0x1504, 4, 9, Property("m_animOverlayFadeInDuration", 0x1504, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeOutDuration", 0x1528, 4, 9, Property("m_animOverlayFadeOutDuration", 0x1528, 4, 0, 0x4, nullptr, 1, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_overlayEventParity", 0x13ac, 1, 9, Property("m_overlayEventParity", 0x13ac, 1, 4, 0x1, Proxy_14034F770, 0, 128), Proxy_14034F7D0, 128),
        { "overlay_vars", &Base_1423A5710, 0x0, 0x500 }
    };
    Table& table = SendTable_1423491A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 35;
    table.name = "DT_BaseViewModel";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 36; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_baseviewmodel

// --- send_beam ---
namespace detail_send_beam
{
// DT_Beam SendTable initializer


namespace Send_DT_Beam_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F790();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_140B6CED0();
extern "C" Table Base_142370080;

static FORCEINLINE int NumBitsForSignedCount(unsigned int n)
{
    int bits = 0;
    while (n)
    {
        ++bits;
        n >>= 1;
    }
    bits += 1;
    return bits <= 0 ? 32 : bits;
}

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
        memset(this, 0, 128);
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        int f = flags | options;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        if (fn == Proxy_14034F7D0)
            f |= 0x400;
        flags = f;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_142373F90;
} // namespace Send_DT_Beam_W12

using namespace Send_DT_Beam_W12;

// @decomp va=0x140b6cfc0 symbol=SendInit_DT_Beam status=cleaned name=sub_140b6cfc0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_Beam()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_nBeamType", 0xb2c, 4, NumBitsForSignedCount(3), 0x1, nullptr },
        { "m_nBeamFlags", 0xb30, 4, 17, 0x1, nullptr },
        { "m_nNumBeamEnts", 0xb24, 4, 5, 0x1, nullptr },
        SendArray_140350190("m_hAttachEntity", 0xb34, 4, 10, Property("m_hAttachEntity", 0xb34, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("m_nAttachIndex", 0xb5c, 4, 10, Property("m_nAttachIndex", 0xb5c, 4, 5, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        { "m_nHaloIndex", 0xb28, 4, 16, 0x1, nullptr },
        { "m_fHaloScale", 0xb90, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_fWidth", 0xb84, 4, 10, 0x10, nullptr, 1, 128, 0.09990235f, 102.3f, 10.009774f },
        { "m_fEndWidth", 0xb88, 4, 10, 0x10, nullptr, 1, 128, 0.09990235f, 102.3f, 10.009774f },
        { "m_fFadeLength", 0xb8c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_fAmplitude", 0xb94, 4, 8, 0x8, nullptr, 1, 128, 0.0f, 63.75f, 4.0f },
        { "m_fStartFrame", 0xb98, 4, 8, 0x8, nullptr, 1, 128, 0.0f, 255.0f, 1.0f },
        { "m_fSpeed", 0xb9c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 100.0f, 2.55f },
        { "m_nRenderFX", 0xdc, 1, 8, 0x1, Proxy_14034F770 },
        { "m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770 },
        { "m_flFrameRate", 0xb10, 4, 10, 0x10, nullptr, 1, 128, -24.951172f, 25.0f, 20.48f },
        { "m_flHDRColorScale", 0xb14, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_flFrame", 0xba0, 4, 20, 0x8, nullptr, 1, 128, 0.0f, 255.99976f, 4096.0f },
        { "m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790 },
        { "m_clrRenderFriendly", 0xb18, 4, 32, 0x1, Proxy_14034F790 },
        { "m_nClipStyle", 0xba4, 4, 3, 0x1, nullptr },
        SendVector_14034FA00("m_vecEndPos", 0x100ba8, 12, 4294967295, 0x2, 0.0f, -121121.125f, nullptr, 128),
        { "m_iTeamNum", 0x594, 4, 32, 0x0, nullptr },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        SendVector_14034FA00("m_localOrigin", 0x500554, 12, 19, 0x0, -65536.0f, 65536.0f, nullptr, 128),
        { "moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr },
        { "m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr },
        { "m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr },
        { "beampredictable_id", &Base_142370080, 0x0, 0x0, Proxy_140B6CED0 }
    };
    Table& table = SendTable_142373F90;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 33;
    table.name = "DT_Beam";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 34; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_beam

// --- send_cpropdoor ---
namespace detail_send_cpropdoor
{
// DT_CPropDoor SendTable initializer


namespace Send_DT_CPropDoor_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_140CE0520();
extern "C" void Proxy_140CE0690();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" Table Base_1423A5C20;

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        int f = flags | options;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        if (fn == Proxy_14034F7D0)
            f |= 0x400;
        flags = f;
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
extern "C" Table SendTable_142372FF0;
} // namespace Send_DT_CPropDoor_W12

using namespace Send_DT_CPropDoor_W12;

// @decomp va=0x140b78f20 symbol=SendInit_DT_CPropDoor status=cleaned name=sub_140b78f20 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_CPropDoor()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32 },
        { "m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f },
        { "m_localAngles", 0x300560, 12, 17, 0x40008, Proxy_140CE0520, 2, 1, 0.0f, 359.99725f, 364.0889f },
        { "m_closedAngle", 0x1360, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_angle", 0x1364, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startAngle", 0x1368, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startAngleVel", 0x136c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_startMoveTime", 0x1370, 4, 32, 0x80000, nullptr, 9, 128 },
        { "m_isLocked", 0x1374, 1, 1, 0x1, Proxy_14034F770 },
        { "m_oppositeDoor", 0x1378, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_interactingPlayer", 0x13c8, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_interactingPlayerWantsOpen", 0x13cc, 1, 1, 0x1, Proxy_14034F770 },
        { "m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780 },
        { "m_fEffects", 0xc8, 4, 16, 0x1, nullptr },
        { "m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr },
        { "m_usableType", 0x624, 4, 21, 0x1, nullptr },
        { "m_nSkin", 0xb2c, 4, 10, 0x0, nullptr },
        { "m_skinMod", 0xb30, 2, 16, 0x0, Proxy_14034F780 },
        { "HighlightSettings", &Base_1423A5C20, 0x0, 0x0, Proxy_140CE0690 }
    };
    Table& table = SendTable_142372FF0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 21;
    table.name = "DT_CPropDoor";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 22; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_cpropdoor

// --- send_minimapbaseentitydata ---
namespace detail_send_minimapbaseentitydata
{
// DT_MinimapBaseEntityData SendTable initializer


namespace Send_DT_MinimapBaseEntityData_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();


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
        memset(this, 0, 128);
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_14236F520;
} // namespace Send_DT_MinimapBaseEntityData_W12

using namespace Send_DT_MinimapBaseEntityData_W12;

// @decomp va=0x140b60ac0 symbol=SendInit_DT_MinimapBaseEntityData status=cleaned name=sub_140b60ac0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_MinimapBaseEntityData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("visibilityDefaultFlag", 0x8, 8, 4, Property("visibilityDefaultFlag", 0x8, 8, 64, 0x1, nullptr, 7, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("visibilityShowFlag", 0x28, 8, 4, Property("visibilityShowFlag", 0x28, 8, 64, 0x1, nullptr, 7, 128), Proxy_14034F7D0, 128),
        { "flags", 0x48, 4, 4, 0x1, nullptr },
        { "zOrder", 0x4c, 4, 8, 0x1, nullptr },
        { "customState", 0x50, 4, 8, 0x1, nullptr },
        { "objectScale", 0x54, 4, 0, 0x4, nullptr, 1, 128 }
    };
    Table& table = SendTable_14236F520;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 6;
    table.name = "DT_MinimapBaseEntityData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 7; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_minimapbaseentitydata

// --- send_playerdecoy ---
namespace detail_send_playerdecoy
{
// DT_PlayerDecoy SendTable initializer


namespace Send_DT_PlayerDecoy_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" Table Base_1423A44F0;

static FORCEINLINE int NumBitsForSignedCount(unsigned int n)
{
    int bits = 0;
    while (n)
    {
        ++bits;
        n >>= 1;
    }
    bits += 1;
    return bits <= 0 ? 32 : bits;
}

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" Table SendTable_1423922D0;
} // namespace Send_DT_PlayerDecoy_W12

using namespace Send_DT_PlayerDecoy_W12;

// @decomp va=0x140bd8a20 symbol=SendInit_DT_PlayerDecoy status=cleaned name=sub_140bd8a20 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerDecoy()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_PlayerDecoy", &Base_1423A44F0, 0x0, 0x500 },
        { "m_currentState", 0x11f0, 4, NumBitsForSignedCount(7), 0x1, nullptr },
        { "m_decoyFlags", 0x11f4, 4, 11, 0x1, nullptr },
        { "m_lastPulseTime", 0x11f8, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_currentClass", 0x1200, 8, 64, 0x20001, nullptr, 7, 128 },
        { "m_classModsActive", 0x1208, 8, 64, 0x1, nullptr, 7, 128 },
        { "m_iHealth", 0x48c, 4, 20, 0x0, nullptr },
        { "m_iMaxHealth", 0x488, 4, 20, 0x0, nullptr },
        { "m_cloakEndTime", 0x104, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInEndTime", 0x108, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_cloakFadeOutStartTime", 0x10c, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFadeInDuration", 0x110, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerAmount", 0x114, 4, 0, 0x4, nullptr, 1, 128 },
        { "m_cloakFlickerEndTime", 0x118, 4, 32, 0x0, nullptr, 9, 128 },
        { "m_nameVisibilityFlags", 0x100, 4, 4, 0x1, nullptr }
    };
    Table& table = SendTable_1423922D0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 15;
    table.name = "DT_PlayerDecoy";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 16; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_playerdecoy

// --- send_tescriptparticlesystemonentity ---
namespace detail_send_tescriptparticlesystemonentity
{
// DT_TEScriptParticleSystemOnEntity SendTable initializer


namespace Send_DT_TEScriptParticleSystemOnEntity_W12
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" Table Base_1423A0940;

static FORCEINLINE int NumBitsForCount(unsigned int n)
{
    int bits = 0;
    while (n)
    {
        ++bits;
        n >>= 1;
    }
    return bits <= 0 ? 32 : bits;
}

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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        if (fn == Proxy_14034F7D0)
            flags |= options | 0x400;
        else
            flags |= options;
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
extern "C" Table SendTable_14236FB70;
} // namespace Send_DT_TEScriptParticleSystemOnEntity_W12

using namespace Send_DT_TEScriptParticleSystemOnEntity_W12;

// @decomp va=0x140b808b0 symbol=SendInit_DT_TEScriptParticleSystemOnEntity status=cleaned name=sub_140b808b0 subsys=particles
extern "C" DECOMP_NOINLINE int SendInit_DT_TEScriptParticleSystemOnEntity()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_TEScriptParticleSystemOnEntity", &Base_1423A0940, 0x0, 0x500 },
        { "m_effectIndex", 0x18, 4, 11, 0x0, nullptr },
        { "m_ent", 0x1c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_attachType", 0x20, 4, NumBitsForCount(0x38), 0x1, nullptr },
        { "m_attachmentIndex", 0x24, 4, 9, 0x0, nullptr },
        { "m_attachType2", 0x28, 4, NumBitsForCount(0x38), 0x1, nullptr },
        { "m_attachmentIndex2", 0x2c, 4, 9, 0x0, nullptr }
    };
    Table& table = SendTable_14236FB70;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 7;
    table.name = "DT_TEScriptParticleSystemOnEntity";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 8; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace detail_send_tescriptparticlesystemonentity

