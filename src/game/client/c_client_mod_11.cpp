// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include "vscript/script_numeric.h"
#include <float.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zq2c_trace_collision.cpp ---
namespace src_m0 {
namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    u32 flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
struct Trace
{
    u8 prefix[0x10];
    Vector end;
    u8 gap1[0x14];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D413E80;
extern "C" byte* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, Vector*);

extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
}


// @decomp va=0x1408aec30 symbol=TraceCollision_1408AEC30 status=cleaned name=TraceCollision subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceCollision_1408AEC30(byte* entity, Vector* start, Vector* end,
    int mask, void* filter, Trace* trace)
{
    byte* collision = nullptr;
    if (entity[0x452] == 7)
        collision = *reinterpret_cast<byte**>(entity + 0x778);
    if (!collision)
    {
        using GetModel = byte* (*)(byte*);
        byte* model = (*reinterpret_cast<GetModel**>(entity))[33](entity);
        if (!model)
            return false;
        byte* set = *reinterpret_cast<byte**>(model + 0xb88);
        if (!set)
            return false;
        int index = *reinterpret_cast<int*>(set + 0xbf8);
        collision = *reinterpret_cast<byte**>(set + 40LL * index + 0x18);
    }
    if (collision)
    {
        auto owner = *reinterpret_cast<byte**>(collision + 8);
        auto* __restrict body = **reinterpret_cast<byte***>(owner + 0xd0);
        Vector center = *reinterpret_cast<Vector*>(body + 0x2e9c);
        auto* __restrict pos = *reinterpret_cast<Vector**>(body + 0x80);
        Vector origin = *pos;
        Vector offset = {center.x - origin.x, center.y - origin.y, center.z - origin.z};
        float radius = *reinterpret_cast<float*>(body + 0x2ea8);
        radius = radius >= 1.0f ? radius * 0.9f : 0.0f;
        int flags = entity[0x484];
        Vector mins = {-radius, -radius, -radius};
        Vector maxs = {radius, radius, radius};
        Vector first = {offset.x + start->x, offset.y + start->y, offset.z + start->z};
        Vector last = {offset.x + end->x, offset.y + end->y, offset.z + end->z};
        Vector up = {0, 0, 1};
        Ray ray;
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, &first, &last, &mins, &maxs, &up);
        ray.low = flags;
        ray.tail = 0;
        g_EngineTrace_14D413E80->TraceRay(&ray, mask, filter, trace);
        if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
            DrawTrace_1405A9CA0(trace, &last);
        trace->end.x -= offset.x;
        trace->end.y -= offset.y;
        trace->end.z -= offset.z;
        return true;
    }
    return false;
}
} // namespace src_m0

// --- Merged from zq2c_train.cpp ---
namespace src_m1 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct CHudTrain
{
    struct Methods { void* head; }* methods;
    bool registered;
    int flags;
    int handle;
    const char* name;
    u16 index;
    void* inputs[3];
    int count;
    void* metadata;
    Panel panel;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" UI* UI_167F508D8;
extern "C" void PanelInit_1404C1920(Panel*, void*, const char*);
extern "C" CHudTrain::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_141428AE8;
static_assert(sizeof(CHudTrain)==0x2d0, "train panel size");
extern "C" CHudTrain::Methods Methods_14142B0E8;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* TrainName_140747BA0();
static bool g_MessagesRegistered_1696E26EE;
static bool g_AnimationsRegistered_1696E321A;
static bool g_VariablesRegistered_1696E3218;
}

// @decomp va=0x140747bb0 symbol=ConstructCHudTrain_140747BB0 status=cleaned name=CHudTrain_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHudTrain* ConstructCHudTrain_140747BB0()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<CHudTrain*>(Memory_14D40B538->Alloc(sizeof(CHudTrain)));
    Clear_14119FFD0(self, 0, sizeof(*self));
    if (self)
    {
        auto* obj = reinterpret_cast<decltype(self)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->methods = &Base_1413FEDD0;
        self->inputs[0] = nullptr;
        self->inputs[1] = nullptr;
        self->inputs[2] = nullptr;
        self->count = 0;
        obj->metadata = nullptr;
        obj->registered = false;
        obj->flags = 0;
        obj->name = "CHudTrain";
        obj->handle = -1;
        obj->index = 0;
        PanelInit_1404C1920(&self->panel, nullptr, "HudTrain");
        self->methods = &Methods_14142B0E8;
        self->panel.methods = &Panel_141428AE8;

        if (!g_MessagesRegistered_1696E26EE)
        {
            g_MessagesRegistered_1696E26EE = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696E321A)
        {
            g_AnimationsRegistered_1696E321A = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696E3218)
        {
            g_VariablesRegistered_1696E3218 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto* root = UI_167F508D8->methods->GetRoot(UI_167F508D8);
        auto* handlers = self->panel.methods;
        if (root)
            handlers->SetParent(&self->panel, root->methods->Handle(root));
        else
            handlers->SetParent(&self->panel, nullptr);
        self->flags = 0x10;
        return self;
    }
    return nullptr;
}
} // namespace src_m1

