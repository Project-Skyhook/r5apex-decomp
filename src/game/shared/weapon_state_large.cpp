// @decomp-flags /std:c++17
// Scalar field copy helpers for WeaponState and WeaponRecord structs.
#include "tier0/platform.h"
#include <utility>

struct WeaponSource
{
    u8 unknown[0xb8];
    u64 values[45];
};

struct WeaponState
{
    u8 unknown[0x16b8];
    const WeaponSource* source;
    u8 gap[0x48];
    u64 values[45];
};

// Preserve scalar access order instead of letting MSVC form a vectorized copy.
template<size_t... I>
static DECOMP_FORCEINLINE void CopyValues(volatile WeaponState* dst, const volatile WeaponSource* src, std::index_sequence<I...>*)
{
    ((dst->values[I] = src->values[I]), ...);
}

template<class T, size_t... I>
static DECOMP_FORCEINLINE void CopyElements(volatile T* dst, const volatile T* src, std::index_sequence<I...>*)
{
    ((dst[I] = src[I]), ...);
}

// @decomp va=0x140a3b740 symbol=WeaponState_CopyValues status=cleaned name=WeaponState_CopyValues subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponState_CopyValues(WeaponState* dst)
{
    CopyValues(dst, dst->source, static_cast<std::make_index_sequence<45>*>(nullptr));
}

struct WeaponRecord
{
    u32 first;
    u8 flag;
    u32 pair[2];
    u8 secondFlag;
    u32 value;
    u8 bytes[129];
    u32 tail[4];
    u8 flagAC;
    u32 valueB0;
    u8 flagB4;
    u32 valueB8;
};

// @decomp va=0x140aac9c0 symbol=WeaponRecord_Assign status=cleaned name=WeaponRecord_Assign subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE WeaponRecord* WeaponRecord_Assign(WeaponRecord* dst, const WeaponRecord* src)
{
    dst->first = src->first;
    dst->flag = src->flag;
    dst->pair[0] = src->pair[0];
    dst->pair[1] = src->pair[1];
    dst->secondFlag = src->secondFlag;
    dst->value = src->value;
    CopyElements(dst->bytes, src->bytes, static_cast<std::make_index_sequence<129>*>(nullptr));
    CopyElements(dst->tail, src->tail, static_cast<std::make_index_sequence<4>*>(nullptr));
    dst->flagAC = src->flagAC;
    dst->valueB0 = src->valueB0;
    dst->flagB4 = src->flagB4;
    dst->valueB8 = src->valueB8;
    return dst;
}
