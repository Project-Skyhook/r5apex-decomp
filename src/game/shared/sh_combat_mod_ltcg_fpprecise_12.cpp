// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_server_collect.cpp ---
namespace src_m0 {
namespace ServerWeaponCollect
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" u16 g_Ids_142371A50[35];

// @decomp va=0x140ffcf80 symbol=CollectWeaponIds_140FFCF80 status=cleaned name=CollectWeaponIds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollectWeaponIds_140FFCF80(Weapon* self, u16* out)
{
    byte* player = Resolve(self->Field<unsigned>(0x11f0));
    using IsPlayer = bool(*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[0x2e8/8](player))
        return 0;
    int count = 0;
    for (int i=0; i<35; ++i)
        if (player[0x636c+i])
            out[count++] = g_Ids_142371A50[i];
    if (self->Field<int>(0x2930) == 1)
        out[count++] = *reinterpret_cast<volatile u16*>(&g_Ids_142371A50[12]);
    if (player[0x74a6])
        out[count++] = *reinterpret_cast<u16*>(player + 0x74a4);
    return count;
}
}
} // namespace src_m0

// --- Merged from zqwc_server_glove_sequence.cpp ---
namespace src_m1 {
extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Prepare_140BF1500(byte*);
extern "C" byte* Header_140B38A40(byte*);
extern "C" int Transition_140B41910(byte*, int, int, int*);
extern "C" void Play_140B470B0(byte*, int, float, bool);
extern "C" void Refresh_140F93800(byte*);
extern "C" int FindBodygroup_140B4F470(byte*, const char*);
extern "C" void SetBodygroup_140B4F520(byte*, int, int);
extern "C" void Attach_140BF55E0(byte*, byte*);

// @decomp va=0x140f9c840 symbol=GloveSequence_140F9C840 status=cleaned name=GloveSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GloveSequence_140F9C840(byte* self, int sequence, int next)
{
    Prepare_140BF1500(self);
    byte* model = Resolve(Field<unsigned>(self, 0x633c));
    Field<void(**)(byte*, int, int)>(model, 0)[0xf8/8](model, 0, -1);
    int current = Field<int>(model, 0xfe0);
    int direction = 1;
    byte* hdr = Header_140B38A40(model);
    int play;
    if (!hdr)
        play = _mm_cvtsi128_si32(_mm_cvtsi32_si128(sequence));
    else
    {
        play = Transition_140B41910(hdr, current, sequence, &direction);
        if (direction != 1)
            {
            _ReadWriteBarrier();
            play = -1;
        }
    }
    if (play != sequence && play != -1)
    {
        Play_140B470B0(model, play, 0.f, true);
        Changed(self);
        Field<int>(self, 0x691c) = sequence;
    }
    else
    {
        Play_140B470B0(model, sequence, 0.f, true);
        Changed(self);
        Field<int>(self, 0x691c) = -1;
    }
    int cycle = (Field<int>(model, 0xda4) + 1) & 15;
    if (Field<int>(model, 0xda4) != cycle)
    {
        Changed(model);
        Field<int>(model, 0xda4) = cycle;
    }
    if (Field<byte>(model, 0xfc) != 1)
    {
        Changed(model);
        Field<byte>(model, 0xfc) = 1;
    }
    Refresh_140F93800(model);
    int standard = FindBodygroup_140B4F470(model, "glove_default");
    if (standard >= 0)
    {
        int animated = FindBodygroup_140B4F470(model, "glove_animated");
        if (animated >= 0)
        {
            SetBodygroup_140B4F520(model, standard, 0);
            SetBodygroup_140B4F520(model, animated, 1);
        }
    }
    Attach_140BF55E0(self, model);
    if (Field<float>(self, 0x687c) != 0.f)
    {
        Field<void(**)(byte*, byte*)>(self, 0x6870)[0](self + 0x6870, self + 0x687c);
        Field<float>(self, 0x687c) = 0.f;
    }
    Changed(self);
    Field<int>(self, 0x6914) = 5;
    _ReadWriteBarrier();
    Changed(self);
    Field<byte>(self, 0x6918) = 0;
    _ReadWriteBarrier();
    if (Field<int>(self, 0x691c) == -1)
    {
        Changed(self);
        Field<int>(self, 0x691c) = next;
        _ReadWriteBarrier();
        Changed(self);
        Field<int>(self, 0x6920) = -1;
    }
    else
    {
        Changed(self);
        Field<int>(self, 0x6920) = next;
    }
}
} // namespace src_m1