// --- Merged from zq2c_view_fade.cpp ---
namespace src_m2 {
namespace
{
struct Fade
{
    int tick;
    float fadeIn;
    float hold;
    float fadeOut;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    unsigned flags;
};

static_assert(sizeof(Fade) == 24, "Fade records occupy three words");

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct FadeStorage
{
    Fade* entries;
    long long capacity;
    long long growSize;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 2;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        Fade* data = entries;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = entries;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            entries = static_cast<Fade*>(allocator->Reallocate(data, newCapacity * sizeof(*entries)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*entries);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            entries = static_cast<Fade*>(allocator->Allocate(bytes));
        }
    }
};

struct ViewFadeState
{
    byte reserved[0x10];
    FadeStorage fades;
    int count;
};

struct Globals
{
    byte reserved[0x24];
    int tick;
};

extern "C" Globals* g_ClientGlobals_14171F448;
extern "C" void ClearViewFades_140770BC0(ViewFadeState*);

static __forceinline float NonNegative(float value)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(value)));
}
}

// @decomp va=0x1407705e0 symbol=QueueViewFade_1407705E0 status=cleaned name=QueueViewFade subsys=client_entities
extern "C" DECOMP_NOINLINE void QueueViewFade_1407705E0(
    ViewFadeState* state, float duration, float hold, unsigned char red,
    unsigned char green, unsigned char blue, unsigned char alpha, unsigned flags)
{
    if (flags & 0x10)
        ClearViewFades_140770BC0(state);

    const float fadeDuration = NonNegative(duration);
    const float holdDuration = NonNegative(hold);
    state->fades.EnsureCapacity(static_cast<long long>(state->count + 1));

    s64 index = state->count;
    u64 scaled;
    _addcarry_u64(0, index * 3, 0, &scaled);
    _ReadWriteBarrier();
    state->count = int(index + 1);
    _ReadWriteBarrier();
    Fade* entries = state->fades.entries;
    _ReadWriteBarrier();
    Fade& entry = *reinterpret_cast<Fade*>(reinterpret_cast<byte*>(entries) + scaled * 8);
    const int tick = g_ClientGlobals_14171F448->tick;
    entry.fadeIn = 0.0f;
    entry.fadeOut = 0.0f;
    entry.hold = holdDuration;
    entry.tick = tick;
    if ((flags & 3) == 3)
    {
        entry.fadeIn = fadeDuration;
        entry.fadeOut = fadeDuration;
    }
    else if (flags & 2)
        entry.fadeIn = fadeDuration;
    else if (flags & 1)
        entry.fadeOut = fadeDuration;

    entry.green = green;
    entry.blue = blue;
    entry.red = red;
    entry.alpha = alpha;
    entry.flags = flags;
}
} // namespace src_m2

// --- Merged from zq2c_weapon_callbacks.cpp ---
namespace src_m3 {
namespace ClientWeaponScriptCallbacks
{
struct Weapon
{
    byte pad[5];
    bool initialized;
    char name[82];
    u16 offsets[45];
    byte gap[6];
    void* callbacks[45];
    u16 projectileOffsets[5];
    byte gap2[6];
    void* projectileCallbacks[5];
    byte rest[0x6e4 - 0x258];
    char strings[1];
};
struct Entry
{
    byte pad[16];
    Weapon* weapon;
};
struct VM
{
    byte pad[0x38];
    int context;
};
struct Setting
{
    const char* name;
    const char* signature;
    int flags;
};
extern "C" Entry* weapons_142327DE8;
extern "C" VM* vm_14D4D9700;
extern "C" Setting settings_14172C930[45];
extern "C" Setting projectiles_14172C2B0[5];
extern "C" void* FindFunction_141055900(VM*, const char*, const char*, bool);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE const char* ContextName()
{
    switch (vm_14D4D9700->context)
    {
    case 0: return "SERVER";
    case 1: return "CLIENT";
    case 2: return "UI";
    default: return "";
    }
}

// @decomp va=0x1408e3d40 symbol=InitWeaponCallbacks_1408E3D40 status=cleaned name=InitWeaponCallbacks subsys=client_entities
extern "C" DECOMP_NOINLINE void InitWeaponCallbacks_1408E3D40(u16 index)
{
    Weapon* w = weapons_142327DE8[index].weapon;
    if (!vm_14D4D9700)
    {
        memset(w->callbacks, 0, sizeof(w->callbacks));
        memset(w->projectileCallbacks, 0, sizeof(w->projectileCallbacks));
        return;
    }
    _ReadWriteBarrier();
    if (w->initialized)
        return;
    VM* script = vm_14D4D9700;
    w->initialized = true;
    int context = script->context;
    for (int i = 0; i < 45; ++i)
    {
        Setting& setting = settings_14172C930[i];
        const char* name = w->strings + w->offsets[i];
        w->callbacks[i] = nullptr;
        if (!*name)
            continue;
        void* fn = FindFunction_141055900(vm_14D4D9700, name, setting.signature, false);
        if (!fn)
        {
            if ((setting.flags & 2) && context != 1)
                continue;
            if ((setting.flags & 1) && context != 0)
                continue;
            Error_140464C60("Weapon '%s' - Couldn't find callback function '%s' for setting '%s', in [%s] script.\n", w->name, name, setting.name, ContextName());
        }
        if ((setting.flags & 2) && context != 1)
            Error_140464C60("Weapon '%s' - Client-only callback function '%s' (specified for '%s') was found in [%s] script. This is probably not intended.\n", w->name, name, setting.name, ContextName());
        if ((setting.flags & 1) && context != 0)
            Error_140464C60("Weapon '%s' - Server-only callback function '%s' (specified for '%s') was found in [%s] script. This is probably not intended.\n", w->name, name, setting.name, ContextName());
        w->callbacks[i] = fn;
    }
    for (int i = 0; i < 5; ++i)
    {
        Setting& setting = projectiles_14172C2B0[i];
        const char* name = w->strings + w->projectileOffsets[i];
        w->projectileCallbacks[i] = nullptr;
        if (!*name)
            continue;
        void* fn = FindFunction_141055900(vm_14D4D9700, name, setting.signature, false);
        if (!fn)
            Error_140464C60("Weapon '%s' - Couldn't find projectile callback function '%s' for setting '%s', in [%s] script.\n", w->name, name, setting.name, ContextName());
        w->projectileCallbacks[i] = fn;
    }
}
}
} // namespace src_m3

