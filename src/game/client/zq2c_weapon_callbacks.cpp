#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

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