// --- Merged from zqwc_server_grapple_detach.cpp ---
namespace src_m2 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry.serial)) == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}


namespace ServerGrapple
{
struct Vector { float x, y, z; };
extern "C" void** g_Teams_165C56460;
extern "C" int g_TeamCount_165C56478;
extern "C" void Detach_140EC13A0(byte*, byte*);
extern "C" void SetState_140CFA4A0(byte*, int, int);
extern "C" const Vector* Velocity_140B38820(byte*);
extern "C" bool Apply_140F9F340(byte*, byte*, bool, Vector*);
extern "C" void Clear_140BCF0E0(byte*, int);
extern "C" void SetVelocity_140D01D90(byte*, Vector*);
extern "C" bool CheckGrapple_140F9EC30(byte*, byte*, bool);
extern "C" void Adjust_140F9F160(byte*, Vector*);

static FORCEINLINE void* Team(byte* entity)
{
    int index = Field<int>(entity, 0x594);
    return index >= 0 && index < g_TeamCount_165C56478 ? g_Teams_165C56460[index] : nullptr;
}

// @decomp va=0x140f98170 symbol=GrappleDetach_140F98170 status=cleaned name=GrappleDetach subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrappleDetach_140F98170(byte* self, byte* target, bool check, Vector* velocity)
{
    using Predicate = bool (*)(byte*);
    if (target)
    {
        if (Field<Predicate*>(target, 0)[0x230/8](target))
            Detach_140EC13A0(Field<Predicate*>(target, 0)[0x230/8](target) ? target : nullptr, self);
        else if (Field<Predicate*>(target, 0)[0x2e8/8](target) && Team(target) != Team(self))
        {
            if (Field<byte>(target, 0x308) == 12)
                SetState_140CFA4A0(target, 2, 0);
            Vector v;
            const Vector* source = Velocity_140B38820(target);
            __m128d xy = _mm_load_sd((const double*)source);
            int z = *(volatile int*)&source->z;
            _mm_store_sd((double*)&v, xy);
            *(int*)&v.z = z;
            if (Apply_140F9F340(target, self, false, &v))
                Clear_140BCF0E0(target, 0);
            SetVelocity_140D01D90(target, &v);
        }
    }
    if (velocity)
    {
        if (check)
        {
            if (!Resolve(Field<unsigned>(self, 0x3c4)) || !CheckGrapple_140F9EC30(self, target, true))
                return;
            Adjust_140F9F160(self, velocity);
        }
        else if (!Apply_140F9F340(self, target, true, velocity))
            return;
        Clear_140BCF0E0(self, 0);
    }
}
}
} // namespace src_m2

