// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Model { void* reserved; void* data; };
struct Entity
{
    byte pad00[0x40];
    byte base[0x18];
    short index;
    byte pad5A[0xde - 0x5a];
    short modelIndex;
    byte padE0[0x620 - 0xe0];
    unsigned owner;
    byte pad624[0xfd8 - 0x624];
    Model* model;
    byte padFE0[0x11f0 - 0xfe0];
    int state;
    unsigned flags;
    float lastUpdate;
    byte pad11FC[0x18];
    float dissolveTime, endTime, nextPosition;
    int player;
    byte pad1224[0x1c];
    float nextEffect, interval;
    byte pad1248[0x10];
    float rate, nextUpdate;
};
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* data;
};
struct Vector { float x, y, z; Vector() : x(0), y(0), z(0) {} };
struct Slot { Entity* entity; unsigned serial; byte reserved[36]; };
struct Callback { unsigned tag; };
struct ScriptArg
{
    union { void* object; int value; };
    int length;
    union { int type; struct { short flags; short kind; }; };
};
struct VM
{
    byte reserved[0x60];
    byte* shared;
};
struct ScriptVM { void* methods; VM* vm; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Slot g_Slots_14241F1A8[];
extern "C" ScriptVM* g_VM_14D4EA680;
extern "C" Callback* FindCallback_141055900(ScriptVM*, const char*, const char*, int);
extern "C" void* ScriptHandle_140B5EB70(Entity*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, Callback*, ScriptArg*, int, ScriptArg*, void*);
extern "C" void Unlink_140B34440(void*, Callback*);
extern "C" void Free_14117FCF0(void*, int);
struct ModelInfo { Model* (**methods)(ModelInfo*, int); };
struct Stream { float (**methods)(Stream*, float, float); };
struct Player { byte pad[24]; Vector position; byte end[4]; };
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" Stream g_Random_14241D000;
extern "C" Player* g_Players_14D4ECC58;
extern "C" void LoadModel_140B4F170(Entity*);
extern "C" void DissolveDecoy_140BD9F10(Entity*);
extern "C" void Remove_140E37010(void*);
extern "C" void Advance_140CC8F20(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, void*);
extern "C" const Vector& GetOrigin_140B38600(Entity*);
extern "C" void UpdateMovement_140BDC030(Entity*);
extern "C" void UpdatePlayback_140BDA970(Entity*);
extern "C" void BeginEffect_140D09B10(Entity*, float, float, float);
extern "C" void EndEffect_140D09FB0(Entity*, float, float);
extern "C" void Update_140B5E900(Entity*, int);

#pragma float_control(precise, off, push)
static FORCEINLINE float Scale(Entity* self)
{
    return g_Random_14241D000.methods[2](&g_Random_14241D000, 0.25f, 1.0f) * (1.0f / self->rate);
}
#pragma float_control(pop)

static FORCEINLINE void MarkChanged(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->data + 0x40) + self->index, 0x200);
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    Slot& slot = g_Slots_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE void Notify(Entity* self, const char* name, int state)
{
    Callback* callback = FindCallback_141055900(g_VM_14D4EA680, name, "void functionref( entity, int )", 0);
    if (callback)
    {
        ScriptArg result;
        result.flags = 0;
        result.kind = 0;
        result.object = nullptr;
        ScriptArg args[2];
        args[0].object = ScriptHandle_140B5EB70(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = nullptr;
        args[1].flags = 0;
        args[1].kind = 5;
        args[1].value = state;
        InvokeCallback_141055BF0(g_VM_14D4EA680, callback, args, 2, &result, nullptr);
        if (callback->tag & 0x8000000)
            Unlink_140B34440(g_VM_14D4EA680->vm->shared + 0x4050, callback);
        Free_14117FCF0(callback, 16);
    }
}
}

// @decomp va=0x140bda560 symbol=DecoyThink_140BDA560 status=cleaned name=DecoyThink subsys=particles
extern "C" DECOMP_NOINLINE void DecoyThink_140BDA560(Entity* self)
{
    int index = self->modelIndex;
    if (!self->model && g_Models_14D4EC360->methods[1](g_Models_14D4EC360, index))
        LoadModel_140B4F170(self);
    if (!self->model || !self->model->data)
        return;
    if (self->owner == ~0u || !Resolve(self->owner))
        DissolveDecoy_140BD9F10(self);
    if (self->dissolveTime > 0 && g_Globals_14D4EC368->time > self->dissolveTime)
        DissolveDecoy_140BD9F10(self);
    if (self->endTime > 0 && g_Globals_14D4EC368->time > self->endTime)
    {
        Notify(self, "CodeCallback_PlayerDecoyRemove", self->state);
        Remove_140E37010(self->base);
        return;
    }
    if (self->state == 5)
    {
        Advance_140CC8F20(self);
        SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
        return;
    }
    Globals* globals = g_Globals_14D4EC368;
    if (self->rate > 0 && globals->time >= self->nextUpdate)
    {
        float delta = Scale(self);
        globals = g_Globals_14D4EC368;
        const float& now = globals->time;
        if (self->lastUpdate != now)
        {
            MarkChanged(self);
            globals = g_Globals_14D4EC368;
            self->lastUpdate = now;
        }
        self->nextUpdate = self->lastUpdate + delta;
    }
    if (self->player > 0 && globals->time > self->nextPosition)
    {
        // The executable uses the low lane of this shared timing constant.
        static const float interval = 0.2f;
        float next = _mm_cvtss_f32(_mm_add_ss(_mm_set1_ps(globals->time), _mm_set_ps(0.23f, 0.2171875f, 0.215f, interval)));
        _WriteBarrier();
        Player* players = g_Players_14D4ECC58;
        self->nextPosition = next;
        Player* player = !players ? nullptr : &players[size_t(self->player) + 71];
        const Vector& pos = GetOrigin_140B38600(self);
        player->position.x = pos.x;
        player->position.y = pos.y;
        player->position.z = pos.z;
    }
    if ((byte(self->flags >> 10) & 1))
        UpdateMovement_140BDC030(self);
    else
        UpdatePlayback_140BDA970(self);

    if (self->nextEffect > 0 && g_Globals_14D4EC368->time >= self->nextEffect && self->state != 14)
    {
        float offset = g_Random_14241D000.methods[2](&g_Random_14241D000, 0.0f, 0.5f);
        BeginEffect_140D09B10(self, 0.1f, 0.25f, 0.1f);
        EndEffect_140D09FB0(self, offset, 0.35f);
        self->nextEffect = g_Globals_14D4EC368->time + (1.0f - offset) * self->interval;
    }
    Update_140B5E900(self, 0);
    Advance_140CC8F20(self);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
}


