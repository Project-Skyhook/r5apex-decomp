// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
struct Vec3 { float x, y, z; };
extern "C" void Transform_140D00790(byte*);
extern "C" int g_Frame_14D4EA6DC;
extern "C" int g_NpcCount_1657894C0;
extern "C" byte** g_Npcs_1657894A8;
extern "C" int g_ExtraCount_1427D1458;
extern "C" byte** g_Extras_1427D1440;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);

struct Scan
{
    bool (**methods)(Scan*, byte*);
    Vec3 from, to, bounds;
    float distanceSquared;
    int frame;
    float strength;
    byte* projectile;
    byte* owner;
    int team;
};
extern "C" bool (*g_ScanMethods_1415A73D0[])(Scan*, byte*);

static FORCEINLINE Vec3& Origin(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
    return Field<Vec3>(self, 0x450);
}

// @decomp va=0x140fad340 symbol=ProjectileScan_140FAD340 status=cleaned name=ProjectileScan subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileScan_140FAD340(byte* self)
{
    if (Field<float>(self, 0x1f20) <= 0.f)
        return;
    Scan scan;
    scan.methods = g_ScanMethods_1415A73D0;
    Vec3& previous = Field<Vec3>(self, 0x11f0);
    scan.from.x = previous.x;
    scan.from.y = previous.y;
    scan.from.z = previous.z;
    Vec3& current = Origin(self);
    scan.to.x = current.x;
    scan.to.y = current.y;
    scan.to.z = current.z;
    float range = Field<float>(self, 0x1f20);
    scan.bounds.z = scan.bounds.y = scan.bounds.x = range;
    scan.distanceSquared = range * range;
    scan.frame = g_Frame_14D4EA6DC;
    scan.strength = Field<float>(self, 0x1f24);
    scan.projectile = self;
    scan.owner = Resolve(Field<unsigned>(self, 0x3a0));
    scan.team = Field<int>(self, 0x594);

    for (int i = 1; i <= Field<int>(g_WeaponGlobals_14D4EC368, 0x34); ++i)
    {
        if (i <= 0 || i > Field<int>(g_WeaponGlobals_14D4EC368, 0x34) || short(i) == -1)
            continue;
        byte* player = Field<byte*>(Field<byte*>(g_WeaponGlobals_14D4EC368, 0x78), 0x3c040 + 8 * size_t(short(i)));
        if (player && Field<int>(player, 0x6300) != 2 && !(player[0x230] & 1) && player[0x6e39]
            && !player[0x499] && !scan.methods[0](&scan, player))
            break;
    }
    byte** npc = g_NpcCount_1657894C0 > 0 ? g_Npcs_1657894A8 : nullptr;
    for (int i = 0; i < g_NpcCount_1657894C0; ++i, ++npc)
        if (!((*npc)[0x230] & 1) && !(*npc)[0x499] && !scan.methods[0](&scan, *npc))
            break;
    byte** extra = g_ExtraCount_1427D1458 ? g_Extras_1427D1440 : nullptr;
    for (int i = 0; i < g_ExtraCount_1427D1458; ++i, ++extra)
        if (!((*extra)[0x230] & 1) && !scan.methods[0](&scan, *extra))
            break;

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x10) + 0.1f;
    int tick = time == -1.f ? -1 : int(time / Field<float>(g_WeaponGlobals_14D4EC368, 0x44) + 0.5f);
    int index = FindThink_140B5CCB0(self, "PFSET");
    if (index == -1)
        index = RegisterThink_140B5CD50(self, "PFSET");
    int& next = Field<int>(Field<byte*>(self, 0x98), 32 * size_t(index) + 0x18);
    if (next != tick)
        next = tick;
    SetThinkActive_140B5D0B0(self, tick != -1);
    Vec3& pos = Origin(self);
    previous.x = pos.x;
    previous.y = pos.y;
    previous.z = pos.z;
}


