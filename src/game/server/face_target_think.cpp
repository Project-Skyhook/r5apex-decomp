#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    char reserved[0x230];
    unsigned flags;
    char pad[0x450 - 0x234];
    Vector origin;
    char gap[0xb18 - 0x45c];
    const char* target;
};
extern "C" void SetAngles_140D02300(u8*, const Vector*);
extern "C" void CalcOrigin_140D00790(Entity*);
extern "C" void SetAbsAngles_140D018F0(Entity*, const Vector&);
extern "C" float g_Epsilon_163FEA524;
extern "C" Entity* FindTarget_140D37240(Entity*, void*, const char*, void*, void*, void*);
extern "C" void VectorAngles_42c5d0(const float*, float*);
}

// @decomp va=0x140d8ce00 symbol=FaceTargetThink status=cleaned name=FaceTargetThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void FaceTargetThink(Entity* self)
{
    if (!self->target)
        return;
    Entity* target = FindTarget_140D37240(self, nullptr, self->target, nullptr, nullptr, nullptr);
    if (target)
    {
        if (static_cast<unsigned char>(self->flags >> 11) & 1)
            CalcOrigin_140D00790(self);
        if (static_cast<unsigned char>(target->flags >> 11) & 1)
            CalcOrigin_140D00790(target);
        float x = target->origin.x - self->origin.x;
        float y = target->origin.y - self->origin.y;
        float z = target->origin.z - self->origin.z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
        float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_Epsilon_163FEA524)));
        struct alignas(16) Orientation { Vector delta; float length; float direction[3]; float padding; Vector angles; } view;
        view.direction[0] = x * scale;
        view.direction[1] = y * scale;
        view.direction[2] = z * scale;
        VectorAngles_42c5d0(view.direction, &view.angles.x);
        SetAngles_140D02300(reinterpret_cast<u8*>(PointerOps::ThroughCarry(self)), &view.angles);
        SetAbsAngles_140D018F0(self, view.angles);
    }
}
