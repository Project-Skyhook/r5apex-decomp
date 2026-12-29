// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace PhysicsPiece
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

extern EntityList* globals_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(globals_14D4EC368->flags + (short)index + 32, 0x200);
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

struct Vector { float x,y,z; };
extern byte* disableFlag_1427B2838;
extern byte* Create_140CF9780(const char*, const Vector&, const Vector&, byte*);
extern byte base_142895798;
extern byte breakable_142896340;
extern byte* DynamicCast_14119FA5C(byte*, int, void*, void*, int);
extern byte pool_1657893A8;
extern const char* Intern_14047BDA0(byte*, const char*);
extern void SetModel_140B61AB0(byte*, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace PhysicsPiece;

// @decomp va=0x140e006c0 symbol=SpawnPhysicsPiece_140E006C0 status=cleaned name=sub_140e006c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* SpawnPhysicsPiece_140E006C0(byte* owner, byte* model, const Vector& origin, const Vector& angles, byte* context)
{
    byte* entity = Create_140CF9780("prop_physics", origin, angles, owner);
    if (entity)
    {
        if (owner)
        {
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) | Field<int>(owner, 0x5b4));
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) & ~8);
        }
        Field<int>(entity, 0x1270) = Field<int>(context, 0x20);
        if (byte* prop = DynamicCast_14119FA5C(owner, 0, &base_142895798, &breakable_142896340, 0))
        {
            Field<int>(entity, 0x128c) = Field<int>(prop, 0x128c);
            Field<int>(entity, 0x1290) = Field<int>(prop, 0x1290);
            Field<int>(entity, 0x1294) = Field<int>(prop, 0x1294);
            Field<int>(entity, 0x1298) = Field<int>(prop, 0x1298);
        }

        const char* name = reinterpret_cast<const char*>(model + 12);
        name = name && *name ? Intern_14047BDA0(&pool_1657893A8, name) : nullptr;
        if (!name || !*name)
            name = nullptr;
        Field<const char*>(entity, 0x68) = name;
        SetModel_140B61AB0(entity, name ? name : "");
        Set(entity, 0x3a4, Field<int>(model, 0x41c));
        float scale = Field<float>(model, 0x410);
        if (scale > 0)
        {
            Field<float>(entity, 0x5bc) = scale;
            Set(entity, 0x5c4, scale);
        }
        if (Field<float>(model, 0x40c) != 0)
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) | 0x400000);

        using Spawn = void (*)(byte*);
        (*reinterpret_cast<Spawn**>(entity))[23](entity);
        if (Field<int>(disableFlag_1427B2838, 0x6c))
        {
            if (byte* physics = Field<byte*>(entity, 0x3b8))
            {
                using GetFlags = u16 (*)(byte*);
                using SetFlags = void (*)(byte*, u16);
                u16 flags = (*reinterpret_cast<GetFlags**>(physics))[22](physics);
                flags &= ~0x1000;
                (*reinterpret_cast<SetFlags**>(physics))[21](physics, flags);
            }
        }
    }
    return entity;
}

