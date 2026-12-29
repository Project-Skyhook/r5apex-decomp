// Source Engine game/shared: SetWeaponVisible implementation.
#include "tier0/platform.h"
#include <intrin.h>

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

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}


template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}


extern "C" int GetSlot_140B545F0(byte*, Entity*);
extern "C" void RefreshVisibility_140D649B0(Entity*);
extern "C" void AddEffects_140B59DB0(Entity*, int);
extern "C" byte* g_WeaponGlobals_14D4EC368;

static FORCEINLINE short* StateFlags(short index)
{
    return *reinterpret_cast<short**>(g_WeaponGlobals_14D4EC368 + 0x78) + 32 + index;
}

static FORCEINLINE void Show(Entity* entity)
{
    u32& effects = Field<u32>(entity, 0xc8);
    if (effects & 0x20)
    {
        u32 value = effects & ~0x20u;
        if (effects != value)
        {
            short index = Field<short>(entity, 0x58);
            if (index != -1)
                _InterlockedOr16(StateFlags(index), 0x200);
            effects = value;
        }
    }
    _InterlockedAnd16(StateFlags(Field<short>(entity, 0x58)), ~0x40);
    RefreshVisibility_140D649B0(entity);
}

static FORCEINLINE Entity* ViewModel(Entity* weapon)
{
    Entity* owner = Resolve(Field<u32>(weapon, 0x11f0));

    if (owner && Call<bool>(owner, 0x2e8))
    {
        int index = GetSlot_140B545F0(reinterpret_cast<byte*>(owner) + 0x1688, weapon);
        if (unsigned(index) < 3)
            return Resolve(reinterpret_cast<u32*>(reinterpret_cast<byte*>(owner) + 0x6390)[index]);
    }
    return nullptr;
}

// @decomp va=0x141013a90 symbol=SetWeaponVisible_141013A90 status=cleaned name=SetWeaponVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponVisible_141013A90(Entity* weapon, bool visible)
{
    Entity* view = ViewModel(weapon);
    if (visible)
    {
        Show(weapon);
        if (view)
            Show(view);
    }
    else
    {
        AddEffects_140B59DB0(weapon, 0x20);
        if (view)
            AddEffects_140B59DB0(view, 0x20);
    }
}
