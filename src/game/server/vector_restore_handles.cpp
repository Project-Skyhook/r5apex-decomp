#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" void GrowVector_1401EE690(DynamicVector*, int);
extern "C" Map DataMap_141728B90;

// @decomp va=0x140d86310 size=363 symbol=RestoreVector_140D86310 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D86310(void*, DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    InitField<10, &DataMap_141728B90>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    v->size = 0;
    if (count)
    {
        GrowAtHead<8, GrowVector_1401EE690>(v, count);
        if (count > 0)
        {
            for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
            {
                u64 base;
                _addcarry_u64(0, 0, reinterpret_cast<u64>(v->Base()), &base);
                u64 offset = static_cast<intptr_t>(i) * 8;
                u8* elem = reinterpret_cast<u8*>(base + offset);
                *reinterpret_cast<int*>(elem + 4) = -1;
            }
        }
    }
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->Base() + static_cast<intptr_t>(i) * 8, &map);
}
