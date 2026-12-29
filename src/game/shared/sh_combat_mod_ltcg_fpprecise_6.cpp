// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqwc_client_missile_trace.cpp ---
namespace src_m0 {
namespace ClientMissileTrace
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];

struct Vector { float x, y, z; };
FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

struct Trace
{
    Vector start;
    float pad0;
    Vector end;
    float pad1;
    Vector normal;
    float pad2;
    float fraction;
    byte reserved[0x16];
    u16 flags;
    byte tail[0x134];
};
struct Filter
{
    void* table;
    int group;
    Weapon* skip;
    void* extra;
    int flags;
};
struct alignas(16) Ray
{
    byte data[0x50];
    void* transform;
    byte pad[0xc];
    int flags;
};
struct TraceEngine;
using TraceRay = void (*)(TraceEngine*, Ray*, int, Filter*, Trace*);
struct TraceEngine { TraceRay* methods; };
extern "C" TraceEngine* g_Trace_14D413E80;
extern "C" byte g_Filter_141478F30[];
extern "C" byte* g_Debug_14232E468;
extern "C" void CopyTrace_140220BF0(Trace*, Trace*);
extern "C" void InitLineRay_1401D1EB0(Ray*, Vector*, Vector*);
extern "C" void DebugTrace_1405A9CA0(Trace*, Vector*);
extern "C" void Clear_1407F12F0(byte*);
extern "C" void TraceHeight_1408AF220(Vector*, float, float, Trace*);
extern "C" void MissileImpact_140A54400(const Trace&, const Vector&, int, Weapon*, unsigned);
extern "C" void AirImpact_140A54770(int, Vector*, Vector*, int);
extern "C" void Finish_1409E5810(Weapon*);

// @decomp va=0x140a04d40 symbol=MissileTrace_140A04D40 status=cleaned name=MissileTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileTrace_140A04D40(Weapon* self, Trace* provided)
{
    using Get = Vector* (*)(Weapon*);
    using Read = void (*)(Weapon*, Vector*);
    using Offset = void (*)(Weapon*, Vector*, int, int);
    Vector offset;
    self->Field<Offset*>(0)[0x288/8](self, &offset, 0, 0);
    Trace tr;
    if (provided)
        CopyTrace_140220BF0(&tr, provided);
    else
    {
        Vector* end = self->Field<Get*>(0)[8](self);
        Filter filter;
        filter.table = g_Filter_141478F30;
        filter.group = 0;
        filter.skip = self;
        filter.flags = 0;
        filter.extra = nullptr;
        Ray ray;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, &self->Field<Vector>(0x24f8), end);
        ray.flags = 0;
        filter.group = 0;
        g_Trace_14D413E80->methods[3](g_Trace_14D413E80, &ray, 0x46404033, &filter, &tr);
        if (*(int*)(g_Debug_14232E468+0x6c))
            DebugTrace_1405A9CA0(&tr, end);
    }
    self->Field<unsigned>(0x98)&=~0x800u;
    self->Field<bool>(0x754) = false;
    if (self->Field<bool>(0x484))
    {
        Clear_1407F12F0(&self->Field<byte>(0x458));
        self->Field<bool>(0x484) = false;
    }
    if (!(tr.flags & 4))
    {
        if (tr.fraction < 1.f)
        {
            Weapon* source = Resolve(self->Field<unsigned>(0x43c));
            int effect = self->Field<int>(0x131c);
            Trace local;
            TraceHeight_1408AF220(&tr.end, tr.end.z, tr.end.z+100.f, &local);
            if (local.fraction==1.f)
                MissileImpact_140A54400(tr, offset, effect, source, 0);
        }
        else
        {
            Vector origin;
            self->Field<Read*>(0)[0x270/8](self, &origin);
            AirImpact_140A54770(0, &origin, self->Field<Get*>(0)[9](self), self->Field<int>(0x131c));
        }
    }
    Finish_1409E5810(self);
}
}
} // namespace src_m0

