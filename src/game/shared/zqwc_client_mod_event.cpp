// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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


