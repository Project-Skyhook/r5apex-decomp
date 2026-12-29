// Server AI CUtlVectorDataOps restore deserialization handler for AISquadEnemyInfo_t.
#include "game/shared/utl_vector_restore.h"

namespace AISquadEnemyRestore
{
using namespace VectorDataOps;

extern "C" void GrowVector_1401EE690(DynamicVector*, int);
extern "C" Map DataMap_141727C20;

static FORCEINLINE void RestoreWithSubZero(DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    InitField<10, &DataMap_141727C20>(field);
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
                u8* elem = v->Base() + static_cast<intptr_t>(i) * 8;
                *reinterpret_cast<int*>(elem) = -1;
                struct Sub { int a; };
                Sub* sub = reinterpret_cast<Sub*>(elem + 4);
                if (sub)
                    *sub = Sub{};
            }
        }
    }

    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->Base() + static_cast<intptr_t>(i) * 8, &map);
}
}

// @decomp va=0x140d26490 symbol=RestoreVector_140D26490 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D26490(void*, VectorDataOps::DynamicVector** info, VectorDataOps::Restore* restore)
{
    AISquadEnemyRestore::RestoreWithSubZero(info, restore);
}
