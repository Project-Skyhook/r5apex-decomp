#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/server/entity_handle_cast.h"
#include "mathlib/vector.h"

namespace
{
struct Globals { byte pad[0x10]; float current; };
struct ScaleSetting { byte pad[0x68]; float scale; };
extern "C" Globals* globals_14D4EC368;
extern "C" ScaleSetting* setting_14231FA58;

struct State
{
    virtual void Changed(void*) = 0;
    Vector scaled;
    Vector position;
    byte gap[0x24];
    int mode;
    byte flags[6];
    byte align[2];
    float blend;
    float start;
    byte pad[12];
    u32 source;
    u32 target;
    byte active;
    byte gap2[7];
    float delay;
    float duration;

    template<class T>
    FORCEINLINE void Set(T& field, const T& value)
    {
        if (field != value)
        {
            Changed(&field);
            field = value;
        }
    }

    FORCEINLINE void Clear(u32& handle)
    {
        if (ServerHandles::ResolveEntity<byte>(handle))
        {
            Changed(&handle);
            handle = ~0u;
        }
    }
};
}

// @decomp va=0x140f97770 size=618 symbol=StartNetworkedMotion_140F97770 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartNetworkedMotion_140F97770(State* self, const Vector* positionInput, const Vector* direction)
{
    u64 positionBits;
    _addcarry_u64(0, reinterpret_cast<u64>(positionInput), 0, &positionBits);
    const Vector* position = reinterpret_cast<const Vector*>(positionBits);
    self->Set(self->mode, 1);
    float scale = setting_14231FA58->scale;
    float x = scale * direction->x;
    float y = scale * direction->y;
    float z = scale * direction->z;
    if (x != self->scaled.x || y != self->scaled.y || z != self->scaled.z)
    {
        self->Changed(&self->scaled);
        self->scaled.x = x;
        self->scaled.y = y;
        self->scaled.z = z;
    }

    self->Changed(&self->position);
    self->position.x = position->x;
    self->position.y = position->y;
    self->position.z = position->z;
    self->Set(self->flags[0], byte(0));
    self->Set(self->flags[1], byte(0));
    self->Set(self->flags[2], byte(0));
    self->Set(self->flags[3], byte(0));
    self->Set(self->flags[4], byte(0));
    self->Set(self->flags[5], byte(0));
    self->Set(self->blend, 0.f);
    self->Set(self->start, globals_14D4EC368->current);
    self->Set(self->active, byte(1));
    self->Set(self->delay, 0.f);
    self->Set(self->duration, -1.f);
    self->Clear(self->source);
    self->Clear(self->target);
}
