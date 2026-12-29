// Server CPropSurvival helper: spawn survival prop.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace SurvivalProp
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

static FORCEINLINE void Change(unsigned* flags, u32 value)
{
    if (*flags != value)
    {
        auto self = reinterpret_cast<byte*>(flags) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(self))[223](self, flags);
        *flags = value;
    }
}

extern void Spawn_140CFA810(u8*);
extern void Precache_140CFDCC0(const char*);
extern void SetModel_140B61AB0(u8*, const char*);
extern void SetFlags_140D07730(u8*, int);
extern __declspec(noalias) int Add_1401E97E0(void*, u8* const*);
extern byte props_14238C830[];
extern bool allowEmpty_14D4EBF4D;
extern byte strings_1657893A8[];
extern const char* Intern_14047BDA0(void*, const char*);
extern void SetNextThink_140B5CEC0(u8*, float, const char*);
extern void SetMoveType_140CFA4A0(u8*, int, int);
extern void Remove_140E37010(u8*);
}
using namespace SurvivalProp;

// @decomp va=0x140e01120 symbol=SpawnSurvivalProp_140E01120 status=cleaned name=CPropSurvival::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnSurvivalProp_140E01120(u8* self)
{
    Spawn_140CFA810(self);
    auto& name = *reinterpret_cast<const char**>(self + 0x68);
    auto model = name ? name : "";
    if (!*model && !allowEmpty_14D4EBF4D)
    {
        Remove_140E37010(self + 0x40);
        return;
    }
    Precache_140CFDCC0(model);
    SetModel_140B61AB0(self, model);
    SetFlags_140D07730(self, 0x2c000);
    auto prop = self;
    Add_1401E97E0(props_14238C830, &prop);
    if (!allowEmpty_14D4EBF4D && !name)
    {
        auto fallback = Intern_14047BDA0(strings_1657893A8, "mdl/error.rmdl");
        name = fallback && *fallback ? fallback : nullptr;
    }
    SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    SetMoveType_140CFA4A0(self, 8, 0);
    Set(self, 0x4a4, u8(0));
    auto flags = reinterpret_cast<unsigned*>(self + 0x234);
    Change(flags, *flags & ~0x800u);
    Set(self, 0x4a8, 0);
    auto index = *reinterpret_cast<short*>(self + 0x58);
    _InterlockedOr16(list_14D4EC368->flags + index + 32, 0x800);
}
