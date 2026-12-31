#include "tier0/pointer_bits.h"
// Server AI CUtlVectorDataOps restore deserialization handlers.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" int InsertVector_140F41AD0(DynamicVector*, int, int);
extern "C" Map DataMap_14172B550;

// @decomp va=0x140f38470 symbol=RestoreVector_140F38470 status=cleaned name=CUtlVectorDataOps::Restore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreVector_140F38470(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_14172B550, 56, nullptr, InsertVector_140F41AD0, false>(info, restore);
}

extern "C" void GrowVector_140F3E810(DynamicVector*, int);
extern "C" Map DataMap_14172B350;

// @decomp va=0x140f3dca0 symbol=RestoreVector_140F3DCA0 status=cleaned name=CUtlVectorDataOps::Restore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreVector_140F3DCA0(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_14172B350, 20, GrowVector_140F3E810, nullptr, true>(info, restore);
}

namespace
{
struct NavVecEntry
{
    s32 flags;
    s32 handle;
    byte reserved[28];
};
static_assert(sizeof(NavVecEntry) == 36, "Navigation record stride");
}
extern "C" Map DataMap_14172B820;
extern "C" void AppendVector_140F3E6D0(DynamicVector*, int);

// @decomp va=0x140f3e190 symbol=RestoreVector_140F3E190 status=cleaned name=CUtlvfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreVector_140F3E190(void* /*self*/, DynamicVector** info, Restore* restore)
{
    DynamicVector* vector = *info;
    Field field;
    InitField<10, &DataMap_14172B820>(field);
    Map map = { &field, 1, "uv", 8, 8, false, nullptr, 0, nullptr };
    constexpr s32 elementSize = sizeof(NavVecEntry);

    s32 count = restore->ReadInt();
    vector->size = 0;
    if (count)
    {
        GrowAtHead<elementSize, AppendVector_140F3E6D0>(vector, count);
        if (count > 0)
        {
            for (u32 i = 0; i < static_cast<u32>(count); ++i)
            {
                auto* entries = reinterpret_cast<NavVecEntry*>(PointerOps::ThroughCarry(vector->Base()));
                entries[i].handle = -1;
            }
        }
    }

    field.bytes = 0;
    for (s32 i = 0; i < count; ++i)
        restore->ReadAll(vector->Base() + static_cast<intptr_t>(i) * elementSize, &map);
}