// --- Merged from zqwc_client_mod_event.cpp ---
namespace src_m1 {
namespace ClientWeaponModEvent
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" void* g_ModCallback_1417232B8;
extern "C" byte* volatile g_ClientGlobals_14171F448;
extern "C" bool ResolveMod_1408E7080(const char*, byte*, volatile int*);
extern "C" const char* Name_1409E5930(Weapon*, byte*, int, bool);
extern "C" bool ApplyMods_1408E6440(u32, void*, byte*, bool, bool, int);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Refresh_1409E6A30(Weapon*);
extern "C" void Refresh_1409E6B50(Weapon*);
extern "C" void Refresh_1409E65A0(Weapon*);
extern "C" void Refresh_1409E6AD0(Weapon*);

static FORCEINLINE const char* Name(Weapon* self)
{
    return Name_1409E5930(self, &self->Field<byte>(0x1340), self->Field<int>(0x1318), self->Field<bool>(0x2504));
}

// @decomp va=0x1409ed9f0 symbol=ClientModEvent_1409ED9F0 status=cleaned name=ClientModEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientModEvent_1409ED9F0(Weapon* self, Weapon* actor, Weapon* target)
{
    using Check = bool(*)(Weapon*);
    if (!(*reinterpret_cast<Check**>(self))[0x3c0/8](self))
        return;
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    auto callback = g_ModCallback_1417232B8;
    if (!callback || !self->Field<byte*>(0x1330))
        return;
    union { ScriptArg args[3]; char previous[80]; };
    {
        void* first = actor ? ScriptHandle_1407D9330(actor) : nullptr;
        byte* info = self->Field<byte*>(0x1330);
        void* second = ScriptHandle_1407D9330(target);
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[1].object = second;
        args[2].flags = 0;
        args[2].kind = 34;
        args[2].object = info + 6;
        args[0].object = first;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, args, 3, &result, nullptr);
    }
    auto mod = static_cast<const char*>(result.object);
    if (!mod || !*mod)
        return;
    byte* info = self->Field<byte*>(0x1330);
    volatile int index;
    if (!ResolveMod_1408E7080(mod, info, &index))
        return;
    strcpy(previous, Name(self));
    byte* globals = g_ClientGlobals_14171F448;
    unsigned mask = 1u << index;
    self->Field<unsigned>(0x1310) |= mask;
    unsigned mods = self->Field<unsigned>(0x1310);
    self->Field<volatile unsigned>(0x1314) = mask;
    int mode = *reinterpret_cast<int*>((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)globals)) + 0x3c);
    ApplyMods_1408E6440(mods, info, &self->Field<byte>(0x1340), mode == 3, mode == 2, mask);
    self->Field<unsigned>(0x27dc) = self->Field<unsigned>(0x1310);
    if (self->Field<bool>(0x1fce) && Compare_140466D30(previous, Name(self)))
    {
        Refresh_1409E6A30(self);
        Refresh_1409E6B50(self);
        Refresh_1409E65A0(self);
        Refresh_1409E6AD0(self);
    }
}
}
} // namespace src_m1

