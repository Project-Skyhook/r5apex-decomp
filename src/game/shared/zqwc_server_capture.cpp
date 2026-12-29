// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerWeaponCapture
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};
struct Vector
{
    float x,y,z;
    FORCEINLINE void Set(const Vector& v) {x=v.x; y=v.y; z=v.z;}
};
struct Entry {Entity* entity; unsigned serial; byte pad[36];};
struct Profile {byte pad[0x58];};
struct Settings {byte pad[0x9ac]; int index; byte pad2[0x1460];};
struct Sample
{
    Profile* profile;
    Entity* entity;
    Vector pos, localPos, dir, localDir;
    float scale, range, rangeSquared, minSquared, maxSquared;
    Vector origin;
    byte extra[1];
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Profile g_Profiles_169666190[];
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void Update_140D00790(Entity*);
extern "C" float Min_140CB6380(Entity*);
extern "C" float Max_140CB6450(Entity*);
extern "C" Vector* Origin_140EA46A0(Entity*);
extern "C" void Capture_140EA1FD0(Entity*, void*, int, byte*);
extern "C" Vector* Position_140C1C150(Vector*, Entity*, Vector*);
extern "C" Vector* Direction_140C1C240(Vector*, Entity*, Vector*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle>>16) ? entry.entity : nullptr;
}

// @decomp va=0x140f85db0 symbol=CaptureWeaponSample_140F85DB0 status=cleaned name=CaptureWeaponSample subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CaptureWeaponSample_140F85DB0(Sample* out, Entity* self)
{
    int index = g_Settings_165E4B850[self->Field<int>(0x5b40)].index;
    if (index == -1)
        return false;
    using Get = void*(*)(Entity*);
    using Read = Vector*(*)(Entity*, Vector*);
    using Scalar = float(*)(Entity*);
    auto target = self->Field<Get*>(0)[0x3f8/8](self);
    if (!target)
        return false;
    out->profile = &g_Profiles_169666190[index];
    out->entity = self;
    if (u8(self->Field<u32>(0x230) >> 11) & 1)
        Update_140D00790(self);
    out->pos.Set(self->Field<Vector>(0x450));
    Vector temp;
    out->dir.Set(*self->Field<Read*>(0)[0x9c0/8](self,&temp));
    out->scale = self->Field<Scalar*>(0)[0xb50/8](self);
    out->range = self->Field<Scalar*>(0)[0xb48/8](self);
    out->rangeSquared = out->range * out->range;
    float a = Min_140CB6380(self);
    out->minSquared = a*a;
    float b = Max_140CB6450(self);
    out->maxSquared = b*b;
    out->origin.Set(*Origin_140EA46A0(self));
    Capture_140EA1FD0(self,target,0,out->extra);
    auto* parent = Resolve(self->Field<unsigned>(0x5a50));
    if (parent)
    {
        out->localPos.Set(*Position_140C1C150(&temp,parent,&out->pos));
        out->localDir.Set(*Direction_140C1C240(&temp,parent,&out->dir));
    }
    else
    {
        out->localPos.Set(out->pos);
        out->localDir.Set(out->dir);
    }
    return true;
}
}

