// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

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