// --- Merged from zqwc_client_models.cpp ---
namespace src_m2 {
namespace ClientWeaponModels
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

struct Models;
struct Methods
{
    void* reserved[2];
    int (*Index)(Models*, const char*);
};
struct Models { Methods* methods; };
extern "C" Models* g_Models_14D413E20;
extern "C" byte g_Active_1423312E8;
extern "C" int Find_140A58480(byte*, const char*);
extern "C" void Update_140A394C0(Weapon*);
extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" void SetModel_1407DBFA0(Weapon*, const char*);
extern "C" bool ClientStart_140A43B60(Weapon*, bool);

static DECOMP_NOINLINE const char* ViewName_140A50E50(Weapon* self)
{
    int index = self->Field<int>(0x1434);
    const char* info = self->Field<const char*>(0x16b8);
    if (index >= 0)
    {
        const char* name = info + ((s64)index << 8) + 0x579d8;
        if (*name)
            return name;
    }
    return info + self->Field<u16>(0x2804) + 0x6e4;
}

static FORCEINLINE bool HasPlayer(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Check = bool (*)(byte*);
    return owner && (*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner);
}

// @decomp va=0x140a584f0 symbol=ClientModels_140A584F0 status=cleaned name=ClientModels subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientModels_140A584F0(Weapon* self)
{
    const char* key = self->Field<const char*>(0x2820);
    self->Field<int>(0x38c8) = key && *key ? Find_140A58480(&self->Field<byte>(0x16c0), key) : -1;

    const char* model = reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))->Field<const char*>(0x2870);
    self->Field<int>(0x169c) = model && *model ? g_Models_14D413E20->methods->Index(g_Models_14D413E20, model) : 0;
    if (!self->Field<byte>(0x7fc) || !g_Active_1423312E8)
        return;
    if ((unsigned(self->Field<int>(0x1344)) - 5 <= 1 || GraceWindow_140A25F50(self) || self->Field<byte>(0x1661)) &&
        self->Field<float>(0x1d34) == 0.f)
    {
        self->Field<float>(0x1340) = 0.f;
        Update_140A394C0(self);
        ClientIdle_140A439B0(self);
    }
    float value = self->Field<float>(0x24a0);
    if (self->Field<float>(0x141c) != value)
        value = self->Field<float>(0x249c);
    self->Field<int>(0x1690) = self->Field<int>(0x1bd8);
    self->Field<float>(0x141c) = value;
    int maxAmmo = self->Field<int>(0x1b58);
    if (self->Field<int>(0x1334) > maxAmmo)
        self->Field<int>(0x1334) = maxAmmo > 0 ? maxAmmo : 0;

    const char* info = self->Field<const char*>(0x16b8);
    if (self->Field<u16>(0x2a10) && self->Field<u16>(0x2a10) != self->Field<u16>(0x2804))
    {
        self->Field<u16>(0x2a10) = self->Field<u16>(0x2804);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        if (owner)
        {
            using Check = bool (*)(byte*);
            if ((*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner))
            {
                Update_140A394C0(self);
                SetModel_1407DBFA0(self, ViewName_140A50E50(self));
            }
            if (unsigned(self->Field<int>(0x27e0)) - 1 > 4 && self->Field<int>(0x1330) == 2)
                ClientStart_140A43B60(self, false);
        }
    }
    u16 world = self->Field<u16>(0x2806);
    if (self->Field<u16>(0x2a12) != world)
    {
        self->Field<u16>(0x2a12) = world;
        self->Field<int>(0x1318) = g_Models_14D413E20->methods->Index(g_Models_14D413E20, info + 0x6e4 + world);
        if (!HasPlayer(self))
            SetModel_1407DBFA0(self, info + 0x6e4 + world);
    }
    u16 other = self->Field<u16>(0x2808);
    if (self->Field<u16>(0x2a14) != other)
    {
        self->Field<u16>(0x2a14) = other;
        const char* path = info + 0x6e4 + self->Field<u16>(0x2806);
        self->Field<int>(0x131c) = g_Models_14D413E20->methods->Index(g_Models_14D413E20, path);
    }
}
}
} // namespace src_m2

// --- Merged from zqwc_client_notify.cpp ---
namespace src_m3 {
namespace ClientWeaponNotify
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141723ED4;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE bool Valid(const unsigned& handle)
{
    if (handle == ~0u)
        return false;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) && entry.entity;
}

static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" void Update_140A4D770(Weapon*);
extern "C" void Attach_140A4D8F0(Weapon*, byte*);
extern "C" void Stop_140A4DE10(Weapon*, const char*);
extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" void* g_Notify_1417234D8;

