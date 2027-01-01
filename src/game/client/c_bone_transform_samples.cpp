// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad2[0x30 - 0x14];
    float interval;
};
struct Setting { byte pad[0x68]; float value; };
struct Entity
{
    struct Methods
    {
        void* pad[8];
        void (*Refresh)(Entity*);
        void* pad48[(0x4b8 - 0x48) / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad08[8];
    struct Renderable
    {
        struct Methods
        {
            void* pad[16];
            bool (*SetupBones)(Renderable*, void*, int, int, float);
        }* methods;
    } renderable;
    byte pad18[0x41c - 0x18];
    Vector velocity;
    byte pad428[0x1068 - 0x428];
    matrix3x4_t* transforms;
    byte pad1070[0x10];
    int transformCount;
    byte pad1084[0x3a92 - 0x1084];
    bool localView;
};
static_assert(offsetof(Entity, localView) == 0x3a92, "Local view");
static_assert(offsetof(Entity, renderable) == 0x10, "Renderable");
static_assert(offsetof(Entity, velocity) == 0x41c, "Velocity");
static_assert(offsetof(Entity, transforms) == 0x1068, "Bone transforms");
static_assert(offsetof(Entity, transformCount) == 0x1080, "Bone count");
extern "C" void SampleVelocity_14061C140(Entity*, Vector&);
extern "C" void Invalidate_1407D7E40(Entity*, int);
extern "C" Globals* g_Globals_14171F448;
extern "C" Setting* g_Setting_1422DECD8;
extern "C" float g_MaxTime_165710408;
extern "C" float g_BaseTime_165710400;
extern "C" void SampleLocalBones_140678D40(Entity*, void*, float);
extern "C" bool SetupBones_1405EFEC0(Entity::Renderable*, void*, int, int, float);
extern "C" void Sample_1405F6D50(Entity*, void*, float);
}

// @decomp va=0x1405dd960 symbol=SampleBoneTransforms_1405DD960 status=cleaned name=SampleBoneTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void SampleBoneTransforms_1405DD960(Entity* self, void* current, void* next, void* result, float delta)
{
    Sample_1405F6D50(self, next, delta + g_Globals_14171F448->time);
    Sample_1405F6D50(self, current, g_Globals_14171F448->time);
    float limit = g_MaxTime_165710408;
    float adjustment = g_Setting_1422DECD8->value * g_Globals_14171F448->interval + g_BaseTime_165710400;
    float now = g_Globals_14171F448->time;
    float time = now;
    if (adjustment > limit)
        time = now + limit - adjustment;
    if (time == now)
        self->renderable.methods->SetupBones(&self->renderable, result, 256, 0xffff00, 0.0f);
    else
        Sample_1405F6D50(self, result, time);
}

static FORCEINLINE bool IsLocalPlayer(Entity* entity)
{
    return entity && entity->methods->IsPlayer(entity) && entity->localView;
}

static FORCEINLINE void SampleHistory(Entity* self, void* current, void* next, void* result, float delta)
{
    Sample_1405F6D50(self, current, g_Globals_14171F448->time);
    self->methods->Refresh(self);
    Sample_1405F6D50(self, next, delta + g_Globals_14171F448->time);
    self->methods->Refresh(self);

    if (!self->methods->IsPlayer(self))
    {
        Vector velocity;
        SampleVelocity_14061C140(self, velocity);
        const float x = velocity.x;
        const float z = velocity.z;
        const float y = velocity.y;
        if (x != self->velocity.x || y != self->velocity.y || z != self->velocity.z)
        {
            Invalidate_1407D7E40(self, 4);
            self->velocity.x = x;
            self->velocity.y = y;
            self->velocity.z = z;
        }
    }

    const Setting* setting = g_Setting_1422DECD8;
    const float limit = g_MaxTime_165710408;
    const float value = setting->value;
    _ReadWriteBarrier();
    const Globals* globals = g_Globals_14171F448;
    const float scaled = value * globals->interval;
    const float now = globals->time;
    const float adjustment = scaled + g_BaseTime_165710400;
    float time = now;
    if (adjustment > limit)
        time = now + limit - adjustment;
    if (time == now)
        memmove(result, self->transforms, static_cast<size_t>(self->transformCount) * sizeof(matrix3x4_t));
    else
        Sample_1405F6D50(self, result, time);
}

// @decomp va=0x1405f6f20 symbol=SampleBoneTransformHistory_1405F6F20 status=cleaned name=SampleBoneTransformHistory subsys=client_entities
extern "C" DECOMP_NOINLINE void SampleBoneTransformHistory_1405F6F20(Entity* self, void* current, void* next, void* result, float delta)
{
    SampleHistory(self, current, next, result, delta);
}

// @decomp va=0x140679430 symbol=SamplePlayerBoneTransforms_140679430 status=cleaned name=C_Player::SampleBoneTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void SamplePlayerBoneTransforms_140679430(Entity& player, void* current, void* next, void* result, float delta)
{
    Entity* self = &player;
    if (IsLocalPlayer(self))
    {
        SampleLocalBones_140678D40(self, next, delta);
        SampleLocalBones_140678D40(self, current, 0.0f);

        const float limit = g_MaxTime_165710408;
        const float adjustment = g_Setting_1422DECD8->value * g_Globals_14171F448->interval + g_BaseTime_165710400;
        const float now = g_Globals_14171F448->time;
        float time = now;
        if (adjustment > limit)
            time = now + limit - adjustment;
        if (time == now)
            SetupBones_1405EFEC0(&self->renderable, result, 256, 0xffff00, 0.0f);
        else
            SampleLocalBones_140678D40(self, result, time - now);
        return;
    }

    SampleHistory(self, current, next, result, delta);
}