// --- Merged from zq2e_entity_sound.cpp ---
namespace src_m4 {
using namespace ScriptNumeric;

extern "C" void CSquirrelVM_PopPendingError(void*, VM*);

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" Entity* SQUserData_CastType(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
extern "C" void SoundName_14095B480(const char*);
extern "C" u64 Dispatch_140956660(int);
static FORCEINLINE int RunSoundCommand(VM* vm, const char* function, int action)
{
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count - 1 != 2)
    {
        DevWarning_8ddb70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 2, count - 1);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : SQUserData_CastType(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        DevWarning_8ddb70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        DevWarning_8ddb70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    mode_1655B9644 = 3;
    index_1655B9660 = entity->id;
    SoundName_14095B480(sound);
    Dispatch_140956660(action);
    return 0;
}
}

// @decomp va=0x1409b5740 symbol=StopSoundOnEntityByName_1409B5740 status=cleaned name=Script::StopSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int StopSoundOnEntityByName_1409B5740(VM* vm)
{
    int result = RunSoundCommand(vm, "StopSoundOnEntityByName", 2);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b58e0 symbol=PauseSoundOnEntityByName_1409B58E0 status=cleaned name=Script::PauseSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int PauseSoundOnEntityByName_1409B58E0(VM* vm)
{
    int result = RunSoundCommand(vm, "PauseSoundOnEntityByName", 3);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b5a80 symbol=ResumeSoundOnEntityByName_1409B5A80 status=cleaned name=Script::ResumeSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int ResumeSoundOnEntityByName_1409B5A80(VM* vm)
{
    int result = RunSoundCommand(vm, "ResumeSoundOnEntityByName", 4);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

extern "C" volatile int flags_1655B9648;
static FORCEINLINE int RunUISoundCommand(VM* vm, const char* function, int action)
{
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count - 1 != 1)
    {
        DevWarning_8ddb70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 1, count - 1);
        return -1;
    }
    Value arg;
    const char* sound;
    StringArgument(vm, &vm->args[1], &sound, arg);
    if (!*sound)
    {
        DevWarning_8ddb70("%s: Sound name was empty string!\n", function);
        return -1;
    }
    mode_1655B9644 = 2;
    if (action == 4)
        flags_1655B9648 = 8;
    SoundName_14095B480(sound);
    Dispatch_140956660(action);
    return 0;
}

extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);

static FORCEINLINE int EmitUI(VM* vm, const char* function)
{
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count - 1 != 1)
    {
        DevWarning_8ddb70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 1, count - 1);
        return -1;
    }
    Value arg;
    const char* sound;
    StringArgument(vm, &vm->args[1], &sound, arg);
    if (!*sound)
    {
        DevWarning_8ddb70("%s: Sound name was empty string!\n", function);
        return -1;
    }
    mode_1655B9644 = 2;
    SoundName_14095B480(sound);
    flags_1655B9648 = 8;
    PushSound_1409A7890(function, 0, vm, sound, Dispatch_140956660(1));
    return 1;
}

