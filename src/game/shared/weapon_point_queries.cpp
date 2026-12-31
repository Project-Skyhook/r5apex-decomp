#include "mathlib/vector.h"
#include <emmintrin.h>

namespace
{
struct LowerResult
{
    void** table;
    bool clear;
    const Vector* point;
};
struct UpperResult
{
    void** table;
    const Vector* point;
    bool clear;
};
extern "C" void* g_EnumLower_1415A5F48[];
extern "C" void* g_EnumUpper_1415A2B88[];
extern "C" void* g_EnumLower_1414AB2C8[];
extern "C" void* g_EnumUpper_1414B1E40[];
extern "C" byte g_Partition_14C01BB10[];
extern "C" byte g_Partition_14C01BAA0[];
extern "C" void EnumerateBounds_1402F0FD0(void*, u16, __m128*, int, void*);

template<class Result>
FORCEINLINE bool EnumeratePoint(const Vector* point, void** table, byte* partition)
{
    Result result;
    result.table = table;
    struct VecPair
    {
        alignas(16) Vector mins, maxs;
    };

    VecPair box = {*point, *point};
    const auto& mins = box.mins;
    const auto& maxs = box.maxs;
    __m128 bounds[6];
    bounds[0] = _mm_set1_ps(mins.x);
    bounds[1] = _mm_set1_ps(mins.y);
    bounds[2] = _mm_set1_ps(mins.z);
    bounds[3] = _mm_set1_ps(maxs.x);
    result.point = point;
    _mm_storeu_ps(reinterpret_cast<float*>(&bounds[4]), _mm_set1_ps(maxs.y));
    _mm_storeu_ps(reinterpret_cast<float*>(&bounds[5]), _mm_set1_ps(maxs.z));
    result.clear = true;
    EnumerateBounds_1402F0FD0(partition, 2, bounds, 1, &result);
    return result.clear;
}
}

// @decomp va=0x140fb0380 size=187 symbol=QueryPointUpper_140FB0380 status=cleaned name=QueryPointUpper subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryPointUpper_140FB0380(const Vector* point)
{
    return EnumeratePoint<UpperResult>(point, g_EnumUpper_1415A2B88, g_Partition_14C01BB10);
}

// @decomp va=0x140f9c710 size=187 symbol=QueryPointLower_140F9C710 status=cleaned name=QueryPointLower subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryPointLower_140F9C710(const Vector* point)
{
    return EnumeratePoint<LowerResult>(point, g_EnumLower_1415A5F48, g_Partition_14C01BB10);
}

// @decomp va=0x1409d5170 size=187 symbol=QueryPointLower_1409D5170 status=cleaned name=QueryPointLower subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryPointLower_1409D5170(const Vector* point)
{
    return EnumeratePoint<LowerResult>(point, g_EnumLower_1414AB2C8, g_Partition_14C01BAA0);
}

// @decomp va=0x1409eaec0 size=187 symbol=QueryPointUpper_1409EAEC0 status=cleaned name=QueryPointUpper subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryPointUpper_1409EAEC0(const Vector* point)
{
    return EnumeratePoint<UpperResult>(point, g_EnumUpper_1414B1E40, g_Partition_14C01BAA0);
}
