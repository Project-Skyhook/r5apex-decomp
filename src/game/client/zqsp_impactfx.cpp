// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Vector { float x, y, z; };
struct Player { byte pad[0x3f0]; int team; };
struct Slot { Player* player; unsigned serial; byte pad[20]; };
struct Effect;
extern "C" void SetPoint_1406E83E0(Effect*, int, const Vector*, const Vector*, Object*);
extern "C" void SetControl_1405A8B20(Effect*, int, const Vector*);
union Handle { int value; struct { u16 index; volatile u16 serial; }; };
extern "C" Handle Handle_14172E9CC;
extern "C" Slot Entities_141F33F58[];
extern "C" bool Ready_14D474E09;
extern "C" void Prepare_14073B5D0();
extern "C" bool Friendly_14082D9C0(int, int);
extern "C" Vector Ally_1647B57A8;
extern "C" Vector Enemy_16453B168;
extern "C" Vector Neutral_16447F7D0;

static FORCEINLINE Player* Local()
{
    if (Handle_14172E9CC.value == -1)
        return nullptr;
    Slot& slot = Entities_141F33F58[Handle_14172E9CC.index];
    return slot.serial == Handle_14172E9CC.serial ? slot.player : nullptr;
}

static FORCEINLINE void Copy(Vector& target, const Vector& value)
{
    target.x = value.x;
    target.y = value.y;
    target.z = value.z;
}
}

// @decomp va=0x1406e85e0 symbol=SetupImpactEffect_1406E85E0 status=cleaned name=SetupImpactEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void SetupImpactEffect_1406E85E0(Effect* effect, Object* entity,
    const Vector* direction, const Vector* normal, const Vector* point, float scale)
{
    SetPoint_1406E83E0(effect, 0, point, normal, entity);
    float dot = normal->x * direction->x + normal->y * direction->y + normal->z * direction->z;
    float strength = dot * -2.f;
    Vector control{normal->x * strength + direction->x, normal->y * strength + direction->y,
                   normal->z * strength + direction->z};
    SetPoint_1406E83E0(effect, 1, point, &control, entity);
    control.x = direction->x * -1.f;
    control.y = direction->y * -1.f;
    control.z = direction->z * -1.f;
    SetPoint_1406E83E0(effect, 2, point, &control, entity);
    control.x = scale;
    control.y = scale;
    control.z = scale;
    SetControl_1405A8B20(effect, 3, &control);

    Vector color;
    if (!entity || !Call<0x88, bool>(entity, &color))
    {
        Player* player = Local();
        if (player && entity)
        {
            if (!Ready_14D474E09)
            {
                Prepare_14073B5D0();
                Ready_14D474E09 = true;
            }
            int team = Call<0x2c0, int>(entity);
            if (team >= 2)
            {
                if (Friendly_14082D9C0(team, player->team))
                    Copy(color, Ally_1647B57A8);
                else
                    Copy(color, Enemy_16453B168);
            }
            else
                Copy(color, Neutral_16447F7D0);
        }
        else
            Copy(color, Neutral_16447F7D0);
    }
    SetControl_1405A8B20(effect, 4, &color);
}