// @decomp va=0x1409b6530 symbol=EmitUISound_1409B6530 status=cleaned name=Script::EmitUISound subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int EmitUISound_1409B6530(VM* vm)
{
    int result = EmitUI(vm, "EmitUISound");
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b6690 symbol=StopUISoundByName_1409B6690 status=cleaned name=Script::StopUISoundByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int StopUISoundByName_1409B6690(VM* vm)
{
    int result = RunUISoundCommand(vm, "StopUISoundByName", 2);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b68f0 symbol=PauseUISoundByName_1409B68F0 status=cleaned name=Script::PauseUISoundByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int PauseUISoundByName_1409B68F0(VM* vm)
{
    int result = RunUISoundCommand(vm, "PauseUISoundByName", 3);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b6a20 symbol=ResumeUISoundByName_1409B6A20 status=cleaned name=Script::ResumeUISoundByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int ResumeUISoundByName_1409B6A20(VM* vm)
{
    int result = RunUISoundCommand(vm, "ResumeUISoundByName", 4);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
} // namespace src_m4

// --- Merged from zq2e_hud_enemy.cpp ---
namespace src_m5 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* arg;
    if (count)
        arg = *args;
    SetText_1404FEE10(label->text, token, count ? &arg : nullptr, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Hud {
    byte pad[32];
    Label* label;
    int last;
    bool alternate;
};
struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Team {
    byte pad[0xa00];
    int score, alternate;
    byte unused[12];
    int id;
};
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" Team** teams_16447CB18;
extern "C" int count_16447CB30;
extern "C" int Score_1406CE200(Team*);
extern "C" int AlternateScore_1406CE230(Team*);
static FORCEINLINE Team* Find(int id)
{
    for (int i = 0; i < count_16447CB30; ++i)
        if (teams_16447CB18[i]->id == id)
            return teams_16447CB18[i];
    return nullptr;
}
}

// @decomp va=0x140970560 symbol=Hud_Enemy_140970560 status=cleaned name=HudAutoText::UpdateEnemyTeamScore subsys=hud_and_rui
extern "C" void Hud_Enemy_140970560(Hud* self)
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return;
    int localTeam = entry.player->team;
    int score = 0x7fffffff;
    int enemy;
    if (localTeam != 2)
    {
        if (localTeam != 3)
            return;
        enemy = localTeam - 1;
    }
    else
        enemy = 3;
    if (auto team = Find(enemy))
        score = self->alternate ? AlternateScore_1406CE230(team) : Score_1406CE200(team);
    if (self->last == score)
        return;
    self->last = score;
    if (score == 0x7fffffff)
        Update(self->label, "", nullptr, 0);
    else
    {
        char text[10];
        Format_14047CBE0(text, sizeof(text), "%d", score);
        const char* arg = text;
        Update(self->label, "#HudAutoText_EnemyTeamScore", &arg, 1);
    }
}
} // namespace src_m5

// --- Merged from zq2e_marker.cpp ---
namespace src_m6 {
namespace
{
struct Text { const char* data; s64 capacity, grow, size; };
struct Vector3 { float x, y, z; };
struct Marker
{
    Text text;
    Vector3 position;
    float scale;
    float color[4];
    bool active;
};
struct Item { Text name; Marker marker; };
struct Node { u16 left, right, parent, flags; Item item; };
struct Tree
{
    bool (*less)(const Item*, const Item*);
    Node* nodes;
    byte pad[16];
    u16 root, count;
};
extern "C" Tree base_142336AB0, second_142337370, third_142336AE0;
extern "C" int Mode_1409A3900();
extern "C" void Assign_14047FA30(Text*, const char*, u64);
extern "C" u16 Find_1409B0290(Tree*, const Text*);
extern "C" void Play_1409A40A0(Marker*, bool);
static FORCEINLINE void Clear(Text& text)
{
    using namespace BufferCleanup;
    if (text.grow >= 0 && text.data)
    {
        auto data = text.data;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(const_cast<char*>(data));
    }
}
static FORCEINLINE void Init(Text& out, const char* name)
{
    out.data = nullptr;
    out.capacity = 0;
    out.grow = 0;
    out.size = 0;
    Assign_14047FA30(&out, name, name ? strlen(name) + 1 : 0);
}
}

// @decomp va=0x1409A68F0 symbol=Hud_PlayMarker_1409A68F0 status=cleaned name=HudScript::PlayMarker subsys=hud_and_rui
extern "C" void Hud_PlayMarker_1409A68F0(const char* name, const Vector3* position, bool flag)
{
    u64 nameAddress;
    _addcarry_u64(0, 0, u64(name), &nameAddress);
    name = reinterpret_cast<const char*>(nameAddress);
    Tree* tree;
    switch (Mode_1409A3900())
    {
    case 2: tree = &second_142337370; break;
    case 3: tree = &third_142336AE0; break;
    case 1: tree = &base_142336AB0; break;
    default: tree = &base_142336AB0; break;
    }
    Text key;
    Init(key, name);
    tree = reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree))));
    u16 index = Find_1409B0290(tree, &key);
    if (index == 0xffff)
    {
        Clear(key);
        return;
    }
    auto source = &tree->nodes[index].item.marker;
    Clear(key);
    if (source)
    {
        alignas(16) Marker temp;
        temp.text.data = nullptr;
        temp.text.capacity = 0;
        temp.text.grow = 0;
        temp.text.size = 0;
        const char* text = !source->text.size ? "" : source->text.data;
        Assign_14047FA30(&temp.text, text, text ? strlen(text) + 1 : 0);
        temp.position = source->position;
        memcpy(&temp.scale, &source->scale, 16);
        temp.active = false;
        temp.position.x = _mm_cvtss_f32(_mm_set_ss(position->x));
        temp.color[3] = source->color[3];
        temp.position.z = position->z;
        temp.position.y = position->y;
        Play_1409A40A0(&temp, flag);
        Clear(temp.text);
    }
}
} // namespace src_m6

