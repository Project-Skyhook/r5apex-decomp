// Marks a player decoy as dissolving, fires CodeCallback_PlayerDecoyDissolve, and sets end time.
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

// @decomp va=0x140bd9f10 symbol=DissolveDecoy_140BD9F10 status=cleaned name=DissolveDecoy subsys=particles
extern "C" DECOMP_NOINLINE void DissolveDecoy_140BD9F10(Entity* self)
{
    unsigned flags = self->flags;
    if (flags & 2)
        return;
    unsigned updated = flags | 2;
    if (flags != updated)
    {
        MarkChanged(self);
        self->flags = updated;
    }
    Notify(self, "CodeCallback_PlayerDecoyDissolve", self->state);
    self->endTime = g_Globals_14D4EC368->time + 3.0f;
}
