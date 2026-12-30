// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Player
{
    byte pad[0x5b00];
    float step;
    byte pad2[0x662c - 0x5b04];
    Vector groundNormal;
    FORCEINLINE Vector GetGroundNormal() const { return groundNormal; }
};

struct MoveData
{
    byte pad[0x124];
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

extern "C" const float g_Unit_1415BB7F4;
extern "C" bool Move_CheckGround_140B8B7C0(Movement*, void*, Vector*, float, Vector);
extern "C" void Move_OnSlopeStep_140B9AC40(Movement*, const Vector*);
}

// @decomp va=0x140b8b9f0 symbol=Move_UpdateGroundStep_140B8B9F0 status=cleaned name=Move_UpdateGroundStep subsys=particles
extern "C" DECOMP_NOINLINE bool Move_UpdateGroundStep_140B8B9F0(Movement* self)
{
    Player* player = self->player;
    MoveData* move = self->move;
    self->checkingGround = true;
    if (!Move_CheckGround_140B8B7C0(self, self->trace, &move->origin, player->step, player->GetGroundNormal()))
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
            Move_OnSlopeStep_140B9AC40(self, &delta);
            m = self->move;
        }
        m->origin.x = self->end.x;
        m->origin.y = self->end.y;
        m->origin.z = self->end.z;
    }
    return true;
}
