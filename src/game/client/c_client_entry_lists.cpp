#include "tier0/platform.h"

// @decomp va=0x14087f9b0 symbol=GetClientEntryList_14087F9B0 status=cleaned name=GetClientEntryList subsys=client_entities
extern "C" DECOMP_NOINLINE void GetClientEntryList_14087F9B0(u8* self, unsigned index, u8** entries, int* count)
{
    using Enabled = bool (*)(u8*);
    if (!(*reinterpret_cast<Enabled**>(self))[0x518 / 8](self))
        return;
    if (index > 1)
        return;
    if (index != 1)
    {
        *entries = self + 0xb30;
        *count = *reinterpret_cast<int*>(self + 0xbb0);
    }
    else
    {
        *entries = self + 0xb70;
        *count = *reinterpret_cast<int*>(self + 0xbb4);
    }
}
