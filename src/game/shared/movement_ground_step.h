#pragma once
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
template<size_t StepOffset, size_t NormalOffset, size_t OriginOffset>
struct GroundStepLayout
{
    struct Player
    {
        byte pad[StepOffset];
        float step;
        byte pad2[NormalOffset - StepOffset - sizeof(float)];
        Vector groundNormal;
        FORCEINLINE Vector GetGroundNormal() const { return groundNormal; }
    };

    struct MoveData
    {
        byte pad[OriginOffset];
        Vector origin;
    };

    struct Movement
    {
        void* methods;
        Player* player;
        MoveData* move;
        byte pad[0x4a0 - 0x18];
        byte trace[16];
        Vector end;
        byte pad2[0x620 - 0x4bc];
        bool checkingGround;
    };
};

extern "C" const float g_Unit_1415BB7F4;

template<class Layout, class CheckFn, class StepFn>
static FORCEINLINE bool UpdateGroundStep(typename Layout::Movement* self, CheckFn checkGround, StepFn onStep)
{
    using Player = typename Layout::Player;
    using MoveData = typename Layout::MoveData;
    Player* player = self->player;
    MoveData* move = self->move;
    self->checkingGround = true;
    if (!checkGround(self, self->trace, &move->origin, player->step, player->GetGroundNormal()))
        return false;

    const Vector& normal = self->player->GetGroundNormal();
    // Accept ground whose normal is nearly parallel to the up vector.
    const __m128 vertical = _mm_mul_ss(_mm_load_ss(&normal.z), _mm_load_ss(&g_Unit_1415BB7F4));
    const float dot = normal.x * 0.0f + normal.y * 0.0f - _mm_cvtss_f32(vertical);
    if (!(dot > -0.999))
    {
        MoveData* m = self->move;
        const float z = self->end.z - m->origin.z;
        const float x = self->end.x - m->origin.x;
        const float y = self->end.y - m->origin.y;
        Vector delta;
        delta.z = z;
        delta.x = x;
        delta.y = y;
        if (delta.y * delta.y + delta.x * delta.x + delta.z * delta.z > 2.0f)
        {
            onStep(self, &delta);
            m = self->move;
        }
        m->origin.x = self->end.x;
        m->origin.y = self->end.y;
        m->origin.z = self->end.z;
    }
    return true;
}
}