// --- Merged from zqwc_server_impact.cpp ---
namespace src_m3 {
namespace ServerWeaponImpact
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


struct Vector { float x, y, z; };
struct alignas(16) Effect
{
    Vector origin, start, normal;
    float padding[3];
    unsigned flags;
    unsigned entity, source;
    float scale;
    int value[2];
    int color[2];
    byte attachment;
    int params[2];
    int count;
    int extra[2];
    int effect;
    byte enabled;
    int index;
    byte unused[12];
    byte custom;
    byte tail[12];
};
struct Trace
{
    Vector start;
    float pad;
    Vector end;
    float pad2;
    Vector normal;
    byte reserved[28];
    byte surface;
    byte spare[11];
    int kind;
    byte extra[8];
    Weapon* target;
    int part;
};
extern "C" void DispatchTempEffect_140E1EEB0(const char*, const Effect*, u64);
extern "C" bool IsSpecial_140F924A0(Weapon*, Weapon*, int, int, int);

// @decomp va=0x141017800 symbol=MissileImpact_141017800 status=cleaned name=MissileImpact subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileImpact_141017800(const Trace& trace, const Vector& offset, int effect, Weapon* source, unsigned flags)
{
    Effect data;
    data.scale = 1.f;
    data.padding[0] = 0;
    data.padding[1] = 0;
    data.padding[2] = 0;
    data.color[0] = data.color[1] = 0;
    data.attachment = 0;
    data.value[0] = data.value[1] = 0;
    data.params[0] = data.params[1] = 0;
    data.extra[0] = data.extra[1] = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.index = -1;
    data.origin.x = trace.end.x;
    data.origin.y = trace.end.y;
    data.origin.z = trace.end.z;
    if (trace.end.x == trace.start.x && trace.end.y == trace.start.y && trace.end.z == trace.start.z)
    {
        data.start.x = trace.end.x - offset.x;
        data.start.y = trace.end.y - offset.y;
        data.start.z = trace.end.z - offset.z;
    }
    else
    {
        data.start.x = trace.start.x;
        data.start.y = trace.start.y;
        data.start.z = trace.start.z;
    }
    data.normal.x = trace.normal.x;
    data.normal.y = trace.normal.y;
    data.normal.z = trace.normal.z;
    data.effect = effect;
    data.attachment = trace.surface;
    Weapon* hit = trace.target;
    data.entity = hit ? hit->Field<unsigned>(8) : ~0u;
    data.source = source ? source->Field<unsigned>(8) : ~0u;
    using Check = bool (*)(Weapon*);
    using Get = Weapon* (*)(Weapon*);
    u64 bits = 0;
    if (hit)
    {
        Weapon* target = hit;
        if (hit->Field<byte>(0x4ac))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x310)));
            target = !other ? hit : other;
        }
        else if (!hit->Field<Check*>(0)[0x2e8 / 8](hit))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x310)));
            if (other && other->Field<Check*>(0)[0x2e8 / 8](other))
                target = other;
        }
        Weapon* parent = target->Field<Get*>(0)[0x480 / 8](target);
        bits = (!parent ? target->Field<int>(0xab8) : parent->Field<int>(0xab8)) > 0;
        if (target->Field<Check*>(0)[0x330 / 8](target))
            bits |= 2;
        if (target->Field<Check*>(0)[0x2e8 / 8](target))
        {
            Weapon* player = target->Field<Check*>(0)[0x2e8 / 8](target) ? target : nullptr;
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->Field<unsigned>(0x6128) >> 15)) & 1)
                bits |= 4;
        }
        if (IsSpecial_140F924A0(source, hit, trace.part, 10, 32))
            bits |= 8;
        if (trace.kind == 1)
            bits |= hit->Field<Check*>(0)[0x2d0 / 8](hit) ? 32 : 16;
    }
    data.flags = unsigned(bits) | flags;
    DispatchTempEffect_140E1EEB0("MissileImpact", &data, source ? source->Field<u64>(0xae8) : ~0ull);
}
}
} // namespace src_m3

// --- Merged from zqwc_server_owner_event.cpp ---
namespace src_m4 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



namespace
{
struct ScriptArg
{
    union { void* object; bool value; int number; float real; };
    int pad;
    union { int type; struct { short flags; short kind; }; };
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);


extern "C" int g_CallbackSeeds_14172C944[][6];

static DECOMP_NOINLINE bool CallWeaponMethod_140FFFD20(byte* self, int method, int, ScriptArg* result, ScriptArg* input, bool top)
{
    void** callbacks = reinterpret_cast<void**>(self + 0x1678);
    if (!callbacks[method])
        return false;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    void* context = nullptr;
    if (top)
    {
        byte* vm = Field<byte*>(static_cast<byte*>(g_ScriptVM_14D4EA680), 8);
        ScriptArg object = Field<ScriptArg*>(vm, 0x88)[Field<unsigned>(vm, 0x78) - 1];
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].object = handle;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else if (input)
    {
        alignas(16) ScriptArg arg = *input;
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].type = 0x230000;
        args[0].object = handle;
        args[1] = arg;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else
    {
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg arg;
        arg.type = 0x230000;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], &arg, 1, result, context);
    }
    return true;
}


