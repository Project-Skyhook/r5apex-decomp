#pragma once
#include "game/shared/utl_vector_data_ops.h"
#include <intrin.h>

namespace VectorDataOps
{
struct Restore
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void ReadAll(void*, Map*) = 0;
    virtual void ReadFields(const char*, void*, Map*, Field*, int) = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual int ReadInt() = 0;
};

using DynamicVector = Vector<24, false>;
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

template<int ElementSize, void (*Grow)(DynamicVector*, int)>
static DECOMP_FORCEINLINE void GrowAtHead(DynamicVector* v, int count)
{
    Grow(v, count);
    s64 tail = v->size - count;
    if (tail > 0 && count > 0)
        MoveBytes_14119E100(v->Base() + static_cast<intptr_t>(count) * ElementSize,
                            v->Base(), static_cast<size_t>(tail) * ElementSize);
}

template<Map* EmbeddedMap, int ElementSize, void (*Grow)(DynamicVector*, int),
         int (*Insert)(DynamicVector*, int, int), bool InitHandle>
static DECOMP_FORCEINLINE void RestoreEmbedded(DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    InitField<10, EmbeddedMap>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    v->size = 0;
    if (Insert)
        Insert(v, 0, count);
    else if (count)
    {
        GrowAtHead<ElementSize, Grow>(v, count);
        if (InitHandle && count > 0)
        {
            for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
                *reinterpret_cast<int*>(v->Base() + static_cast<intptr_t>(i) * ElementSize) = -1;
        }
    }

    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->Base() + static_cast<intptr_t>(i) * ElementSize, &map);
}

template<int FieldType, int ElementSize, void (*Grow)(DynamicVector*, int)>
static DECOMP_FORCEINLINE void RestoreValues(DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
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
    v->size = 0;
    if (count)
    {
        GrowAtHead<ElementSize, Grow>(v, count);
        if (FieldType == 13 && count > 0)
        {
            #pragma loop(no_vector)
            for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
                *reinterpret_cast<int*>(v->Base() + static_cast<intptr_t>(i) * ElementSize) = -1;
        }
    }

    if (count)
    {
        field.count = static_cast<u16>(count);
        field.bytes = count * ElementSize;
        restore->ReadFields("elems", v->Base(), &map, &field, 1);
    }
}
} // namespace VectorDataOps