// @decomp va=0x140a3cc30 symbol=ClientNotify_140A3CC30 status=cleaned name=ClientNotify subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientNotify_140A3CC30(Weapon* self)
{
    self->Field<byte>(0x1695) = 0;
    Update_140A4D770(self);
    Attach_140A4D8F0(self, Resolve(self->Field<unsigned>(0x1300)));
    if (self->Field<byte>(0x29f5))
    {
        const char* sound = self->Field<const char*>(0x2718);
        if (*sound)
            Stop_140A4DE10(self, sound);
        self->Field<byte>(0x29f5) = 0;
    }
    if (g_Active_1423312E8 && !g_Enabled_1423312F8)
        return;
    if (!self->Field<byte>(0x2a6d))
        return;
    self->Field<byte>(0x2a6d) = self->Field<byte>(0x1695);
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    self->Field<float>(0x2a74) = time;
    ScriptArg arg;
    _ReadWriteBarrier();
    void* notify = g_Notify_1417234D8;
    if (notify)
    {
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, notify, &arg, 1, nullptr, nullptr);
    }
    if (self->callbacks[2] && Valid(self->Field<unsigned>(0x2a70)))
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723ED4, 0);
            table[0](random, seed);
        }
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[2], &arg, 1, nullptr, nullptr);
    }
}
}
} // namespace src_m3

// --- Merged from zqwc_client_owner_event.cpp ---
namespace src_m4 {
namespace ClientWeaponOwnerEvent
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x78];
    unsigned top;
    byte space[12];
    ScriptArg* stack;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_141723EA4[];

static DECOMP_NOINLINE bool ClientIndexed_140A3B9C0(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723EA4[index].id, 0);
        table[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4D9700->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? ScriptHandle_1407D9330(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, args, 2, result, nullptr);
        return true;
    }
    else
    {
        union
        {
            ScriptArg arg;
            __declspec(align(16)) ScriptArg value;
        };
        if (extra)
        {
            value = *extra;

            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            args[0].type = 0x230000;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, arguments, count, result, nullptr);
        return true;
    }
}
extern "C" __declspec(dllexport) bool Dispatch_WeaponOwnerEvent(Weapon* self, int index, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    return ClientIndexed_140A3B9C0(self,index,nullptr,result,extra,stacked);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" void Reset_140A4D770(Weapon*);
extern "C" void Assign_140A4D8F0(Weapon*,Weapon*);
extern "C" void Start_141063280(VM*,int);
extern "C" void Push_1405A8EB0(VM*,Weapon*);
extern "C" void Bind_1410633B0(VM*,int);
extern "C" volatile int g_Event_1427D4F28;
extern "C" int g_Old_1427D4EF8;
extern "C" int g_New_1427D4ED8;
extern "C" void Refresh_14062E610(Weapon*);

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

// @decomp va=0x140a3bcd0 symbol=OwnerEvent_140A3BCD0 status=cleaned name=OwnerEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OwnerEvent_140A3BCD0(Weapon* self,Weapon* oldOwner,Weapon* owner)
{
    Reset_140A4D770(self);
    Assign_140A4D8F0(self,oldOwner);
    byte* previous = Resolve(self->Field<unsigned>(0x2a68));
    self->Field<unsigned>(0x2a68) = owner ? owner->Field<unsigned>(8) : ~0u;
    if (self->callbacks[3])
    {
        self->Field<byte* volatile>(0x2a90) = previous;
        self->Field<volatile bool>(0x2a88) = true;
        VM* vm = g_ScriptVM_14D4D9700->vm;
        Start_141063280(vm,g_Event_1427D4F28);
        Push_1405A8EB0(vm,oldOwner);
        Bind_1410633B0(vm,g_Old_1427D4EF8);
        Push_1405A8EB0(vm,owner);
        Bind_1410633B0(vm,g_New_1427D4ED8);
        if (oldOwner && oldOwner->Field<bool(**)(Weapon*)>(0)[0x4b8/8](oldOwner) && oldOwner->Field<bool>(0x3a92))
            ClientIndexed_140A3B9C0(self,3,nullptr,nullptr,nullptr,true);
        ClientIndexed_140A3B9C0(self,3,nullptr,nullptr,nullptr,true);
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
        self->Field<bool>(0x2a88)=false;
        self->Field<byte*>(0x2a90)=nullptr;
    }
    self->Field<bool>(0x98e)=true;
    Weapon* linked = self->Field<Weapon*>(0x2a80);
    if (linked)
    {
        linked->Field<bool>(0x98e)=true;
        linked->Field<bool>(0x1300)=true;
        Refresh_14062E610(linked);
    }
}
}
} // namespace src_m4

