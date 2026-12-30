// @decomp-flags /fp:precise
// @decomp-ltcg
#include "angle_vectors.h"

namespace TriggerPush
{
struct Trigger
{
    byte pad0[0x230];
    unsigned flags;
    byte pad1[0x400 - 0x234];
    float matrix[3][4];
    byte pad2[0x484 - 0x430];
    float speed;
    byte pad3[0xce0 - 0x488];
    Vector direction;
};
struct Input
{
    byte pad[16];
    struct { float x; int y, z; } value;
    byte gap[8];
    int type;
};
extern const volatile Vector invalid_167215060;
extern "C" void CalcTransform_140D00790(Trigger*);
extern "C" void InitTrigger_140CFA810(Trigger*);
extern "C" void Spawn_140E271F0(Trigger*);

static FORCEINLINE void UpdateDirection(Trigger* trigger)
{
    Vector angles = { trigger->direction.x, trigger->direction.y, trigger->direction.z };
    Vector forward;
    AngleVectors_14042C150(angles, forward);
    if (static_cast<unsigned char>(trigger->flags >> 11) & 1)
        CalcTransform_140D00790(trigger);
    const auto& m = trigger->matrix;
    trigger->direction.x = forward.y * m[1][0] + forward.x * m[0][0] + forward.z * m[2][0];
    trigger->direction.y = forward.y * m[1][1] + forward.x * m[0][1] + forward.z * m[2][1];
    trigger->direction.z = forward.y * m[1][2] + forward.x * m[0][2] + forward.z * m[2][2];
}
}
using namespace TriggerPush;

// @decomp va=0x140e2a750 size=344 symbol=SetPushDirection_140E2A750 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPushDirection_140E2A750(Trigger* trigger, const Input* input)
{
    if (input->type == 3 || input->type == 15)
    {
        trigger->direction.x = input->value.x;
        *reinterpret_cast<int*>(&trigger->direction.y) = input->value.y;
        *reinterpret_cast<int*>(&trigger->direction.z) = input->value.z;
    }
    else
    {
        volatile Vector& dir = trigger->direction;
        dir.x = invalid_167215060.x;
        dir.y = invalid_167215060.y;
        dir.z = invalid_167215060.z;
    }
    UpdateDirection(trigger);
}

// @decomp va=0x140e2a190 size=294 symbol=SpawnTriggerPush_140E2A190 status=cleaned name=CTriggerPush::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnTriggerPush_140E2A190(Trigger* trigger)
{
    UpdateDirection(trigger);
    InitTrigger_140CFA810(trigger);
    Spawn_140E271F0(trigger);
    if (trigger->speed == 0)
        trigger->speed = 100.0f;
}
