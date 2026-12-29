// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ServerTargetState
{
struct Weapon
{
    template<class T>
    FORCEINLINE T& Field(ptrdiff_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct Target
{
    byte* entity;
    float start, duration, amount, fraction;
    float x, y, z;
    float distance, delay;
    bool active;
};
extern "C" float Weapon_ComputeClipCount_Server_140FB88E0(Weapon*, byte*);
extern "C" float Delay_140FB5A90(Weapon*, byte*);
extern "C" float Distance_140FBBD50(Weapon*, byte*);

// @decomp va=0x140fbbaf0 symbol=TargetState_140FBBAF0 status=cleaned name=TargetState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TargetState_140FBBAF0(Weapon* self, byte* entity, Target* __restrict out)
{
    memset(out, 0, sizeof(*out));
    byte* parent = (*reinterpret_cast<byte*(***)(byte*)>(entity))[0x480 / 8](entity);
    if (parent)
        entity = parent;
    out->entity = entity;
    int count = self->Field<int>(0x1348);
    for (int i = 0; i < count; ++i)
    {
        if (Resolve(self->Field<unsigned>(0x134c + 4 * ptrdiff_t(i))) != entity)
            continue;
        int total = self->Field<int>(0x1450);
        for (int j = 0; j < total; ++j)
        {
            if (Resolve(self->Field<unsigned>(0x1454 + 4 * ptrdiff_t(j))) == entity)
            {
                out->start = self->Field<float>(0x1474 + 4 * ptrdiff_t(j));
                out->duration = self->Field<float>(0x1494 + 4 * ptrdiff_t(j));
                break;
            }
        }
        out->amount = self->Field<float>(0x136c + 4 * ptrdiff_t(i));
        float amount = out->amount;
        float required = Weapon_ComputeClipCount_Server_140FB88E0(self, entity);
        out->x = self->Field<float>(0x13cc + 4 * ptrdiff_t(i));
        out->y = self->Field<float>(0x13ec + 4 * ptrdiff_t(i));
        float z = self->Field<float>(0x140c + 4 * ptrdiff_t(i));
        out->active = true;
        out->z = z;
        float fraction = amount / required;
        out->fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps()), _mm_set_ss(1.f)));
        break;
    }
    out->delay = Delay_140FB5A90(self, entity);
    out->distance = Distance_140FBBD50(self, entity);
}
}
