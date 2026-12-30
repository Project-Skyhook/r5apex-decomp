#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct ConVarInt
{
    u8 pad_00[0x68];
    f32 fVal;
    s32 nVal;
};

struct GlobalVars
{
    u8 pad_00[0x30];
    f32 m_f30;
};

struct MovingEntityVtbl
{
    u8 pad_00[0x3E8];
    bool (*Check3E8)(void* self, void* arg);
    u8 pad_3F0[0x108];
    f32 (*GetFloat4F8)(void* self);
};

struct MovingEntity
{
    MovingEntityVtbl* vtbl;
    u8 pad_08[0x228];
    u32 m_iEFlags;
    u8 pad_234[0x198];
    Vector baseVelocity;
    u8 pad_3D8[4];
    Vector velocity;
};

static_assert(offsetof(MovingEntity, velocity) == 0x3DC, "Velocity offset");

struct MotionEvent
{
    u8 pad_00[0x28];
    f32 m_f28;
    u8 pad_2C[0x34];
    void* m_p60;
};

extern "C"
{
    void CalcAbsoluteVelocity_140D00F10(MovingEntity* self);
    void SetVelocity_140D01D90(MovingEntity* self, const Vector* v);
    void Notify_140BCF0E0(MovingEntity* self, void* p);
    extern ConVarInt* g_pCvarScale_14231ED78;
    extern GlobalVars* g_pGlobals_14D4EC368;
}
static FORCEINLINE void EnsureAbsVelocity(MovingEntity* self)
{
    if (static_cast<u8>(self->m_iEFlags >> 12) & 1)
        CalcAbsoluteVelocity_140D00F10(self);
}
}

// @decomp va=0x140bcda10 size=275 status=cleaned symbol=CheckVelocity_140BCDA10 name=CheckVelocity subsys=server_and_world
extern "C" DECOMP_NOINLINE void CheckVelocity_140BCDA10(MovingEntity* self, MotionEvent* arg, Vector* out)
{
    if (static_cast<f64>(arg->m_f28) <= 0.7)
        return;
    EnsureAbsVelocity(self);
    out->x = self->baseVelocity.x + self->velocity.x;
    out->y = _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(self->baseVelocity.y), _mm_set_ss(self->velocity.y)));
    out->z = _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(self->baseVelocity.z), _mm_set_ss(self->velocity.z)));
    void* p = arg->m_p60;
    if (self->vtbl->GetFloat4F8(self) * g_pCvarScale_14231ED78->fVal * g_pGlobals_14D4EC368->m_f30 > out->z)
    {
        EnsureAbsVelocity(self);
        Vector v = self->velocity;
        v.z = 0.0f;
        SetVelocity_140D01D90(self, &v);
    }
    if (self->vtbl->Check3E8(self, p))
        Notify_140BCF0E0(self, p);
}