namespace ServerOwnerEvent
{
__declspec(dllexport) bool Dispatch(byte* self, int method, ScriptArg* result, ScriptArg* input, bool top)
{
    return CallWeaponMethod_140FFFD20(self, method, 0, result, input, top);
}

struct VM
{
    byte gap[0x78];
    unsigned top;
    byte pad[12];
    ScriptArg* stack;
};
extern "C" void SetOwner_141000020(byte*,byte*);
extern "C" void SetTime_140FEA8A0(byte*,float);
extern "C" void Start_141063280(VM*,int);
extern "C" void Push_140B38340(VM*,byte*);
extern "C" void Bind_1410633B0(VM*,int);
extern "C" int g_Event_1427D4F28;
extern "C" int g_Old_1427D4EF8;
extern "C" int g_New_1427D4ED8;

struct Object
{
    void (**vtable)(Object*);
    unsigned refs;
};
struct Slot
{
    u64 type;
    Object* object;
};


template<class T> FORCEINLINE void Clear(byte* self, size_t offset)
{
    T& value = Field<T>(self,offset);
    if (value!=T())
    {
        byte* state = self+0x1258;
        Field<void(**)(byte*,void*)>(state,0)[0](state,&value);
        value=T();
    }
}

FORCEINLINE bool IsOwner(byte* player)
{
    return player && Field<bool(**)(byte*)>(player,0)[0x2e8/8](player);
}

FORCEINLINE bool IsPlayer(byte* player)
{
    return Field<bool(**)(byte*)>(player,0)[0x230/8](player);
}

// @decomp va=0x1410001a0 symbol=OwnerEvent_1410001A0 status=cleaned name=OwnerEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OwnerEvent_1410001A0(byte* self,byte* oldOwner,byte* owner)
{
    if (IsOwner(oldOwner))
    {
        Clear<bool>(self,0x129b);
        Clear<bool>(self,0x1294);
        Clear<bool>(self,0x1295);
        Clear<bool>(self,0x1298);
        Clear<bool>(self,0x1297);
        Clear<bool>(self,0x1299);
        Clear<float>(self,0x1290);
        Clear<bool>(self,0x12ac);
    }
    SetOwner_141000020(self,owner && Field<bool(**)(byte*)>(owner,0)[0x2e8/8](owner) ? owner : nullptr);
    if (oldOwner && IsPlayer(oldOwner))
    {
        byte* p = IsPlayer(oldOwner) ? oldOwner : nullptr;
        Field<void(**)(byte*,byte*)>(p,0)[0xec8/8](p,self);
        SetTime_140FEA8A0(self,0.f);
    }
    if (owner && IsPlayer(owner))
    {
        byte* p = IsPlayer(owner) ? owner : nullptr;
        Field<void(**)(byte*,byte*)>(p,0)[0xed0/8](p,self);
    }
    if (Field<void*>(self,0x1690))
    {
        VM* vm = Field<VM*>(static_cast<byte*>(g_ScriptVM_14D4EA680),8);
        Start_141063280(vm,g_Event_1427D4F28);
        Push_140B38340(vm,oldOwner);
        Bind_1410633B0(vm,g_Old_1427D4EF8);
        Push_140B38340(vm,owner);
        Bind_1410633B0(vm,g_New_1427D4ED8);
        CallWeaponMethod_140FFFD20(self,3,0,nullptr,nullptr,true);
        unsigned index = vm->top - 1;
        vm->top = index;
        Slot& slot = reinterpret_cast<Slot*>(vm->stack) [index];
        unsigned type = unsigned(slot.type);
        slot.type = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type&0x8000000)))
        {
            Object* object = slot.object;
            slot.object = nullptr;
            _addcarry_u32(0,object->refs,0xffffffffu,&object->refs);
            if (!object->refs)
                object->vtable[1](object);
        }
        else
            slot.object = nullptr;
    }
}
}
} // namespace src_m4

// --- Merged from zqwc_server_projectile_callbacks.cpp ---
namespace src_m5 {
// Source Engine game/shared: Server projectile callbacks.

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte pad[16];
    int tick;
};
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte reserved[0x30];
    float interval;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);
