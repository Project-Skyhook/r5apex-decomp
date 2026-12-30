// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct ScriptArg
{
    union { void* object; byte value; };
    int pad;
    u16 flags;
    u16 type;
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(byte*);
extern "C" void ScriptCall_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);
namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

}

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int g_FireSeed_14172CBCC;
extern "C" bool CBaseEntity_CanTakeDamage(Entity*, int);

// @decomp va=0x141007590 size=447 symbol=WeaponCanFire_141007590 status=cleaned name=sub_141007590 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponCanFire_141007590(byte* self)
{
    if (!self[0x1238])
        return false;
    Entity* owner = Resolve(Field<u32>(self, 0x11f0));
    using IsPlayer = bool (*)(Entity*);
    if (reinterpret_cast<byte*>(owner)[0x499] || reinterpret_cast<IsPlayer*>(owner->methods)[0x2f0 / 8](owner))
        return false;
    ScriptArg result;
    result.type = result.flags = 0;
    result.object = nullptr;
    if (Field<void*>(self, 0x1750))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = HashThreeWords_140C40FC0(g_Seed_141725118, g_FireSeed_14172CBCC, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        arg.object = GetScriptInstance_140B5EB70(self);
        arg.flags = 0;
        arg.type = 35;
        ScriptCall_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x1750), &arg, 1, &result, nullptr);
        if (result.type == 6 && !result.value)
        {
            _ReadBarrier();
            return false;
        }
    }
    bool allowed = true;
    if (!(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x11f8)))
        return false;
    if (Field<int>(self, 0x1580) > 0 && Field<float>(self, 0x1ca4) == 0.f && !CBaseEntity_CanTakeDamage(owner, Field<int>(self, 0x1580)))
        allowed = false;
    if (Field<float>(self, 0x1ca4) != 0.f && Field<int>(self, 0x1b4c) > 0 && !CBaseEntity_CanTakeDamage(owner, Field<int>(self, 0x1b4c)))
        allowed = false;
    return allowed;
}
