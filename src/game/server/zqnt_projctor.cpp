// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RandomStream
{
    struct Methods { void (*SetSeed)(RandomStream*, int); int (*GetSeed)(RandomStream*); }* methods;
};
}

extern "C" byte g_ProjectileMethods_1415A2BA0[];
extern "C" byte* g_Globals_14D4EC368;
extern "C" RandomStream g_Random_14241D000[];
extern "C" byte g_Projectiles_1427D1440[];
extern "C" void BaseCtor_140CC4A10(byte*);
extern "C" void SetSolidFlags_140B72A90(byte*, int);
extern "C" void Append_1401E97E0(byte*, byte* const*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Changed(byte* self, short mask)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_Globals_14D4EC368, 0x78) + 0x20 + index, mask);
}

// @decomp va=0x140fa9f40 symbol=ProjectileCtor_140FA9F40 status=cleaned name=ProjectileCtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* ProjectileCtor_140FA9F40(byte* self)
{
    BaseCtor_140CC4A10(self);
    const short mask = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0x200));
    Field<byte*>(self, 0) = g_ProjectileMethods_1415A2BA0;
    Field<int volatile>(self, 0x1204) = 0;
    Field<float volatile>(self, 0x1220) = 0.f;
    Field<int volatile>(self, 0x1224) = -1;
    Field<u16 volatile>(self, 0x1420) = 65535;
    Field<byte* volatile>(self, 0x2408) = self + 0x2428;
    Field<u64 volatile>(self, 0x2410) = 16;
    Field<s64 volatile>(self, 0x2418) = -1;
    Field<u64 volatile>(self, 0x2420) = 0;
    Field<u64 volatile>(self, 0x2468) = 0;
    Field<int volatile>(self, 0x2478) = 0;
    Field<int volatile>(self, 0x247c) = -1;
    _ReadWriteBarrier();
    if (Field<int>(self, 0x544) != 11)
    {
        Changed(self, mask);
        Field<int>(self, 0x544) = 11;
    }
    byte* globals = g_Globals_14D4EC368;
    Field<int>(self, 0x540) = 0x800;
    float time = Field<float>(globals, 0x10);
    Field<float>(self, 0x23c8) = time;
    _WriteBarrier();
    if (Field<float>(self, 0x1220) != time)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, mask);
            time = Field<float>(self, 0x23c8);
            globals = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Globals_14D4EC368))));
        }
        Field<float>(self, 0x1220) = time;
    }
    if (Field<int>(self, 0x1210))
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, mask);
        }
        Field<int>(self, 0x1210) = 0;
    }
    byte* collision = self + 0x328;
    SetSolidFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x1000);
    byte* member = self;
    Append_1401E97E0(g_Projectiles_1427D1440, &member);
    Field<int>(self, 0x23e0) = g_Random_14241D000->methods->GetSeed(g_Random_14241D000);
    self[0x2400] = 1;
    Field<float>(self, 0x5bc) = 1000000.f;
    _ReadWriteBarrier();
    if (Field<float>(self, 0x5c4) != 1000000.f)
    {
        Changed(self, mask);
        Field<float>(self, 0x5c4) = 1000000.f;
    }
    Field<u32>(self, 0x230) &= ~0x200000u;
    return self;
}
