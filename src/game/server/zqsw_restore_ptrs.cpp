// Server save/restore: restores entity pointers inside a CUtlVector.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" void Grow_1406B65D0(DynamicVector*, s64);

// @decomp va=0x140e6a040 symbol=RestoreEntityPointers_140E6A040 status=cleaned name=CUtlVectorDataOps::RestoreEntityPointers subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreEntityPointers_140E6A040(void*, DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    field.type = 12;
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
    v->size = 0;
    if (count)
    {
        s64 extra = count - *reinterpret_cast<s64*>(v->storage + 8);
        if (extra > 0)
            Grow_1406B65D0(v, extra);
        int old = v->size;
        s64 tail = old;
        v->size = static_cast<int>(static_cast<u64>(count) + static_cast<u64>(old));
        if (tail > 0 && count > 0)
            MoveBytes_14119E100(v->Base() + static_cast<s64>(count) * 8, v->Base(), tail * 8);
        field.count = static_cast<u16>(count);
        field.bytes = count * 8;
        restore->ReadFields("elems", v->Base(), &map, &field, 1);
    }
}
