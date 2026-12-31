// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"

// --- Merged from sw4_soundscape_trigger_large.cpp ---
namespace src_u0 {
// Server CTriggerSoundscape trigger soundscape spawn.

namespace SoundscapeTrigger
{
struct Trigger
{
    char pad[0x38];
    void (*think)(Trigger*);
    char reserved[0xcb0];
    char soundscapeName[128];
    int soundscape;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* globals_14D4EC368;
extern byte system_1427B6EC8;
extern void Spawn_140CFA810(Trigger*);
extern int Lookup_140C95E10(void*, const char*);
extern void InitTrigger_140E271F0(Trigger*);
extern void Think_140E097B0(Trigger*);
extern void SetNextThink_140B5CEC0(Trigger*, float, const char*);
}
using namespace SoundscapeTrigger;

// @decomp va=0x140e09650 symbol=TriggerSoundscapeSpawn_140E09650 status=cleaned name=CTriggerSoundscape::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerSoundscapeSpawn_140E09650(Trigger* self)
{
    Spawn_140CFA810(self);
    if (self->soundscapeName[0])
        self->soundscape = Lookup_140C95E10(&system_1427B6EC8, self->soundscapeName);
    InitTrigger_140E271F0(self);
    self->think = Think_140E097B0;
    SetNextThink_140B5CEC0(self, float(globals_14D4EC368->curtime + 0.2), nullptr);
}
} // namespace src_u0

// --- Merged from sw4_spawn_lists_large.cpp ---
namespace src_u1 {
// Server collect spawn points and collect team spawn points.

namespace SpawnLists
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
}
using namespace SpawnLists;


// @decomp va=0x140e19d00 symbol=CollectSpawnPoints_140E19D00 status=cleaned name=CollectSpawnPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectSpawnPoints_140E19D00(VM* vm, EntityList* list)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < list->count; ++i)
    {
        u8* entity = list->items[i];
        if (!(entity[0x230] & 1))
            Append(vm, entity);
    }
    return 1;
}

// @decomp va=0x140e19e10 symbol=CollectTeamSpawnPoints_140E19E10 status=cleaned name=CollectTeamSpawnPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectTeamSpawnPoints_140E19E10(VM* vm, EntityList* list)
{
    NewArray_141062040(vm, 0);
    int team = -1;
    const Value& arg = vm->args[1];
    if (arg.type & 0x4000000)
        team = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    for (int i = 0; i < list->count; ++i)
    {
        u8* entity = list->items[i];
        if (static_cast<s64>(team) != -1 && *reinterpret_cast<int*>(entity + 0x594) != team)
            continue;
        if (!(entity[0x230] & 1))
            Append(vm, entity);
    }
    return 1;
}
} // namespace src_u1

// --- Merged from sw4_spawner_lookup_large.cpp ---
namespace src_u2 {
// Server get spawner array by class name.

namespace SpawnerSearch
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& out, Value& name)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    out = arg.stringObject + 0x40;
}
extern "C" void Push_141065150(VM*, Value);
extern u8* spawners_165D2D670[];
extern s64 count_165DAD670;
}
using namespace SpawnerSearch;

// @decomp va=0x140e5d0e0 symbol=GetSpawnerArrayByClassName_140E5D0E0 status=cleaned name=GetSpawnerArrayByClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetSpawnerArrayByClassName_140E5D0E0(VM* vm)
{
    const char* name = nullptr;
    Value typeName;
    Name(vm, 1, name, typeName);
    NewArray_141062040(vm, 0);
    if (name && *name)
    {
        for (int i = 0; i < count_165DAD670; ++i)
        {
            auto entity = spawners_165D2D670[i];
            if (byte(*reinterpret_cast<unsigned*>(entity + 0xd8) >> 6) & 1)
                continue;
            if (!*reinterpret_cast<void**>(entity + 0xb38))
                continue;
            const char* type = *reinterpret_cast<const char**>(entity + 0xb20);
            if (!*type || strcmp(type, name))
                continue;
            if (auto object = GetInstance_140B5EB70(entity))
            {
                Push_141065150(vm, *object);
                Append_1410621F0(vm, -2);
            }
        }
    }
    else
        Error_1408DDB70("GetSpawnerArrayByClassName(): No class name given.\n");
    return Finish(vm, 1);
}
} // namespace src_u2

