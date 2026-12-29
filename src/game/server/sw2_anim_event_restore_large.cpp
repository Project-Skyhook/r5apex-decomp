// Server CUtlVectorDataOps helper: restore weapon anim events.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

struct FixedVector { u8 data[0x4100]; s64 size; };
extern "C" Map DataMap_141727130;

// @decomp va=0x140d21280 symbol=RestoreWeaponAnimEvents_140D21280 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void RestoreWeaponAnimEvents_140D21280(void*, FixedVector** info, Restore* restore)
{
    FixedVector* v = *info;
    Field field;
    InitField<10, &DataMap_141727130>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    s64& size = v->size;
    s64 n = count;
    size = 0;
    if (n)
        size = n;
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->data + static_cast<intptr_t>(i) * 0x104, &map);
}
