// Server AI CUtlVectorDataOps restore handlers for integer and fixed vectors.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" void GrowStorage_1401E9C50(DynamicVector*, s64);

static DECOMP_FORCEINLINE void GrowIntegers(DynamicVector* v, int n)
{
    s64 capacity = *reinterpret_cast<s64*>(v->storage + 8);
    s64 need = v->size + n - capacity;
    if (need > 0)
        GrowStorage_1401E9C50(v, need);
    v->size += n;
}

// @decomp va=0x140f37e40 symbol=AI_RestoreIntegers_140F37E40 status=cleaned name=CUtlVectorDataOps::RestoreIntegers subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_RestoreIntegers_140F37E40(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<5, 4, GrowIntegers>(info, restore);
}

struct FixedVector { u8 data[40]; s64 size; };
extern "C" Map DataMap_1417272A0;

// @decomp va=0x140f3df50 symbol=AI_RestoreFixedVector_140F3DF50 status=cleaned name=CUtlVectorDataOps::RestoreFixedVector subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_RestoreFixedVector_140F3DF50(void*, FixedVector** info, Restore* restore)
{
    FixedVector* v = *info;
    Field field;
    InitField<10, &DataMap_1417272A0>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    s64& size = v->size;
    s64 n = count;
    size = 0;
    if (n)
        size = n;
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->data + static_cast<intptr_t>(i) * 8, &map);
}
