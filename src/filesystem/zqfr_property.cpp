// Material system: queries whether a material has a given property flag set.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" void PrepareMaterial_1403AD7E0(u8*, int, int, int);

__forceinline void PrepareIfNeeded(u8* self)
{
    if (!(self[0x26] & 0x18))
        PrepareMaterial_1403AD7E0(self, 0, 0, 0);
}

__forceinline unsigned* CurrentMaterialFlags(u8* self)
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x20));
    u64 table = slots[0];
    int index = *reinterpret_cast<int*>(offset + table);
    return reinterpret_cast<unsigned**>(self + 0x40)[index];
}

__forceinline unsigned SafeMaterialFlags(u8* self)
{
    auto* flags = CurrentMaterialFlags(self);
    return flags ? flags[1] : 0;
}

__forceinline unsigned* PreparedMaterialFlags(u8* self)
{
    PrepareIfNeeded(self);
    return CurrentMaterialFlags(self);
}
}

// @decomp va=0x1403ae240 symbol=CheckMaterialProperty status=cleaned name=CheckMaterialProperty subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CheckMaterialProperty(u8* self, int property)
{
    PrepareIfNeeded(self);
    switch (property)
    {
    case 0:
        return (SafeMaterialFlags(self) & 4) != 0;
    case 1:
        return (SafeMaterialFlags(self) & 8) != 0;
    case 2:
        return (PreparedMaterialFlags(self)[1] & 64) != 0;
    case 3:
        return (PreparedMaterialFlags(self)[1] & 128) != 0;
    case 4:
        return (PreparedMaterialFlags(self)[0] & 0x600) != 0;
    default:
        return false;
    }
}