// --- Merged from sw4_stop_camera_large.cpp ---
namespace src_u3 {
// Server stop camera.

namespace TriggerCamera
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
using Entity = byte;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Globals { byte pad[16]; float time; };
extern Globals* globals_14D4EC368;
extern float zero_167215070[3];
extern void SetView_140DD4540(byte*, byte*, bool);
extern void SetSolidFlags_140B72A90(byte*, u32);
extern void RestoreMode_140B60A40(byte*, byte);
extern void SetVelocity_140D026B0(byte*, const float*);

struct Handle
{
    u32 value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == value >> 16 ? slot.entity : nullptr;
    }
};
static FORCEINLINE void RemoveFlag(u32* field, u32 mask)
{
    u32 next = *field & ~mask;
    if (*field != next)
    {
        byte* entity = reinterpret_cast<byte*>(field) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(entity))[223](entity, field);
        *field = next;
    }
}
}
using namespace TriggerCamera;



// @decomp va=0x140e2e860 symbol=StopCamera_140E2E860 status=cleaned name=StopCamera subsys=server_and_world
extern "C" DECOMP_NOINLINE void StopCamera_140E2E860(byte* self)
{
    Handle& owner = *reinterpret_cast<Handle*>(self + 0xb10);
    if (owner.Get())
    {
        byte* player = owner.Get();
        if (!player[0x499])
        {
            if (byte(*reinterpret_cast<u32*>(self + 0x5b4) >> 5) & 1)
            {
                byte* collision = player + 0x328;
                SetSolidFlags_140B72A90(collision, *reinterpret_cast<u32*>(collision + 0x28) & ~4u);
            }
            SetView_140DD4540(player, nullptr, true);
            RemoveFlag(reinterpret_cast<u32*>(player + 0x234), 16);
            RemoveFlag(reinterpret_cast<u32*>(owner.Get() + 0x234), 32);
            if (player[0x5afc] != 1)
            {
                using Notify = void (*)(byte*, byte*);
                (*reinterpret_cast<Notify**>(player + 0x5a90))[0](player + 0x5a90, player + 0x5afc);
                player[0x5afc] = 1;
            }
        }
        RestoreMode_140B60A40(owner.Get(), self[0xb84]);
        player[0x6201] = 1;
    }
    *reinterpret_cast<int*>(self + 0xb34) = 0;
    *reinterpret_cast<void**>(self + 0x38) = nullptr;
    SetVelocity_140D026B0(self, zero_167215070);
}
} // namespace src_u3

// --- Merged from sw4_system_cleanup_large.cpp ---
namespace src_u4 {
// Server destroy prop and destroy soundscape system.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140CE49C0(void*);
extern "C" void Delete_1401B3280(void*, size_t);

extern "C" void DestroyPropBase_140CC5120(void*);
extern "C" void ClearProp_140D7AD70(void*);
extern "C" void* propMethods_141547BC8;
extern "C" void* propSecondary_141564728;
extern "C" int propCount_14D4ECEF0;
extern "C" void ClearNodes_140E5CF50(void*);
extern "C" void DestroySystem_140BBF470(void*);
extern "C" void* systemMethods_1414D92F8;
extern "C" void* soundMethods_1414DA7E0;
extern "C" void DestroyMember_140C95F10(void*);
extern "C" void ClearList_1401E2E60(Vector*);
}

// @decomp va=0x140df8620 symbol=DestroyProp_140DF8620 status=cleaned name=DestroyProp subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyProp_140DF8620(byte* self)
{
    --propCount_14D4ECEF0;
    *reinterpret_cast<void***>(self) = &propMethods_141547BC8;
    *reinterpret_cast<void***>(self + 0x11f0) = &propSecondary_141564728;
    auto data = self + 0x12f8;
    ClearProp_140D7AD70(data);
    reinterpret_cast<Vector*>(data + 8)->Shutdown();
    DestroyOutput_140D0D0C0(self + 0x1248);
    DestroyOutput_140D0D0C0(self + 0x1220);
    DestroyOutput_140D0D0C0(self + 0x11f8);
    DestroyPropBase_140CC5120(self);
}

