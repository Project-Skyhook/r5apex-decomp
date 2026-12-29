// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <intrin.h>

namespace PhysicsCreation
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
extern byte* limit_1427ACA98;
extern byte* fadeLimit_14279F7D8;
extern int count_14D4ECEE4;
extern byte* Create_140E006C0(byte*, byte*, const Vector&, const Vector&, void*);
extern void Fade_140D03EE0(byte*, float, bool);
extern byte animating_142895F40;
extern byte breakable_142896340;
extern byte* DynamicCast_14119FA5C(byte*, int, void*, void*, int);
extern void Remove_140E37010(byte*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

template<int Slot>
static FORCEINLINE void SetInt(byte* entity, int& field, int value)
{
    if (field != value)
    {
        using Changed = void (*)(byte*, int*);
        (*reinterpret_cast<Changed**>(entity))[Slot](entity, &field);
        field = value;
    }
}
}
using namespace PhysicsCreation;

// @decomp va=0x140e00950 symbol=CreatePhysicsPiece_140E00950 status=cleaned name=CreatePhysicsPiece subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* CreatePhysicsPiece_140E00950(byte* owner, byte* model, const Vector& origin, const Vector& angles, const Vector& velocity, const Vector& angular, int flags, void* context)
{
    if (count_14D4ECEE4 >= Field<int>(limit_1427ACA98, 0x6c))
        return nullptr;
    byte* entity = Create_140E006C0(owner, model, origin, angles, context);
    if (entity)
    {
        Set(entity, 0xb2c, flags);
        SetInt<247>(entity, Field<int>(entity, 0x48c), int(Field<float>(model, 0x414)));
        float& fade = Field<float>(model, 0x40c);
        if (count_14D4ECEE4 >= Field<int>(fadeLimit_14279F7D8, 0x6c))
            fade = 3.f < fade ? 3.f : fade;
        if (fade != 0.f)
        {
            Fade_140D03EE0(entity, fade, false);
            byte* prop = DynamicCast_14119FA5C(entity, 0, &animating_142895F40, &breakable_142896340, 0);
            if (prop && !Field<int>(prop, 0x12dc) && Field<u32>(prop, 0x4a8) <= 0 &&
                byte(_mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<byte>(prop, 0x4a4)))) == 2)
            {
                Set(prop, 0x4a4, byte(1));
                _ReadWriteBarrier();
                int& bits = Field<int>(prop, 0x234);
                int next = bits | 0x800;
                if (bits != next)
                {
                    using Changed = void (*)(byte*, int*);
                    byte* object = reinterpret_cast<byte*>(&bits) - 0x234;
                    (*reinterpret_cast<Changed**>(object))[223](object, &bits);
                    bits = next;
                }
            }
        }
        byte* objects[1024];
        using Objects = int (*)(byte*, byte**, int);
        int count = (*reinterpret_cast<Objects**>(entity))[183](entity, objects, 1024);
        if (count)
        {
            using Velocity = void (*)(byte*, const Vector&, const Vector&);
            for (int i = 0; i < count; ++i)
                (*reinterpret_cast<Velocity**>(objects[i]))[40](objects[i], velocity, angular);
        }
        else
        {
            Remove_140E37010(entity + 0x40);
            return nullptr;
        }
    }
    return entity;
}
