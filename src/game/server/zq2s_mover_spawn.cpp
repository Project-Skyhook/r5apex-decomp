#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace MoverSpawn
{
struct Mover;
struct Methods
{
    void* slots[174];
    void (*Update)(Mover*);
    void* gap[78];
    void (*Changed)(Mover*, bool*);
};
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 gap[0x64];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
struct ConVar { u8 pad[0x6c]; int value; };
struct Matrix { float row[3][4]; };
struct Controller
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void AttachObject(void*, bool) = 0;
};
struct Collision { u8 pad[0x28]; int flags; void AddFlags(int); };
extern "C" Globals* g_globals_14D4EC368;
extern "C" const char* g_defaultModel_165C4EAC8;
extern "C" ConVar* g_solidFlag_14241F0A8;
extern "C" bool g_suppressErrors_14D4EBF4D;
extern "C" void BaseSpawn_140DF8720(Mover*);
extern "C" void CalcAbsolutePosition_140D00790(Mover*);
extern "C" void SetCollisionFlags_140B72A90(Collision*, int);
extern "C" void SetMovement_140CFA4A0(Mover*, int, int);
extern "C" void* Entity_ApplyBodyAttachment_ag(Mover*, int, int, bool, void*, bool);
extern "C" const char* GetDebugName_140B61E30(Mover*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void Ent_ZeroHealthAndRemove_140E0FF80(Mover*);
extern "C" void SetNextThink_140B5CEC0(Mover*, float, const char*);
extern "C" Controller* CreateParticleObject_140F63990(void*);
extern "C" void MoverThink_140C21110(Mover*);

inline void Collision::AddFlags(int bits)
{
    SetCollisionFlags_140B72A90(this, flags | bits);
}

struct Mover
{
    Methods* methods;
    u8 pad[0x30];
    void (*think)(Mover*);
    u8 pad2[0x18];
    short index;
    u8 gap[14];
    const char* modelName;
    u8 gap2[0x1c0];
    u32 flags;
    u8 gap3[0xf4];
    Collision collision;
    u8 gap4[0xac];
    Matrix transform;
    u8 gap5[0x69];
    bool removed;
    u8 gap6[6];
    int moveFlags;
    u8 gap7[0xf0c];
    void* handler;
    Controller* controller;
    u8 gap8[0x28];
    float amplitude;
    u8 gap9[0x24];
    float offset[3];
    u8 gap11[0x24];
    Matrix initial;
    u8 gap10[0x15c];
    bool usePhysics;

    FORCEINLINE void AddMoveFlags(int bits)
    {
        int value = moveFlags | bits;
        if (moveFlags != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            moveFlags = value;
        }
    }
    FORCEINLINE bool Dirty() const { return ((flags >> 11) & 1) != 0; }
};
static_assert(offsetof(Mover, usePhysics) == 0x15cc, "mover layout");
extern "C" void Shake_SetMagnitude_140C1FCD0(Mover*, float);
}
using namespace MoverSpawn;

// @decomp va=0x140c21fc0 symbol=ScriptMoverSpawn_140C21FC0 status=cleaned name=CScriptMover::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMoverSpawn_140C21FC0(Mover* self)
{
    if (!self->modelName)
        self->modelName = g_defaultModel_165C4EAC8;
    BaseSpawn_140DF8720(self);
    if (self->removed)
    {
        self->methods->Changed(self, &self->removed);
        self->removed = false;
    }
    self->AddMoveFlags(1);
    if (self->Dirty())
        CalcAbsolutePosition_140D00790(self);
    _mm_storeu_ps(self->initial.row[0], _mm_loadu_ps(self->transform.row[0]));
    _mm_storeu_ps(self->initial.row[1], _mm_loadu_ps(self->transform.row[1]));
    _mm_storeu_ps(self->initial.row[2], _mm_loadu_ps(self->transform.row[2]));
    _ReadWriteBarrier();
    if (g_solidFlag_14241F0A8->value)
        self->collision.AddFlags(0x1000);
    if (self->usePhysics)
    {
        SetMovement_140CFA4A0(self, 7, 0);
        self->methods->Update(self);
        void* object = Entity_ApplyBodyAttachment_ag(self, 2, 16, false, nullptr, false);
        if (!object && !g_suppressErrors_14D4EBF4D)
        {
            const char* modelName = self->modelName;
            DevWarning_8ddb70("Unable to initialize physics for %s with model %s.\n", GetDebugName_140B61E30(self), modelName);
            self->think = Ent_ZeroHealthAndRemove_140E0FF80;
            SetNextThink_140B5CEC0(self, g_globals_14D4EC368->time, nullptr);
            return;
        }
        self->controller = CreateParticleObject_140F63990(&self->handler);
        self->controller->AttachObject(object, true);
        Shake_SetMagnitude_140C1FCD0(self, self->amplitude);
    }
    else
    {
        SetMovement_140CFA4A0(self, 0, 0);
    }
    self->think = MoverThink_140C21110;
}
