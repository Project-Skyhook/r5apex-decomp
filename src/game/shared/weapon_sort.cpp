// Source Engine: Median-of-three comparator helpers for sorting weapon entity pointers.
#include "tier0/platform.h"
#include <utility>

namespace
{
struct Entity;
struct Comparator { const void* data; };
using Compare = bool (*)(Comparator*, Entity* const*, Entity* const*);

template<Compare Less>
static FORCEINLINE void OrderThree(Entity** first, Entity** middle, Entity** last, Comparator& compare)
{
    if (Less(&compare, middle, first))
        std::swap(*middle, *first);
    if (Less(&compare, last, middle))
    {
        std::swap(*last, *middle);
        if (Less(&compare, middle, first))
            std::swap(*middle, *first);
    }
}
}
extern "C" bool Compare_140A1F370(Comparator*, Entity* const*, Entity* const*);
extern "C" bool Compare_140A20B50(Comparator*, Entity* const*, Entity* const*);
extern "C" bool Compare_140FE5920(Comparator*, Entity* const*, Entity* const*);
extern "C" bool Compare_140FE7180(Comparator*, Entity* const*, Entity* const*);

// @decomp va=0x140a22c60 symbol=WeaponField_OrderThree_140a22c60 status=cleaned name=WeaponSort_OrderThree_ClientA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponField_OrderThree_140a22c60(Entity** first, Entity** middle, Entity** last, Comparator compare)
{
    OrderThree<Compare_140A1F370>(first, middle, last, compare);
}

// @decomp va=0x140a22f50 symbol=WeaponField_OrderThree_140a22f50 status=cleaned name=WeaponSort_OrderThree_ClientB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponField_OrderThree_140a22f50(Entity** first, Entity** middle, Entity** last, Comparator compare)
{
    OrderThree<Compare_140A20B50>(first, middle, last, compare);
}

// @decomp va=0x140fe9130 symbol=WeaponField_OrderThree_140fe9130 status=cleaned name=WeaponSort_OrderThree_ServerA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponField_OrderThree_140fe9130(Entity** first, Entity** middle, Entity** last, Comparator compare)
{
    OrderThree<Compare_140FE5920>(first, middle, last, compare);
}

// @decomp va=0x140fe9420 symbol=WeaponField_OrderThree_140fe9420 status=cleaned name=WeaponSort_OrderThree_ServerB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponField_OrderThree_140fe9420(Entity** first, Entity** middle, Entity** last, Comparator compare)
{
    OrderThree<Compare_140FE7180>(first, middle, last, compare);
}
