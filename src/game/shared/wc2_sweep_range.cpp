// Source Engine game/shared: SweepSpaceBatchAdd implementation.
#include "tier0/platform.h"

namespace
{
constexpr s32 kMaxSweepEntries = 1024;
constexpr u16 kAllocatedSweepEntry = 0xfffe;

struct SweepShapeEntry
{
    u8 pad_00[0x14];
    u32 sweepIndex;
};

struct SweepManager
{
    u8 pad_00[0x3e818];
    s32 count;
    u16 firstFree;
    u16 nextFree[kMaxSweepEntries];
    size_t entries[kMaxSweepEntries];
    u8 sweepSpace[1];
};
}

extern "C" u8* g_pSweepSpaceMgr_P5;
extern "C" void SweepSpace_InsertRange_aa3740_P5(u8* sub, u8** geometries, s32 count);

// @decomp va=0x140aa2fd0 symbol=SweepSpaceBatchAdd_140AA2FD0 status=cleaned name=SweepSpaceBatchAdd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SweepSpaceBatchAdd_140AA2FD0(void*, u8** geometries, s32 count)
{
    auto* manager = reinterpret_cast<SweepManager*>(g_pSweepSpaceMgr_P5);
    const s32 slotsAvailable = kMaxSweepEntries - manager->count;
    if (count > slotsAvailable)
        count = slotsAvailable;

    const s64 insertionCount = count;
    if (count > 0)
    {
        s64 i = 0;
        do
        {
            auto* shape = reinterpret_cast<SweepShapeEntry*>(geometries[i]);
            const u16 index = manager->firstFree;
            const u16 nextFree = manager->nextFree[index];
            ++manager->count;
            manager->firstFree = nextFree;
            manager->nextFree[index] = kAllocatedSweepEntry;
            shape->sweepIndex = index;
            manager->entries[index] = reinterpret_cast<size_t>(shape) | 1;
            ++i;
        }
        while (i < insertionCount);
    }

    SweepSpace_InsertRange_aa3740_P5(manager->sweepSpace, geometries, count);
}
