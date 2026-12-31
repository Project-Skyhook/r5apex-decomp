// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

extern "C" void UpdatePlayerList_1409442B0(u8* self);
extern "C" void Sort_1411BBEE0(void* base, size_t count, size_t width, s32 (*compare)(const void*, const void*));

static FORCEINLINE void** VT(void* object)
{
    return *reinterpret_cast<void***>(object);
}

// @decomp va=0x1409425c0 size=242 status=cleaned name=SortPlayerList subsys=hud_and_rui symbol=SortPlayerList_1409425C0
extern "C" DECOMP_NOINLINE void SortPlayerList_1409425C0(
    u8* self, s32 (*cmp)(const void*, const void*))
{
    s32 count = *reinterpret_cast<s32*>(self + 0x300);
    if (count > 1)
    {
        void** data = *reinterpret_cast<void***>(self + 0x2E8);
        if (data)
        {
            Sort_1411BBEE0(data, static_cast<size_t>(count), 8, cmp);
        }
        else {
            for (s32 end = count - 1; end >= 0; --end)
            {
                for (s32 j = 1; j <= end; ++j)
                {
                    void** arr = *reinterpret_cast<void***>(self + 0x2E8);
                    if (cmp(&arr[j - 1], &arr[j]) < 0)
                    {
                        void** arr2 = *reinterpret_cast<void***>(self + 0x2E8);
                        auto* current = &PointerOps::ThroughSimd(arr2)[j];
                        auto* previous = &PointerOps::ThroughSimd(arr2)[j - 1];
                        void* old = *previous;
                        *previous = *current;
                        *current = old;
                    }
                }
            }
        }
    }
    UpdatePlayerList_1409442B0(self);
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(self)[0x240 / 8])(self, true, 0);
}
