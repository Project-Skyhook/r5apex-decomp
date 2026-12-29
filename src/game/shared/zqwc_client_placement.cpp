// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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

// @decomp va=0x140a4f6d0 symbol=ClientPlacement_140A4F6D0 status=matched name=ClientPlacement subsys=weapons_and_combat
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


