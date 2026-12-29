// Color correction: copies color lookup entries.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ColorLookup
{
    int id;
    void* texture;
    void* data;
    bool active;
    float weight;
    bool enabled;
};

struct CorrectionSystem
{
    void* owner;
    ColorLookup** items;
    u8 reserved[16];
    int count;
    int reservedCount;
    int defaultHandle;

    __forceinline ColorLookup* Find(int id)
    {
        for (int i = 0; i < count; ++i)
            if (items[i]->id == id)
                return items[i];
        return nullptr;
    }

};
}

extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

// @decomp va=0x1403a9990 symbol=CopyLookupColors status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CopyLookupColors(CorrectionSystem* self, int handle, const void* colors)
{
    ColorLookup* item = self->Find(handle);
    if (item && item->data)
        MoveBytes_14119E100(item->data, colors, 32 * 32 * 32 * 3);
}
