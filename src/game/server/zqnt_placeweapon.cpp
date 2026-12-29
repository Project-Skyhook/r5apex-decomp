// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ServerPlacement
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};


struct Mat { float m[3][4]; };
extern "C" void* Owner_140B618B0(Weapon*);
extern "C" void Matrix_141012CF0(Weapon*, void*, Mat*);
extern "C" byte Test_140FDC450(void*, void*, Mat*, byte*, void*, byte*, Mat*, void*, void*, void*, void*, void*, void*, void*, void*, void*);

// @decomp va=0x141012390 symbol=ServerPlacement_141012390 status=cleaned name=ServerPlacement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerPlacement_141012390(Weapon** context, byte* trace, byte* out)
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
    if ((*reinterpret_cast<Check**>(entity))[0x2b8 / 8](entity))
        return false;
    void* player = Owner_140B618B0(self);
    __declspec(align(16)) Mat first, second;
    Matrix_141012CF0(self, player, &first);
    first.m[0][3] = *reinterpret_cast<float*>(trace + 0x10);
    first.m[1][3] = *reinterpret_cast<float*>(trace + 0x14);
    first.m[2][3] = *reinterpret_cast<float*>(trace + 0x18);
    Matrix_141012CF0(self, player, &second);
    byte result = Test_140FDC450(player, &self->Field<byte>(0x17e0), &first, entity, trace + 0x2c, out, &second,
        out + 0x40, out + 0x48, out + 0x50, out + 0x60, out + 0x70, out + 0xa0, out + 0xa8, out + 0xb0, out + 0xbc);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x10), _mm_load_ps(second.m[0]));
    memcpy(out + 0x20, second.m[1], 16);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x30), _mm_load_ps(second.m[2]));
    return result != 0;
}
}