// --- Merged from zq2e_matchmaking_search.cpp ---
namespace src_m7 {
namespace
{
struct HudLabel
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(HudLabel*);
        void* slots1[66];
        void (*InvalidateLayout)(HudLabel*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(HudLabel*, u16);
        void* slots3[15];
        u16 (*SetText)(HudLabel*, const wchar_t*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Text
{
    byte reserved[0x20];
    HudLabel* label;
};
struct EngineClient
{
    struct Methods
    {
        void* slots0[113];
        int (*SearchState)(EngineClient*, int*, int*, int*);
        void* slots1[83];
        bool (*IsConnected)(EngineClient*);
    }* methods;
};
extern "C" EngineClient* g_Engine_14D415040;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

static FORCEINLINE void FinishLabel(HudLabel* label, const char* token)
{
    auto localize = g_Localize_14D40B388;
    auto methods = label->methods;
    const u16 index = methods->SetText(label, localize->methods->Find(localize, token));
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

}

// @decomp va=0x140972bc0 symbol=HudAutoText_UpdateMatchmakingSearch_140972BC0 status=cleaned name=HudAutoText_MatchmakingEmptyServerSearchState::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateMatchmakingSearch_140972BC0(Text* text)
{
    auto engine = g_Engine_14D415040;
    if (engine->methods->IsConnected(engine))
        return;
    engine = g_Engine_14D415040;
    int serverIndex, serverCount, unavailable;
    const int state = engine->methods->SearchState(engine, &serverIndex, &serverCount, &unavailable);
    HudLabel* label;

    static const char inactive[] = "#MATCHMAKING_SEARCHINACTIVE";
    static const char noServers[] = "#MATCHMAKING_NOSERVERS";
    static const char serverError[] = "#MATCHMAKING_SERVERERROR";
    static const char localError[] = "#MATCHMAKING_LOCALERROR";
    static const char gettingList[] = "#MATCHMAKING_GETTINGLIST";
    static const char connecting[] = "#MATCHMAKING_CONNECTING";
    switch (state)
    {
        case 0:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_SEARCHINACTIVE", nullptr, 0);
            return FinishLabel(label, inactive);
        case 1:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_NOSERVERS", nullptr, 0);
            return FinishLabel(label, noServers);
        case 2:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_SERVERERROR", nullptr, 0);
            return FinishLabel(label, serverError);
        case 3:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_LOCALERROR", nullptr, 0);
            return FinishLabel(label, localError);
        case 4:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_GETTINGLIST", nullptr, 0);
            return FinishLabel(label, gettingList);
        case 5:
        {
            char current[32], total[32];
            Format_14047CBE0(current, sizeof(current), "%i", serverIndex + 1);
            Format_14047CBE0(total, sizeof(total), "%i", serverCount);
            label = text->label;
            const char* params[2];
            params[0] = current;
            *static_cast<const char* volatile*>(&params[1]) = total;
            SetText_1404FEE10(label->image, "#MATCHMAKING_CONNECTING",
                reinterpret_cast<const char**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(params)))), 2);
            return FinishLabel(label, connecting);
        }
        default:
            return;
    }
}
} // namespace src_m7

// --- Merged from zq2e_player_navigation.cpp ---
namespace src_m8 {
namespace
{
struct PlayerRow
{
    struct Methods
    {
        void* (*Handle)(PlayerRow*);
        void* slots[37];
        void (*SetVisible)(PlayerRow*, bool);
        bool (*IsVisible)(PlayerRow*);
    }* methods;
    byte reserved1[0x178];
    s64 previous;
    byte reserved2[0x20];
    s64 next;
};
struct PlayerList
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(PlayerList*, bool, bool);
    }* methods;
    byte reserved1[0x2e0];
    PlayerRow** rows;
    byte reserved2[0x10];
    int count;
    byte reserved3[0xb8];
    byte navigationFlags;
    byte reserved4[6];
    bool wrap;
    byte reserved5[4];
    void (*onRowUpdated)(PlayerList*, PlayerRow*);
};
static_assert(offsetof(PlayerList, rows) == 0x2e8, "Player row array offset");
static_assert(offsetof(PlayerList, count) == 0x300, "Player row count offset");

struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[78];
        void* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void ResolveLink(s64 handle)
{
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(handle)) != -1)
    {
        auto panel = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (panel)
            g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, panel, g_Module_167F4FAF0);
    }
}

static FORCEINLINE s64 MakeLink(PlayerRow* row)
{
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    return methods->MakeHandle(vgui, row->methods->Handle(row));
}
}

// @decomp va=0x1409442b0 symbol=UpdatePlayerList_1409442B0 status=cleaned name=UpdatePlayerList subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdatePlayerList_1409442B0(PlayerList* list)
{
    for (int i = 0; i != list->count; ++i)
    {
        auto row = list->rows[i];
        ResolveLink(row->previous);
        row->previous = -1;
        row = list->rows[i];
        ResolveLink(row->next);
        row->next = -1;
    }

    if (list->navigationFlags & 1)
    {
        int i = 0;
        PlayerRow* previous = nullptr;
        while (i != list->count)
        {
            if (list->rows[i]->methods->IsVisible(list->rows[i]))
            {
                previous = list->rows[i];
                ++i;
                break;
            }
            ++i;
        }

        const auto first = previous;
        for (; i != list->count; ++i)
        {
            auto row = list->rows[i];
            if (row->methods->IsVisible(row))
            {
                ResolveLink(previous->next);
                previous->next = MakeLink(row);
                ResolveLink(row->previous);
                row->previous = MakeLink(previous);
                previous = reinterpret_cast<PlayerRow*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(row))));
            }
        }

        if (first && list->wrap)
        {
            ResolveLink(first->previous);
            first->previous = previous ? MakeLink(previous) : -1;
            ResolveLink(previous->next);
            previous->next = MakeLink(first);
        }
    }
    if (list->onRowUpdated)
    {
        for (int i = 0; i != list->count; ++i)
            list->onRowUpdated(list, list->rows[i]);
    }
}