// --- Merged from zqwc_client_pattern.cpp ---
namespace src_m5 {
// Shared weapons: looks up a weapon recoil/spread pattern entry.

extern "C" byte* g_WeaponGlobals_14171F448;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[20]; };
}
extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

namespace
{
struct Pattern
{
    byte header[32];
    float values[12];
};
struct Owner
{
    void* reserved[0x550/8];
    byte* (*GetPlayer)(byte*);
};
}
extern "C" int g_PatternCount_14D4E6FBC;
extern "C" Pattern g_Patterns_14D4E7390[];
extern "C" float Zoom_140865D90(byte*);

static FORCEINLINE Pattern* Lookup(int index)
{
    return index > 0 && index < g_PatternCount_14D4E6FBC ? g_Patterns_14D4E7390 + index : nullptr;
}

static DECOMP_NOINLINE float Blend_140A57850(byte* self)
{
    float duration = Field<float>(self, 0x1e78);
    float current = Field<float>(self, 0x139c);
    if (duration == 0.f)
        return current;
    float time = Field<float>(g_WeaponGlobals_14171F448, 0x28);
    if ((Field<int>(self, 0x18a4) > 0 || (!Field<int>(self, 0x27e0) && !self[0x19f1])) && Field<int>(self, 0x2a4c) > 0)
        time = Field<float>(self, 0x1310);
    float start = Field<float>(self, 0x1398);
    if (start > time)
        return current;
    float value = current + (time - start) * float(1.0 / duration);
    return value < 0.f ? 0.f : value > 1.f ? 1.f : value;
}

// @decomp va=0x140a57130 symbol=GetWeaponPattern_140A57130 status=cleaned name=GetWeaponPattern subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool GetWeaponPattern_140A57130(byte* self, float* out)
{
    byte* owner = Resolve(Field<u32>(self, 0x1300));
    byte* player = owner ? Field<Owner*>(owner, 0)->GetPlayer(owner) : nullptr;
    Pattern* source = Lookup(Field<int>(self, 0x1e68));
    if (!source)
        return false;
    Pattern* target = Lookup(Field<int>(self, 0x1e6c));
    Pattern blended;
    if (target && source != target)
    {
        float t = Blend_140A57850(self);
        blended.values[0] = (target->values[0] - source->values[0]) * t + source->values[0];
        blended.values[1] = (target->values[1] - source->values[1]) * t + source->values[1];
        blended.values[2] = (target->values[2] - source->values[2]) * t + source->values[2];
        blended.values[3] = (target->values[3] - source->values[3]) * t + source->values[3];
        blended.values[4] = (target->values[4] - source->values[4]) * t + source->values[4];
        blended.values[5] = (target->values[5] - source->values[5]) * t + source->values[5];
        blended.values[7] = (target->values[7] - source->values[7]) * t + source->values[7];
        blended.values[6] = (target->values[6] - source->values[6]) * t + source->values[6];
        blended.values[8] = (target->values[8] - source->values[8]) * t + source->values[8];
        blended.values[10] = (target->values[10] - source->values[10]) * t + source->values[10];
        blended.values[9] = (target->values[9] - source->values[9]) * t + source->values[9];
        blended.values[11] = (target->values[11] - source->values[11]) * t + source->values[11];
        source = &blended;
    }
    float zoom = Zoom_140865D90(player);
    out[0] = (source->values[6] - source->values[0]) * zoom + source->values[0];
    out[1] = (source->values[7] - source->values[1]) * zoom + source->values[1];
    out[2] = (source->values[8] - source->values[2]) * zoom + source->values[2];
    out[3] = (source->values[9] - source->values[3]) * zoom + source->values[3];
    out[4] = (source->values[10] - source->values[4]) * zoom + source->values[4];
    out[5] = (source->values[11] - source->values[5]) * zoom + source->values[5];
    return true;
}
} // namespace src_m5