// @decomp va=0x140e09e20 symbol=DestroySoundscapeSystem_140E09E20 status=cleaned name=DestroySoundscapeSystem subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySoundscapeSystem_140E09E20(byte* self)
{
    auto lists = reinterpret_cast<Vector*>(self + 0x50);
    for (s64 i = lists->count - 1; i >= 0; --i)
    {
        auto list = static_cast<Vector*>(lists->elements) + i;
        ClearList_1401E2E60(list);
        list->PurgeStorage();
        list->PurgeStorage();
    }
    lists->Shutdown();
    reinterpret_cast<Vector*>(self + 0x28)->Shutdown();
    DestroyMember_140C95F10(self + 0x18);
    *reinterpret_cast<void***>(self) = &soundMethods_1414DA7E0;
    DestroySystem_140BBF470(self);
    *reinterpret_cast<void***>(self) = &systemMethods_1414D92F8;
    DestroySystem_140BBF470(self);
}
} // namespace src_u4

// --- Merged from sw4_trigger_finish_large.cpp ---
namespace src_u5 {
// Server fire trigger result.

namespace TriggerResult
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace TriggerResult;



struct TriggerResult::Entity
{
    char pad[0x38];
    void (*think)(Entity*);
    char reserved[0x574];
    unsigned flags;
    char data[0x728];
    Output onTrigger;
    char extra[0x14];
    float lookTimeTotal;
    char gap[8];
    bool timeoutFired;
    unsigned activator;
    Output onTimeout;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void Remove_140E0FF80(Entity*);

static FORCEINLINE void RemoveIfOnce(Entity* self)
{
    if (byte(self->flags >> 7) & 1)
    {
        self->think = Remove_140E0FF80;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
    }
}

// @decomp va=0x140e2a000 symbol=FireTriggerResult_140E2A000 status=cleaned name=FireTriggerResult subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireTriggerResult_140E2A000(Entity* self, Entity* other, bool timeout)
{
    if (timeout)
    {
        Variant value;
        Fire_140D0D140(&self->onTimeout, value, other, self, 0.0f);
        self->timeoutFired = true;
    }
    else
    {
        Variant value;
        Fire_140D0D140(&self->onTrigger, value, other, self, 0.0f);
        self->lookTimeTotal = -1.0f;
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    RemoveIfOnce(self);
}
} // namespace src_u5

// --- Merged from sw4_trigger_outputs_large.cpp ---
namespace src_u6 {
// Server fire start touch all, fire end touch all, fire trigger output, and related helpers.

namespace TriggerSignals
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace TriggerSignals;


struct TriggerSignals::Entity
{
    char pad[0xb90];
    bool disabled;
    char reserved[7];
    Output startTouch;
    Output startTouchAll;
    Output endTouch;
    Output endTouchAll;
    Output touching;
    Output notTouching;
    char data[0x18];
    int touchCount;
};

// @decomp va=0x140e27550 symbol=FireStartTouchAll_140E27550 status=cleaned name=FireStartTouchAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireStartTouchAll_140E27550(Entity* self, Entity* other)
{
    Variant value;
    Fire_140D0D140(&self->startTouchAll, value, other, self, 0.0f);
}

// @decomp va=0x140e275b0 symbol=FireEndTouchAll_140E275B0 status=cleaned name=FireEndTouchAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireEndTouchAll_140E275B0(Entity* self, Entity* other)
{
    Variant value;
    Fire_140D0D140(&self->endTouchAll, value, other, self, 0.0f);
}

// @decomp va=0x140e29860 symbol=FireTriggerOutput_140E29860 status=cleaned name=FireTriggerOutput subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireTriggerOutput_140E29860(Entity* self, Input* input)
{
    Variant value;
    auto output = reinterpret_cast<Output*>(reinterpret_cast<char*>(self) + 0xce0);
    Fire_140D0D140(output, value, input->activator, self, 0.0f);
}

// @decomp va=0x140e26d50 symbol=TestTriggerTouch_140E26D50 status=cleaned name=TestTriggerTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void TestTriggerTouch_140E26D50(Entity* self)
{
    if (self->disabled)
        return;
    if (self->touchCount)
    {
        Variant value;
        Fire_140D0D140(&self->touching, value, self, self, 0.0f);
    }
    else
    {
        Variant value;
        Fire_140D0D140(&self->notTouching, value, self, self, 0.0f);
    }
}
} // namespace src_u6

// --- Merged from sw4_trigger_state_large.cpp ---
namespace src_u7 {
// Server gravity touch and set teleport target.

namespace TriggerState
{
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* next[(0x4f8 - 0x2f0) / 8];
    float (*GetGravity)(Entity*);
    void* rest[(0x898 - 0x500) / 8];
    void (*Enable)(Entity*);
    void (*Disable)(Entity*);
};
struct Entity
{
    Methods* methods;
    int handle;
    char reserved[0xc4];
    const char* target;
    char pad[0x278];
    unsigned solidFlags;
    char state[0x264];
    float gravity;
    char debug[0x24];
    unsigned overlays;
    char tail[0x52c];
    int activator;
    char more[0x34];
    int active;
};
struct Input { Entity* activator; Entity* caller; char parameter[24]; };
extern const char* GetString_140C947A0(void*);
}
using namespace TriggerState;


// @decomp va=0x140e2b2b0 symbol=GravityTouch_140E2B2B0 status=cleaned name=GravityTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void GravityTouch_140E2B2B0(Entity* self, Entity* other)
{
    if (other->methods->IsPlayer(other))
        other->gravity = self->methods->GetGravity(self);
}

// @decomp va=0x140e2ab10 symbol=SetTeleportTarget_140E2AB10 status=cleaned name=SetTeleportTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeleportTarget_140E2AB10(Entity* self, Input* input)
{
    const char* name = GetString_140C947A0(input->parameter);
    self->target = name && *name ? name : nullptr;
}
} // namespace src_u7

// --- Merged from sw4_utilities_large.cpp ---
namespace src_u8 {
// Server util screen fade, util remove immediate, and util set model.

namespace ServerUtilities
{
struct Entity;
struct Methods
{
    void* first;
    void (*Destroy)(Entity*, int);
    void* reserved[(0x430 - 16) / 8];
    void (*UpdateOnRemove)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte pad[0x50];
    short index;
    byte more[0x1e];
    const char* name;
    byte data[0x1b0];
    unsigned flags;
    const char* className;
};
struct Player { byte pad[0x6300]; s32 state; };
struct Globals
{
    byte pad[0x34];
    s32 maxClients;
    byte gap[0x40];
    byte* edicts;
};
extern Globals* gpGlobals_14D4EC368;
struct Color { byte r, g, b, a; };
struct Fade { u16 duration, hold, flags; Color color; };
extern void SendFade_140E37D50(Fade*, Player*);

static FORCEINLINE u16 FadeTime(float seconds)
{
    int value = int(seconds * 64.0f);
    if (value < 0)
        value = 0;
    if (value > 65535)
        value = 65535;
    return u16(value);
}

static FORCEINLINE void BuildFade(Fade& fade, const Color& color, float duration, float hold, int flags)
{
    fade.duration = FadeTime(duration);
    fade.hold = FadeTime(hold);
    fade.color.r = color.r;
    fade.color.g = color.g;
    fade.color.b = color.b;
    fade.color.a = color.a;
    fade.flags = u16(flags);
}

extern int deferred_14D4ECC74;
extern void QueueRemoval_140E37010(void*);
extern void Warning_1408DDC70(const char*, ...);
struct ModelInfo;
struct ModelMethods
{
    void* reserved[2];
    int (*GetModelIndex)(ModelInfo*, const char*);
};
struct ModelInfo { ModelMethods* methods; };
extern ModelInfo* modelInfo_14D4EC360;
extern void SetModelIndex_140B61940(Entity*, int);
}
using namespace ServerUtilities;

// @decomp va=0x140e38170 size=221 symbol=BroadcastScreenFade_140E38170 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BroadcastScreenFade_140E38170(const Color& color, float duration, float hold)
{
    Fade fade;
    fade.duration = FadeTime(duration);
    const u16 holdTime = FadeTime(hold);
    fade.color.r = color.r;
    fade.color.g = color.g;
    fade.color.b = color.b;
    static_cast<volatile Fade&>(fade).color.a = color.a;
    fade.hold = holdTime;
    Globals* globals = static_cast<Globals* volatile&>(gpGlobals_14D4EC368);
    fade.flags = 2;
    for (s32 i = 1; i <= globals->maxClients; ++i)
    {
        if (i > 0 && i <= globals->maxClients && static_cast<s16>(i) != -1)
        {
            Player* player = *reinterpret_cast<Player**>(globals->edicts + static_cast<s64>(static_cast<s16>(i)) * 8 + 0x3c040);
            if (player && player->state != 2)
            {
                SendFade_140E37D50(&fade, player);
                globals = gpGlobals_14D4EC368;
            }
        }
    }
}

// @decomp va=0x140e38250 symbol=UTIL_ScreenFade_140E38250 status=cleaned name=UTIL_ScreenFade subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_ScreenFade_140E38250(Player* player, const Color& color, float duration, float hold, int flags)
{
    Fade fade;
    BuildFade(fade, color, duration, hold, flags);
    if (player)
        SendFade_140E37D50(&fade, player);
}

// @decomp va=0x140e37170 symbol=UTIL_RemoveImmediate_140E37170 status=cleaned name=UTIL_RemoveImmediate subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_RemoveImmediate_140E37170(Entity* entity)
{
    if (!entity || *reinterpret_cast<byte*>(&entity->flags) & 1)
        return;
    if (deferred_14D4ECC74)
    {
        QueueRemoval_140E37010(reinterpret_cast<byte*>(entity) + 0x40);
        return;
    }
    entity->flags |= 1;
    entity->methods->UpdateOnRemove(entity);
    entity->methods->Destroy(entity, 1);
}

// @decomp va=0x140e38da0 symbol=UTIL_SetModel_140E38DA0 status=cleaned name=UTIL_SetModel subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_SetModel_140E38DA0(Entity* entity, const char* model)
{
    int index = modelInfo_14D4EC360->methods->GetModelIndex(modelInfo_14D4EC360, model);
    if (index < 0)
    {
        Warning_1408DDC70("%i/%s - %s:  UTIL_SetModel:  modelname '%s' is not precached\n",
                           entity->index != -1 ? entity->index : 0,
                           entity->className ? entity->className : "",
                           entity->name ? entity->name : "", model);
        return;
    }
    SetModelIndex_140B61940(entity, index);
}
} // namespace src_u8

// --- Merged from sw4_view_vectors_large.cpp ---
namespace src_u9 {
// Server get view up, get view right, and get view forward.

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern void GetAngles_140BE0A20(void*, Vector*);
extern void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
extern void Forward_14042C150(const Vector&, Vector*);

static FORCEINLINE int PushVector(VM* vm, const Vector& direction)
{
    VectorValue value;
    value.x = direction.x;
    value.y = direction.y;
    value.z = direction.z;
    value.type = 0x40000;
    return Push(vm, reinterpret_cast<const Value&>(value));
}
}
using namespace ScriptView;

// @decomp va=0x140e76420 symbol=GetViewUp_140E76420 status=cleaned name=GetViewUp subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewUp_140E76420(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        AngleVectors_14042C3A0(angles, nullptr, nullptr, &direction);
    }
    return PushVector(vm, direction);
}

// @decomp va=0x140e76500 symbol=GetViewRight_140E76500 status=cleaned name=GetViewRight subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewRight_140E76500(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        AngleVectors_14042C3A0(angles, nullptr, &direction, nullptr);
    }
    return PushVector(vm, direction);
}

// @decomp va=0x140e765e0 symbol=GetViewForward_140E765E0 status=cleaned name=GetViewForward subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewForward_140E765E0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        Forward_14042C150(angles, &direction);
    }
    return PushVector(vm, direction);
}
} // namespace src_u9
