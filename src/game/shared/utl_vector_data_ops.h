#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace VectorDataOps
{
struct Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    __m128i external; // external name and custom operations
    void* inputFn;
    void* map;
    int bytes;
    bool inSendTable;
    int alignment;
    void* overrides;
    int overrideCount;
    float tolerance;
    void* data;
    short extra;
};

struct Map
{
    Field* fields;
    int numFields;
    const char* name;
    int size;
    int alignment;
    bool initialized;
    void* base;
    int packedSize;
    void* optimized;
};

template<int CountOffset, bool Inline>
struct Vector
{
    u8 storage[CountOffset];
    int size;

    DECOMP_FORCEINLINE u8* Base()
    {
        if (Inline)
            return storage;
        return *reinterpret_cast<u8**>(storage);
    }
};

struct Save
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void WriteAll(void*, Map*) = 0;
    virtual void WriteFields(const char*, void*, Map*, Field*, int) = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void WriteInt(int*, int) = 0;
};

// Build a one-field save table for the vector elements.
template<int FieldType, Map* EmbeddedMap>
static DECOMP_FORCEINLINE void InitField(Field& field)
{
    field.type = FieldType;
    field.name = "elems";
    field.offset = 0;
    field.count = 1;
    field.flags = 2;
    field.external = _mm_setzero_si128();
    field.inputFn = nullptr;
    field.bytes = -1;
    field.map = EmbeddedMap;
    field.inSendTable = false;
    field.alignment = 8;
    field.overrides = nullptr;
    field.overrideCount = 0;
    field.data = nullptr;
    field.extra = 0;
    field.tolerance = _mm_cvtss_f32(_mm_setzero_ps());
}

template<int FieldType, int ElementSize, class Vec>
static DECOMP_FORCEINLINE void SaveValues(Vec** info, Save* save)
{
    Vec* v = *info;
    Field field;
    InitField<FieldType, nullptr>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = v->size;
    save->WriteInt(&count, 1);
    if (count)
    {
        field.count = static_cast<u16>(count);
        field.bytes = count * ElementSize;
        save->WriteFields("elems", v->Base(), &map, &field, 1);
    }
}

template<Map* EmbeddedMap, int ElementSize, class Vec>
static DECOMP_FORCEINLINE void SaveEmbedded(Vec** info, Save* save)
{
    Vec* v = *info;
    Field field;
    InitField<10, EmbeddedMap>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = v->size;
    save->WriteInt(&count, 1);
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        save->WriteAll(v->Base() + static_cast<intptr_t>(i) * ElementSize, &map);
}
} // namespace VectorDataOps
