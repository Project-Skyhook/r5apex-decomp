#include <intrin.h>
#include "tier0/platform.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}


struct Vector { float x, y, z; };
struct Weapon { byte pad[0x15b0]; char name[1]; };
struct Slot { Weapon* weapon; unsigned serial; byte pad[36]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x250 / 8];
        Weapon* (*AsWeapon)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin, angles;
    byte gap2[0x16b4 - 0x468];
    unsigned offhand[6];
};

extern Slot slots_14241F1A8[];
extern void SetMods_14101BAB0(Weapon*, unsigned);
extern void CalcPosition_140D00790(Entity*);
extern Entity* Spawn_140FEAFF0(const char*, unsigned, const Vector&, const Vector&, Entity*, bool, bool);
extern void Remove_140E37010(void*);
extern void SetOffhand_140CDA440(Entity*, Weapon*, int);
extern void Equip_140FFD5C0(Entity*, Entity*);
extern void Activate_14101E1E0(Weapon*);

static FORCEINLINE Weapon* GetOffhand(Entity* owner, int index)
{
    if (unsigned(index) >= 6)
        return nullptr;
    unsigned handle = owner->offhand[index];
    if (handle == 0xffffffff)
        return nullptr;
    Slot& slot = slots_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.weapon : nullptr;
}

static FORCEINLINE const Vector& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->origin;
}

static FORCEINLINE const Vector& Angles(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->angles;
}
}

// @decomp va=0x140cda4e0 symbol=GiveOffhand_140CDA4E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int GiveOffhand_140CDA4E0(Entity* self, const char* name, int index, unsigned mods)
{
    for (s64 i = 0; i < 6; ++i)
    {
        Weapon* current = GetOffhand(self, int(i));
        if (current && !Compare_140466D30(current->name, name))
        {
            if (index == i)
            {
                SetMods_14101BAB0(current, mods);
                return 0;
            }
            return 1;
        }
    }
    if (unsigned(index) < 6)
    {
        unsigned handle;
        _addcarry_u32(0, self->offhand[index], 0, &handle);
        if (handle != 0xffffffff)
        {
            unsigned serial = handle >> 16;
            u64 position;
            _addcarry_u64(0, u16(handle), 0, &position);
            Slot* slot = &slots_14241F1A8[position];
            if (slot->serial == serial && slot->weapon)
                return 2;
        }
    }

    Entity* entity = Spawn_140FEAFF0(name, mods, Origin(self), Angles(self), self, false, false);
    if (!entity)
        return 3;
    Weapon* weapon = entity->methods->AsWeapon(entity);
    if (!weapon)
    {
        Remove_140E37010(reinterpret_cast<byte*>(entity) + 0x40);
        return 4;
    }
    SetOffhand_140CDA440(self, weapon, index);
    Equip_140FFD5C0(entity, self);
    Activate_14101E1E0(weapon);
    return 0;
}
