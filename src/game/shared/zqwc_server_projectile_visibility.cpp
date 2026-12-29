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
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" byte* g_Visibility_1423A81A8;
extern "C" byte* g_Radius_14241D4D8;
struct Vec3 { float x, y, z; };
extern "C" void Spawn_140CFA810(byte*);
extern "C" void SetSource_140B62290(byte*, void*);
extern "C" void EyePosition_140BE1970(byte*, Vec3*, bool);
extern "C" void Transform_140D00790(byte*);
extern "C" void Update_140D649B0(byte*);

static FORCEINLINE Vec3& Origin(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
    return Field<Vec3>(self, 0x450);
}

// @decomp va=0x140faa330 symbol=ProjectileVisibility_140FAA330 status=cleaned name=ProjectileVisibility subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileVisibility_140FAA330(byte* self)
{
    Spawn_140CFA810(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x3a0));
    if (owner)
        SetSource_140B62290(self, Field<void*>(owner, 0xae8));
    if (Field<unsigned>(g_WeaponGlobals_14D4EC368, 0x3c) - 1 > 1 &&
        Field<int>(g_Visibility_1423A81A8, 0x6c) &&
        !Field<bool(**)(byte*)>(self, 0)[0x378 / 8](self))
    {
        bool visible = false;
        for (int i = 1; i <= Field<int>(g_WeaponGlobals_14D4EC368, 0x34); ++i)
        {
            if (i <= 0 || i > Field<int>(g_WeaponGlobals_14D4EC368, 0x34) || short(i) == -1)
                continue;
            byte* player = Field<byte*>(Field<byte*>(g_WeaponGlobals_14D4EC368, 0x78), 0x3c040 + 8 * size_t(short(i)));
            if (!player || Field<int>(player, 0x6300) == 2)
                continue;

            Vec3 eye;
            EyePosition_140BE1970(player, &eye, true);
            Vec3& pos = Origin(self);
            float x = pos.x - eye.x;
            float y = pos.y - eye.y;
            float z = pos.z - eye.z;
            float radius = Field<volatile float>(g_Radius_14241D4D8, 0x68);
            if (x*x + y*y < radius*radius)
            {
                visible = true;
                break;
            }
            Vec3& velocity = Field<Vec3>(self, 0x468);
            if (x * velocity.x + y * velocity.y + z * velocity.z < 0.f)
            {
                visible = true;
                break;
            }
        }
        if (visible)
        {
            if (Field<int>(self, 0xe8) != 4)
            {
                Field<int>(self, 0xe8) = 4;
                Update_140D649B0(self);
            }
        }
        else if (Field<int>(self, 0xe8) != 0)
        {
            Field<int>(self, 0xe8) = 0;
            Update_140D649B0(self);
        }
    }
    Vec3& pos = Origin(self);
    Vec3& previous = Field<Vec3>(self, 0x11f0);
    previous.x = pos.x;
    previous.y = pos.y;
    previous.z = pos.z;
}


