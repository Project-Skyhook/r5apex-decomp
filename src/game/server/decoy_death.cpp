#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void (**methods)(Entity*, void*);
    byte pad08[0x50];
    short index;
    byte pad5A[0x48c - 0x5a];
    int health;
    byte pad490[0x11f0 - 0x490];
    int state;
    unsigned flags;
    byte pad11F8[0x20];
    float endTime;
    byte pad121C[8];
    unsigned first, second;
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
extern "C" void Fade_140CCB3E0(Entity*, float, int, const Vector&, int, bool);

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

    float time0 = g_Globals_14D4EC368->time;
    Fade_140CCB3E0(self, time0, 3, Vector{}, 0, false);
    if (self->first != ~0u)
    {
        Entity* child = Resolve(self->first);
        float time1 = g_Globals_14D4EC368->time;
        Fade_140CCB3E0(child, time1, 6, Vector{}, 0, false);
    }
    if (self->second != ~0u)
    {
        Entity* child = Resolve(self->second);
        float time2 = g_Globals_14D4EC368->time;
        Fade_140CCB3E0(child, time2, 6, Vector{}, 0, false);
    }
}
}

extern "C" void DissolveDecoy_140BD9F10(Entity*);
extern "C" void AnimEnt_SetActivityM1(Entity*, int);

// @decomp va=0x140bda150 symbol=KillDecoy_140BDA150 size=715 status=cleaned name=KillDecoy subsys=server_and_world
extern "C" DECOMP_NOINLINE void KillDecoy_140BDA150(Entity* self)
{
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 10)) & 1)
        return DissolveDecoy_140BD9F10(self);
    int state = self->state;
    if (state == 14)
        return;
    Notify(self, "CodeCallback_PlayerDecoyDie", state);
    state = self->state;
    if (state == 2 || state == 9 || state == 13)
        AnimEnt_SetActivityM1(self, 0x361);
    else if (state == 1 || state == 4 || state == 6 || state == 12)
        AnimEnt_SetActivityM1(self, 0x93);
    else if (state == 7 || state == 8)
        AnimEnt_SetActivityM1(self, 0x368);
    Globals* globals = g_Globals_14D4EC368;
    self->endTime = globals->time + 3.0f;
    _ReadBarrier();
    if (self->state != 14)
    {
        if (self->index != -1)
            _InterlockedOr16(reinterpret_cast<volatile short*>(globals->data + 0x40) + self->index, 0x200);
        self->state = 14;
    }
    if (self->health)
    {
        const __m128i entity = _mm_cvtsi64_si128(reinterpret_cast<s64>(self));
        self = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(entity));
        self->methods[0x7b8 / 8](self, &self->health);
        self->health = 0;
    }
}