// @decomp va=0x140943f60 symbol=PlayerList_FilterRows_140943F60 size=320 status=cleaned name=CPlayerList::vfunc_273 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PlayerList_FilterRows_140943F60(PlayerList* list, bool (*filter)(PlayerRow*))
{
    for (int i = 0; i < list->count; ++i)
    {
        auto* row = list->rows[i];
        // The filter may replace the row at this index.
        const bool visible = filter(row);
        if (visible)
        {
            auto* current = list->rows[i];
            current->methods->SetVisible(current, true);
        }
        else
        {
            auto* current = list->rows[i];
            current->methods->SetVisible(current, false);
        }
    }
    for (int pass = 0; pass < list->count - 1; ++pass)
    {
        for (int i = 0; i < list->count - pass - 1; ++i)
        {
            if (list->rows[i + 1]->methods->IsVisible(list->rows[i + 1]) &&
                !list->rows[i]->methods->IsVisible(list->rows[i]))
            {
                auto row = list->rows[i];
                list->rows[i] = list->rows[i + 1];
                list->rows[i + 1] = row;
            }
        }
    }
    UpdatePlayerList_1409442B0(list);
    list->methods->InvalidateLayout(list, false, false);
}
} // namespace src_m8

// --- Merged from zq2r_offhand_ammo.cpp ---
namespace src_m9 {
namespace
{
struct HudLabel
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(HudLabel*);
        void* slots1[66];
        void (*InvalidateLayout)(HudLabel*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(HudLabel*, u16);
        void* slots3[15];
        u16 (*SetText)(HudLabel*, const wchar_t*);
        u16 (*SetTextToken)(HudLabel*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Weapon
{
    byte reserved[0x1334];
    int ammo;
};

struct Player
{
    byte reserved1[0x16dc];
    u32 offhand[2];
    byte reserved2[0xb5c];
    byte* scriptData;
};

struct EntityEntry
{
    void* entity;
    u32 serial;
    byte reserved[0x14];
};

struct EntityHandle
{
    u16 index;
    volatile u16 serial;
};

struct HudAmmoText
{
    byte reserved[0x20];
    HudLabel* label;
    int lastAmmo;
};

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" EntityHandle g_LocalPlayerHandle_14172E9CC;
extern "C" EntityEntry g_EntityEntries_141F33F58[];
extern "C" u32 g_PlayerClassDataOffset_1423880E0;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

// Keep the two formatting branches separate when inlining the label update.
extern "C" void SetPilotText_1404FEE10(void*, const char*, const char**, int);

static const char TitanToken_141497F98[] = "#HudAutoText_TitanOffhandWeaponAmmo0";
static const char PilotToken_141497F70[] = "#HudAutoText_PilotOffhandWeaponAmmo0";
static const char TitanToken_141497ED0[] = "#HudAutoText_TitanOffhandWeaponAmmo1";
static const char PilotToken_141497EA8[] = "#HudAutoText_PilotOffhandWeaponAmmo1";

template <unsigned Slot>
static FORCEINLINE void Update(HudAmmoText* text, const char* titanToken, const char* pilotToken)
{
    union
    {
        unsigned handle;
        struct { unsigned entityIndex : 16; unsigned serial : 16; };
    };
    handle = *reinterpret_cast<const u32*>(&g_LocalPlayerHandle_14172E9CC);
    if (handle == 0xffffffff)
        return;
    auto& playerEntry = g_EntityEntries_141F33F58[size_t(entityIndex)];
    if (playerEntry.serial != g_LocalPlayerHandle_14172E9CC.serial)
        return;
    auto player = static_cast<Player*>(playerEntry.entity);
    if (!player)
        return;

    constexpr int unknownAmmo = 0x7fffffff;
    int ammo;
    auto weaponHandle = player->offhand[Slot];
    if (weaponHandle == 0xffffffff)
        ammo = unknownAmmo;
    else
    {
        auto& entry = g_EntityEntries_141F33F58[static_cast<u16>(weaponHandle)];
        auto weapon = entry.serial == (weaponHandle >> 16) ? static_cast<Weapon*>(entry.entity) : nullptr;
        ammo = unknownAmmo;
        if (weapon)
            ammo = weapon->ammo;
    }
    if (text->lastAmmo == ammo)
        return;
    text->lastAmmo = ammo;

    HudLabel* label;
    union
    {
        const HudLabel::Methods* methods;
        const void* table;
    };
    u16 textIndex;
    if (ammo == unknownAmmo)
    {
        label = text->label;
        SetText_1404FEE10(label->image, "", nullptr, 0);
        auto emptyMethods = label->methods;
        textIndex = emptyMethods->SetTextToken(label, "");
        _ReadWriteBarrier();
        methods = emptyMethods;
    }
    else
    {
        char number[10];
        Format_14047CBE0(number, sizeof(number), "%d", ammo);
        const char* args[] = { number };
        unsigned offset = g_PlayerClassDataOffset_1423880E0;
        int mode = *reinterpret_cast<const int*>(offset + player->scriptData);
        bool titan = mode == 1 || mode == 3;
        label = text->label;
        void* image = label->image;
        const char* token;
        if (titan)
        {
            SetText_1404FEE10(image, titanToken, args, 1);
            _ReadWriteBarrier();
            token = Slot == 0 ? TitanToken_141497F98 : TitanToken_141497ED0;
        }
        else
        {
            SetPilotText_1404FEE10(image, pilotToken, args, 1);
            _ReadWriteBarrier();
            token = Slot == 0 ? PilotToken_141497F70 : PilotToken_141497EA8;
        }
        auto localize = g_Localize_14D40B388;
        methods = label->methods;
        textIndex = methods->SetText(label, localize->methods->Find(localize, token));
    }

    methods->SetTextIndex(label, textIndex);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}
}

// @decomp va=0x140971b00 symbol=HudAutoText_UpdateOffhandAmmo0_140971B00 status=cleaned name=HudAutoText_OffhandWeaponAmmo0::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandAmmo0_140971B00(HudAmmoText* text)
{
    Update<0>(text, "#HudAutoText_TitanOffhandWeaponAmmo0", "#HudAutoText_PilotOffhandWeaponAmmo0");
}

// @decomp va=0x140971cc0 symbol=HudAutoText_UpdateOffhandAmmo1_140971CC0 status=cleaned name=HudAutoText_OffhandWeaponAmmo1::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandAmmo1_140971CC0(HudAmmoText* text)
{
    Update<1>(text, "#HudAutoText_TitanOffhandWeaponAmmo1", "#HudAutoText_PilotOffhandWeaponAmmo1");
}
} // namespace src_m9

// --- Merged from zq2r_offhand_name.cpp ---
namespace src_m10 {
namespace
{
struct HudLabel
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(HudLabel*);
        void* slots1[66];
        void (*InvalidateLayout)(HudLabel*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(HudLabel*, u16);
        void* slots3[15];
        u16 (*SetText)(HudLabel*, const wchar_t*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Weapon
{
    byte reserved[8];
    u32 handle;
    byte pad[0x1864];
    const char* name;
};

struct Player
{
    byte reserved1[0x16dc];
    u32 offhand[2];
    byte reserved2[0xb5c];
    byte* scriptData;
};

struct EntityEntry
{
    void* entity;
    u32 serial;
    byte reserved[0x14];
};

struct EntityHandle
{
    u16 index;
    volatile u16 serial;
};

struct HudWeaponNameText
{
    byte reserved[0x20];
    HudLabel* label;
    u32 lastWeapon;
};

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" EntityHandle g_LocalPlayerHandle_14172E9CC;
extern "C" EntityEntry g_EntityEntries_141F33F58[];
extern "C" u32 g_PlayerClassDataOffset_1423880E0;
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

static FORCEINLINE Weapon* ResolveWeapon(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const EntityEntry& entry = g_EntityEntries_141F33F58[static_cast<u16>(handle)];
        if (entry.serial == (handle >> 16))
            return static_cast<Weapon*>(entry.entity);
    }
    return nullptr;
}

static FORCEINLINE void FinishLabel(HudLabel* label, const char* token)
{
    auto localize = g_Localize_14D40B388;
    auto methods = label->methods;
    const u16 textIndex = methods->SetText(label, localize->methods->Find(localize, token));
    methods->SetTextIndex(label, textIndex);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

template <unsigned Slot>
static FORCEINLINE void Update(HudWeaponNameText* text, const char* weaponToken, const char* weaponLookup)
{
    union { unsigned handle; struct { unsigned entityIndex : 16; unsigned serial : 16; }; };
    handle = *reinterpret_cast<const u32*>(&g_LocalPlayerHandle_14172E9CC);
    if (handle == 0xffffffff)
        return;
    const auto& playerEntry = g_EntityEntries_141F33F58[size_t(entityIndex)];
    if (playerEntry.serial != g_LocalPlayerHandle_14172E9CC.serial)
        return;
    auto player = static_cast<Player*>(playerEntry.entity);
    if (!player)
        return;

    union { u32 current; struct { u16 index; u16 version; }; };
    current = player->offhand[Slot];
    union { Weapon* weapon; void* entity; };
    weapon = ResolveWeapon(current);
    union { u32 previous; struct {u16 slot; u16 generation; }; };
    previous = text->lastWeapon;
    union { Weapon* last; void* prevEntity; };
    last = ResolveWeapon(previous);
    if (last == weapon)
        return;

    u64 weaponAddress;
    _addcarry_u64(0, u64(weapon), 0, &weaponAddress);
    auto activeWeapon = reinterpret_cast<Weapon*>(weaponAddress);
    text->lastWeapon = weapon ? weapon->handle : 0xffffffff;
    auto label = text->label;
    static const char titanLookup[] = "#HudAutoText_TitanNoWeaponName";
    static const char pilotLookup[] = "#HudAutoText_PilotNoWeaponName";
    if (weapon)
    {
        const char* args[] = {activeWeapon->name};
        SetText_1404FEE10(label->image, weaponToken, args, 1);
        FinishLabel(label, weaponLookup);
    }
    else
    {
        const auto playerClass = *reinterpret_cast<const int*>(player->scriptData + g_PlayerClassDataOffset_1423880E0);
        bool titan = playerClass == 1 || playerClass == 3;
        void* image = label->image;
        if (titan)
        {
            SetText_1404FEE10(image, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
            FinishLabel(label, titanLookup);
        }
        else
        {
            SetText_1404FEE10(image, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
            FinishLabel(label, pilotLookup);
        }
    }
}
}

// @decomp va=0x1409717a0 symbol=HudAutoText_UpdateOffhandName0_1409717A0 status=cleaned name=HudAutoText_OffhandWeaponName0::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandName0_1409717A0(HudWeaponNameText* text)
{
    static const char lookup[] = "#HudAutoText_OffhandWeaponName0";
    Update<0>(text, "#HudAutoText_OffhandWeaponName0", lookup);
}

// @decomp va=0x140971950 symbol=HudAutoText_UpdateOffhandName1_140971950 status=cleaned name=HudAutoText_OffhandWeaponName1::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandName1_140971950(HudWeaponNameText* text)
{
    static const char lookup[] = "#HudAutoText_OffhandWeaponName1";
    Update<1>(text, "#HudAutoText_OffhandWeaponName1", lookup);
}
} // namespace src_m10

// --- Merged from zq2r_weapon_name.cpp ---
namespace src_m11 {
namespace
{
template<class T>
static FORCEINLINE T* Address(T* p)
{
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &result);
    return reinterpret_cast<T*>(result);
}

struct HudLabel
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(HudLabel*);
        void* slots1[66];
        void (*InvalidateLayout)(HudLabel*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(HudLabel*, u16);
        void* slots3[15];
        u16 (*SetText)(HudLabel*, const wchar_t*);
        u16 (*SetTextAnsi)(HudLabel*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;

struct Entity
{
    byte reserved[8];
    unsigned handle;
    byte reserved2[0x16f4 - 12];
    unsigned weapons[4];
    byte reserved3[0x1870 - 0x1704];
    const char* names[2];
    byte reserved4[0x2240 - 0x1880];
    byte* state;
};

struct EntitySlot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" unsigned g_PlayerHandle_14172E9CC;
extern "C" u16 g_PlayerSerial_14172E9CE;
extern "C" unsigned g_StateOffset_1423880E0;
extern "C" Entity* GetWeaponInSlot_1407CF710(Entity*, unsigned);
extern "C" const char* StringGet_14047FB40(void*);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

struct Text
{
    byte reserved[0x20];
    HudLabel* label;
    unsigned weapon, slot;
    void* format;
};

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntitySlot& slot = g_EntitySlots_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE void SetLabel(HudLabel* label, void* image, const char* token, const char** args, int count)
{
    SetText_1404FEE10(image, token, args, count);
    auto methods = label->methods;
    u16 index = *token == '#' ? methods->SetText(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token)) : methods->SetTextAnsi(label, token);
    Address(methods)->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

template<int Name>
static FORCEINLINE void UpdateName(Text* self)
{
    unsigned handle = g_PlayerHandle_14172E9CC;
    if (handle == ~0u)
        return;
    EntitySlot& playerSlot = g_EntitySlots_141F33F58[u16(handle)];
    if (playerSlot.serial != g_PlayerSerial_14172E9CE)
        return;
    Entity* player = playerSlot.entity;
    if (!player)
        return;
    Entity* weapon = GetWeaponInSlot_1407CF710(player, self->slot);
    if (!weapon)
        weapon = Resolve(player->weapons[self->slot]);
    if (Resolve(self->weapon) == weapon)
        return;
    self->weapon = weapon ? weapon->handle : ~0u;
    if (weapon)
    {
        const char* name = weapon->names[Name];
        const char* format = StringGet_14047FB40(&self->format);
        SetLabel(self->label, self->label->image, format, &name, 1);
    }
    else
    {
        unsigned offset = g_StateOffset_1423880E0;
        _ReadWriteBarrier();
        int mode = *reinterpret_cast<int*>(offset + player->state);
        bool titan = mode == 1 || mode == 3;
        HudLabel* label = self->label;
        void* image = label->image;
        _ReadBarrier();
        if (titan)
            SetLabel(label, image, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
        else
            SetLabel(label, image, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
    }
}
}

// @decomp va=0x140970e90 symbol=UpdateActiveWeaponName_140970E90 status=cleaned name=HudAutoText_ActiveWeaponName::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateActiveWeaponName_140970E90(Text* self)
{
    UpdateName<0>(self);
}

// @decomp va=0x1409710d0 symbol=UpdateActiveWeaponShortName_1409710D0 status=cleaned name=HudAutoText_ActiveWeaponShortName::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateActiveWeaponShortName_1409710D0(Text* self)
{
    UpdateName<1>(self);
}
} // namespace src_m11


namespace
{
struct ViewEffectsState
{
    byte pad[0x3f0];
    u64 shakeState;
};

extern "C" void PurgeEntityVector_140770BC0(ViewEffectsState*);
extern "C" u64 g_ShakeState_1422E3670;
}

// @decomp va=0x14076f9d0 symbol=ViewEffects_Clear_14076F9D0 status=cleaned name=CViewEffects::Clear subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewEffects_Clear_14076F9D0(ViewEffectsState* effects)
{
    effects->shakeState = 0;
    PurgeEntityVector_140770BC0(effects);
}

// @decomp va=0x14076f9e0 symbol=ViewEffects_ClearShake_14076F9E0 status=cleaned name=CViewEffects::ClearShake subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewEffects_ClearShake_14076F9E0()
{
    g_ShakeState_1422E3670 = 0;
}
