// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerProjectileDamage
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};
struct Vector {float x,y,z;};
struct Entry {Entity* entity; unsigned serial; byte pad[36];};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" float powf(float,float);
extern "C" float RangeDamage_140C38490(int,Entity*,Entity*,Entity*,float);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle>>16) ? entry.entity : nullptr;
}

static FORCEINLINE float Power(float scale, int count)
{
    return count == 2 ? scale*scale : powf(scale,float(count));
}

static FORCEINLINE float BaseDamage(int type, Entity* target, Entity* info, Entity* mods)
{
    float damage;
    Entity* data = mods ? mods : &info->Field<Entity>(0x1300);
    using Classify = int(*)(Entity*);
    int group = target ? target->Field<Classify*>(0)[0x470/8](target) : 0;
    damage = -1.f;
    if (type == 2)
    {
        if (group == 1)
            damage = float(data->Field<int>(0xf28));
        if (damage < 0.f)
            damage = float(data->Field<int>(0xf24));
    }
    if (group == 1 && damage < 0.f)
        damage = float(data->Field<int>(0xf20));
    if (damage < 0.f)
        damage = float(data->Field<int>(0xf1c));
    return damage;
}

// @decomp va=0x140fac400 symbol=ProjectileDamage_140FAC400 status=cleaned name=ProjectileDamage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ProjectileDamage_140FAC400(Entity* self, Entity* target, const Vector* pos)
{
    if (target && target->Field<bool>(0x4ac))
        if (auto parent = Resolve(target->Field<unsigned>(0x310)))
            target = parent;
    Entity* owner = Resolve(self->Field<unsigned>(0x3a0));
    float x = pos->x - self->Field<float>(0x238c);
    float y = pos->y - self->Field<float>(0x2390);
    float z = pos->z - self->Field<float>(0x2394);
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    Entity* mods = self->Field<bool>(0x2388) ? &self->Field<Entity>(0x1238) : nullptr;
    if (mods && !mods->Field<bool>(0xcd0) && owner == target)
        return 0.f;
    float damage = self->Field<float>(0x2474);
    if (!(damage > 0.f))
    {
        if (auto info = self->Field<Entity*>(0x1228))
        {
            int type = self->Field<int>(0x2490);
            if (self->Field<bool>(0x2400))
                damage = RangeDamage_140C38490(type,target,info,mods,distance);
            else
                damage = BaseDamage(type,target,info,mods);
        }
        else
        {
            using Base = float(*)(Entity*);
            damage = self->Field<Base*>(0)[0x498/8](self);
        }
    }
    float scale = Power(mods ? mods->Field<float>(0x3b4) : 1.f, self->Field<int>(0x2484));
    if (scale != 1.f)
        damage *= scale;
    using Check = bool(*)(Entity*);
    if (self->Field<Check*>(0)[0x3a8/8](self))
    {
        scale = Power(mods ? mods->Field<float>(0xcc0) : 1.f, self->Field<int>(0x24a0));
        if (scale != 1.f)
            damage *= scale;
    }
    return damage;
}
}

