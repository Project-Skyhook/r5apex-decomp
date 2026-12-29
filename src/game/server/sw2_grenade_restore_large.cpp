// Server CUtlVectorDataOps helper: restore shared grenade weapons.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

struct FixedVector { u8 data[80]; s64 size; };
extern "C" Map DataMap_14172AFC0;

// @decomp va=0x140d26da0 symbol=RestoreSharedGrenadeWeapons_140D26DA0 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void RestoreSharedGrenadeWeapons_140D26DA0(void*, FixedVector** info, Restore* restore)
{
    FixedVector* v = *info;
    Field field;
    InitField<10, &DataMap_14172AFC0>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    s64& size = v->size;
    s64 n = count;
    size = 0;
    if (n)
    {
        size = n;
        for (s64 i = 0; i < n; ++i)
            *reinterpret_cast<int*>(v->data + i * 16 + 8) = -1;
    }
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->data + static_cast<intptr_t>(i) * 16, &map);
}
