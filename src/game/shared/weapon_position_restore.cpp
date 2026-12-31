#include "tier0/index_bits.h"
#include "game/shared/utl_vector_restore.h"

template <size_t ElemSize>
struct UtlMemExt_External;
extern "C" void GrowExternalStorage_140FE4660(UtlMemExt_External<12>*, s64);

namespace
{
struct PositionVector
{
    byte* data;
    s64 capacity;
    byte reserved[0xE0 - 16];
    s64 size;
};
}

// @decomp va=0x140fe01f0 size=368 symbol=RestoreWeaponPositions status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RestoreWeaponPositions(void*, PositionVector** info, VectorDataOps::Restore* restore)
{
    using namespace VectorDataOps;
    PositionVector* v = *info;
    Field field;
    field.type = 3;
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
    s64 requested = count;
    _ReadBarrier();
    v->size = 0;
    if (requested != v->size)
    {
        s64 extra = requested - v->capacity;
        if (extra > 0)
            GrowExternalStorage_140FE4660(reinterpret_cast<UtlMemExt_External<12>*>(v), extra);
        v->size = requested + v->size;
        s64 tail = v->size - requested;
        if (tail > 0 && count > 0)
            MoveBytes_14119E100(v->data + static_cast<s64>(count) * 12, v->data, static_cast<size_t>(tail) * 12);
    }
    if (IndexOps::ThroughSimd(count))
    {
        field.count = static_cast<u16>(count);
        field.bytes = static_cast<int>(IndexOps::ThroughSimd(static_cast<u32>(count)) * 12u);
        restore->ReadFields("elems", v->data, &map, &field, 1);
    }
}
