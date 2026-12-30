#include "tier0/platform.h"
#include "game/shared/utl_vector_restore.h"
#include <intrin.h>

namespace FixedHandleRestore
{
template<int Capacity>
struct FixedHandleList
{
    u32 data[Capacity];
    s64 count;
};

template<int FieldType, int Capacity>
static FORCEINLINE void RestoreFixedVector(FixedHandleList<Capacity>** info, VectorDataOps::Restore* restore)
{
    using namespace VectorDataOps;
    FixedHandleList<Capacity>* v = *info;
    Field field;
    field.type = FieldType;
    field.name = "elems";
    field.offset = 0;
    field.count = 1;
    field.flags = 2;
    const __m128 zero = _mm_setzero_ps();
    field.external = _mm_castps_si128(zero);
    field.inputFn = nullptr;
    field.tolerance = _mm_cvtss_f32(zero);
    field.map = nullptr;
    field.bytes = -1;
    field.inSendTable = false;
    field.alignment = 8;
    field.overrides = nullptr;
    field.overrideCount = 0;
    field.data = nullptr;
    field.extra = 0;
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    v->count = 0;
    s64 size = count;
    if (size)
    {
        v->count = size;
        if (size > 0)
        {
            for (s64 i = 0; i < count; ++i)
                v->data[i] = 0xffffffffu;
        }
    }
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<int>(count))))
    {
        field.count = static_cast<u16>(count);
        field.bytes = count * 4;
        restore->ReadFields("elems", v->data, &map, &field, 1);
    }
}

// @decomp va=0x140d86dc0 size=307 status=cleaned symbol=RestoreVector_140D86DC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D86DC0(void*, FixedHandleList<4>** info, VectorDataOps::Restore* restore)
{
    RestoreFixedVector<13>(info, restore);
}

// @decomp va=0x140e7c930 size=307 status=cleaned symbol=RestoreVector_140E7C930 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140E7C930(void*, FixedHandleList<16>** info, VectorDataOps::Restore* restore)
{
    RestoreFixedVector<5>(info, restore);
}

}
