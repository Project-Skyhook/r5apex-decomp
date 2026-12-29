// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ClientTargetState
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(ptrdiff_t offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}

};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


struct Target
{
    byte* entity;
    float start, duration, amount, fraction;
    float x,y,z;
    float distance, delay;
    bool active;
};
extern "C" float Required_1409F5F60(Weapon*,byte*);
extern "C" float Delay_1409F30A0(Weapon*,byte*);
extern "C" float Distance_1409F9020(Weapon*,byte*);

// @decomp va=0x1409f8dd0 symbol=TargetState_1409F8DD0 status=cleaned name=TargetState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TargetState_1409F8DD0(Weapon* self, byte* entity, Target* __restrict out)
{
    memset(out,0,sizeof(*out));
    byte* parent = (*reinterpret_cast<byte*(***)(byte*)>(entity))[0x3b0/8](entity);
    if (parent)
        entity = parent;
    out->entity = entity;
    int count = self->Field<int>(0x1458);
    for (int i=0; i<count; ++i)
    {
        if (Resolve(self->Field<unsigned>(0x145c+4*ptrdiff_t(i))) != entity)
            continue;
        int total = self->Field<int>(0x1560);
        for (int j=0; j<total; ++j)
        {
            if (Resolve(self->Field<unsigned>(0x1564+4*ptrdiff_t(j))) == entity)
            {
                out->start = self->Field<float>(0x1584+4*ptrdiff_t(j));
                out->duration = self->Field<float>(0x15a4+4*ptrdiff_t(j));
                break;
            }
        }
        out->amount = self->Field<float>(0x147c+4*ptrdiff_t(i));
        float amount = out->amount;
        float required = Required_1409F5F60(self,entity);
        out->x = self->Field<float>(0x14dc+4*ptrdiff_t(i));
        out->y = self->Field<float>(0x14fc+4*ptrdiff_t(i));
        float z = self->Field<float>(0x151c+4*ptrdiff_t(i));
        out->active = true;
        out->z = z;
        float fraction = amount/required;
        out->fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction),_mm_setzero_ps()),_mm_set_ss(1.f)));
        break;
    }
    out->delay = Delay_1409F30A0(self,entity);
    out->distance = Distance_1409F9020(self,entity);
}
}