// The notification reads the entity in RDX and ignores the flags in ECX.
extern "C" void Notify_140D36A30(unsigned, byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

extern "C" void ProjectileThink_140FABD80(byte*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" const char* g_Velocity_14172C2F8;
extern "C" const char* g_Position_14172C310;

// @decomp va=0x140fab010 symbol=ProjectileCallbacks_140FAB010 status=cleaned name=ProjectileCallbacks subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileCallbacks_140FAB010(byte* self)
{
    byte*& def = Field<byte*>(self, 0x1228);
    if (def)
    {
        Field<void*>(self, 0x2398) = Field<void*>(def, 0x230);
        _ReadWriteBarrier();
        Field<void*>(self, 0x23a0) = Field<void*>(def, 0x238);
        Field<void*>(self, 0x23a8) = Field<void*>(def, 0x240);
        Field<void* volatile>(self, 0x23b0) = Field<void*>(def, 0x248);
        void* position = Field<void*>(def, 0x250);
        Field<void*>(self, 0x23b8) = position;
        _ReadWriteBarrier();
        if (Field<void*>(self, 0x23b0) && position)
        {
            Warn_140464C60("Weapon %s has both %s and %s defined; pick one", def + 6, g_Velocity_14172C2F8, g_Position_14172C310);
            Field<void*>(self, 0x23b0) = nullptr;
        }
    }
    else
    {
        Field<void*>(self, 0x2398) = nullptr;
        Field<void*>(self, 0x23a0) = nullptr;
        Field<void*>(self, 0x23a8) = nullptr;
        Field<void*>(self, 0x23b0) = nullptr;
        Field<void*>(self, 0x23b8) = nullptr;
        _ReadWriteBarrier();
    }
    if (!Field<void*>(self, 0x23b0) && !Field<void*>(self, 0x23b8))
    {
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x98)[index].callback = nullptr;
        index = GetIndex(self, "PST");
        int& tick = Field<ThinkSlot*>(self, 0x98)[index].tick;
        if (tick != -1)
            tick = -1;
        SetThinkActive_140B5D0B0(self, false);
    }
    else
    {
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x98)[index].callback = ProjectileThink_140FABD80;
        float time = g_ThinkGlobals_14D4EC368->time;
        int next = time == -1.f ? -1 : int(time / g_ThinkGlobals_14D4EC368->interval + 0.5f);
        index = GetIndex(self, "PST");
        int& tick = Field<ThinkSlot*>(self, 0x98)[index].tick;
        if (tick != next)
            tick = next;
        unsigned flags = Field<unsigned>(self, 0x230);
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> 22)) & 1)
        {
            if (next != -1)
                Field<unsigned>(self, 0x230) = (flags &= ~(1u << 22));
        }
        else if (next == -1 && Field<int>(self, 0xc4) < 0)
        {
            for (int i = 0; i < Field<int>(self, 0xb0); ++i)
                if (Field<ThinkSlot*>(self, 0x98)[i].tick >= 0)
                    goto done;
            Field<unsigned>(self, 0x230) = (flags |= 1 << 22);
        }
    done:
        Notify_140D36A30(flags, self);
    }
}
} // namespace src_m5

// --- Merged from zqwc_server_projectile_scan.cpp ---
namespace src_m6 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
struct Vec3 { float x, y, z; };
extern "C" void Transform_140D00790(byte*);
extern "C" int g_Frame_14D4EA6DC;
extern "C" int g_NpcCount_1657894C0;
extern "C" byte** g_Npcs_1657894A8;
extern "C" int g_ExtraCount_1427D1458;
extern "C" byte** g_Extras_1427D1440;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);

struct Scan
{
    bool (**methods)(Scan*, byte*);
    Vec3 from, to, bounds;
    float distanceSquared;
    int frame;
    float strength;
    byte* projectile;
    byte* owner;
    int team;
};
extern "C" bool (*g_ScanMethods_1415A73D0[])(Scan*, byte*);

static FORCEINLINE Vec3& Origin(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
    return Field<Vec3>(self, 0x450);
}

// @decomp va=0x140fad340 symbol=ProjectileScan_140FAD340 status=cleaned name=ProjectileScan subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileScan_140FAD340(byte* self)
{
    if (Field<float>(self, 0x1f20) <= 0.f)
        return;
    Scan scan;
    scan.methods = g_ScanMethods_1415A73D0;
    Vec3& previous = Field<Vec3>(self, 0x11f0);
    scan.from.x = previous.x;
    scan.from.y = previous.y;
    scan.from.z = previous.z;
    Vec3& current = Origin(self);
    scan.to.x = current.x;
    scan.to.y = current.y;
    scan.to.z = current.z;
    float range = Field<float>(self, 0x1f20);
    scan.bounds.z = scan.bounds.y = scan.bounds.x = range;
    scan.distanceSquared = range * range;
    scan.frame = g_Frame_14D4EA6DC;
    scan.strength = Field<float>(self, 0x1f24);
    scan.projectile = self;
    scan.owner = Resolve(Field<unsigned>(self, 0x3a0));
    scan.team = Field<int>(self, 0x594);

    for (int i = 1; i <= Field<int>(g_WeaponGlobals_14D4EC368, 0x34); ++i)
    {
        if (i <= 0 || i > Field<int>(g_WeaponGlobals_14D4EC368, 0x34) || short(i) == -1)
            continue;
        byte* player = Field<byte*>(Field<byte*>(g_WeaponGlobals_14D4EC368, 0x78), 0x3c040 + 8 * size_t(short(i)));
        if (player && Field<int>(player, 0x6300) != 2 && !(player[0x230] & 1) && player[0x6e39]
            && !player[0x499] && !scan.methods[0](&scan, player))
            break;
    }
    byte** npc = g_NpcCount_1657894C0 > 0 ? g_Npcs_1657894A8 : nullptr;
    for (int i = 0; i < g_NpcCount_1657894C0; ++i, ++npc)
        if (!((*npc)[0x230] & 1) && !(*npc)[0x499] && !scan.methods[0](&scan, *npc))
            break;
    byte** extra = g_ExtraCount_1427D1458 ? g_Extras_1427D1440 : nullptr;
    for (int i = 0; i < g_ExtraCount_1427D1458; ++i, ++extra)
        if (!((*extra)[0x230] & 1) && !scan.methods[0](&scan, *extra))
            break;

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x10) + 0.1f;
    int tick = time == -1.f ? -1 : int(time / Field<float>(g_WeaponGlobals_14D4EC368, 0x44) + 0.5f);
    int index = FindThink_140B5CCB0(self, "PFSET");
    if (index == -1)
        index = RegisterThink_140B5CD50(self, "PFSET");
    int& next = Field<int>(Field<byte*>(self, 0x98), 32 * size_t(index) + 0x18);
    if (next != tick)
        next = tick;
    SetThinkActive_140B5D0B0(self, tick != -1);
    Vec3& pos = Origin(self);
    previous.x = pos.x;
    previous.y = pos.y;
    previous.z = pos.z;
}
} // namespace src_m6