// --- Merged from zqwc_client_placement.cpp ---
namespace src_m6 {
namespace ClientPlacement
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};


struct Mat { float m[3][4]; };
extern "C" void* Owner_1407DBCC0(Weapon*);
extern "C" void Matrix_140A4FEA0(Weapon*, void*, Mat*);
extern "C" byte Test_140A16FA0(void*, void*, Mat*, byte*, void*, byte*, Mat*, void*, void*, void*, void*, void*, void*, void*, void*, void*);

// @decomp va=0x140a4f6d0 symbol=ClientPlacement_140A4F6D0 status=cleaned name=ClientPlacement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientPlacement_140A4F6D0(Weapon** context, byte* trace, byte* out)
{
    Weapon* self = *context;
    if (!trace[0x45])
        return false;
    if ((*reinterpret_cast<unsigned*>(trace + 0x40) & 0x2000800))
        return false;
    if (*reinterpret_cast<float*>(trace + 0x28) < 0.f)
        return false;
    byte* entity = *reinterpret_cast<byte**>(trace + 0x38);
    using Check = bool (*)(byte*);
    if (!entity)
        return false;
    if ((*reinterpret_cast<Check**>(entity))[0x5c0 / 8](entity))
        return false;
    void* player = Owner_1407DBCC0(self);
    __declspec(align(16)) Mat first, second;
    Matrix_140A4FEA0(self, player, &first);
    first.m[0][3] = *reinterpret_cast<float*>(trace + 0x10);
    first.m[1][3] = *reinterpret_cast<float*>(trace + 0x14);
    first.m[2][3] = *reinterpret_cast<float*>(trace + 0x18);
    Matrix_140A4FEA0(self, player, &second);
    byte result = Test_140A16FA0(player, &self->Field<byte>(0x1870), &first, entity, trace + 0x2c, out, &second,
        out + 0x40, out + 0x48, out + 0x50, out + 0x60, out + 0x70, out + 0xa0, out + 0xa8, out + 0xb0, out + 0xbc);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x10), _mm_load_ps(second.m[0]));
    memcpy(out + 0x20, second.m[1], 16);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x30), _mm_load_ps(second.m[2]));
    return result != 0;
}
}
} // namespace src_m6

// --- Merged from zqwc_client_prepare.cpp ---
namespace src_m7 {
// Prepares a client weapon for its next activity state, handling grace windows and callbacks.

namespace ClientWeaponPrepare
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141724084;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry* slot = &g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    const Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(slot))));
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" void Notify_140A59870(Weapon*);

// @decomp va=0x140a44340 symbol=ClientPrepare_140A44340 status=cleaned name=ClientPrepare subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientPrepare_140A44340(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner || self->Field<int>(0x1344) == 11)
        return false;
    if (self->Field<int>(0x1344) == 4)
        return true;
    self->Field<byte>(0x1350) = 0;
    if (!GraceWindow_140A25F50(self))
        Reset_140A4C3A0(self);
    Finish_140A46AE0(self);
    SetState_140A43910(self, 4);
    if (self->callbacks[20])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141724084, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[20], &arg, 1, nullptr, nullptr);
    }

    float duration = 0.f;
    bool played = false;
    int activity = Activity_140A57DC0(self, 458);
    if ((activity != 458 && Play_140A35C70(self, activity)) || Play_140A35C70(self, 458))
    {
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        played = true;
    }
    else
        TryPlay_140A58440(self, 468);
    if (owner[0x452] == 12)
        duration *= 0.5f;
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    if (self->Field<int>(0x1354) != -1)
        Notify_140A59870(self);
    self->Field<byte>(0x13a8) = 0;
    return played;
}
}
} // namespace src_m7