// --- Merged from zqwc_server_projectile_think.cpp ---
namespace src_m7 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
extern "C" double fabs(double);
extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" Vec3* Velocity_140FAB9A0(byte*, Vec3*, float, float);
extern "C" Vec3* Position_140FABBE0(byte*, Vec3*, float);
extern "C" Vec3* Origin_140B38600(byte*);
extern "C" void SetVelocity_140D01D90(byte*, const Vec3&);
extern "C" void Angles_14042C5D0(const Vec3&, Vec3*);
extern "C" void SetAngles_140D018F0(byte*, const Vec3&);
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);

static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// @decomp va=0x140fabd80 symbol=ProjectileThink_140FABD80 status=cleaned name=ProjectileThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileThink_140FABD80(byte* self)
{
    float dt = Field<float>(g_WeaponGlobals_14D4EC368, 0x30);
    if (self[0x2400] && dt > 0.f)
    {
        Vec3 velocity;
        Vec3 result;
        if (Field<void*>(self, 0x23b0))
        {
            Vec3 temp;
            Vec3* v = Velocity_140FAB9A0(self, &temp, Field<float>(g_WeaponGlobals_14D4EC368, 0x10), dt);
            velocity.x = v->x;
            velocity.y = v->y;
            velocity.z = v->z;
        }
        else if (Field<void*>(self, 0x23b8))
        {
            Vec3& next = result;
            Position_140FABBE0(self, &next, Field<float>(g_WeaponGlobals_14D4EC368, 0x10));
            Vec3& pos = *Origin_140B38600(self);
            float scale = 1.f / dt;
            velocity.x = (next.x - pos.x) * scale;
            velocity.y = (next.y - pos.y) * scale;
            velocity.z = (next.z - pos.z) * scale;
        }
        else
            return;
        result.z = velocity.z;
        result.y = velocity.y;
        result.x = velocity.x;
        SetVelocity_140D01D90(self, result);
        if (!Field<bool(**)(byte*)>(self, 0)[0x378/8](self))
        {
            float x = float(fabs(double(velocity.x)));
            float y = float(fabs(double(velocity.y)));
            float z = float(fabs(double(velocity.z)));
            if (!(Max(Max(x, y), z) <= 0.01f))
            {
                Vec3 angles;
                Angles_14042C5D0(result, &angles);
                SetAngles_140D018F0((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), angles);
            }
        }
    }

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
    int tick = time == -1.f ? -1 : int(time / Field<float>(g_WeaponGlobals_14D4EC368, 0x44) + 0.5f);
    int index = FindThink_140B5CCB0(self, "PST");
    if (index == -1)
        index = RegisterThink_140B5CD50(self, "PST");
    int& next = Field<int>(Field<byte*>(self, 0x98), 32 * size_t(index) + 0x18);
    if (next != tick)
        next = tick;
    SetThinkActive_140B5D0B0(self, tick != -1);
}
} // namespace src_m7
