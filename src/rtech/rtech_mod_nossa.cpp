// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from zqfr_color_lookups.cpp ---
namespace src_m0 {
// Color correction: lookup weight, enable/disable, and default lookup helpers.

namespace
{
struct ColorLookup
{
    int id;
    void* texture;
    u8 reserved[8];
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

    FORCEINLINE ColorLookup* FindByHandle(int id)
    {
        int index = 0;
        if (count <= 0)
            return nullptr;
        s64 n = count;
        s64 i = 0;
        ColorLookup** cursor = items;
        do
        {
            if ((*cursor)->id == id)
                return items[index];
            ++index;
            ++i;
            ++cursor;
        } while (i < n);
        return nullptr;
    }
};
}

// @decomp va=0x1403a8eb0 symbol=GetLookupWeight status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float GetLookupWeight(CorrectionSystem* list, int id)
{
    ColorLookup* item = list->Find(id);
    return item ? item->weight : 0.0f;
}

// @decomp va=0x1403a8f70 symbol=ActivateColorLookup status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ActivateColorLookup(CorrectionSystem* list, int id)
{
    if (ColorLookup* item = list->Find(id))
        item->active = true;
}

// @decomp va=0x1403aa420 symbol=SetColorLookupEnabled status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetColorLookupEnabled(CorrectionSystem* list, int id, bool enabled)
{
    if (ColorLookup* item = list->Find(id))
        item->enabled = enabled;
}

// @decomp va=0x1403a9120 symbol=DeactivateColorLookup status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DeactivateColorLookup(CorrectionSystem* list, int id, bool reset)
{
    if (ColorLookup* item = list->Find(id))
    {
        item->active = false;
        if (reset)
        {
            using Reset = void (*)(void*, int, int, int);
            (*static_cast<Reset**>(item->texture))[17](item->texture, 0, 0, 0);
        }
    }
}

extern "C" void RefreshColorLookups_1403a8990(CorrectionSystem*);
extern "C" void ResetLookup_1403A9A10(CorrectionSystem*, int);
extern "C" void LoadLookup_1403A91A0(CorrectionSystem*, int, const char*);

// @decomp va=0x1403a8e50 symbol=RaiseLookupWeight status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RaiseLookupWeight(CorrectionSystem* list, int id, float weight)
{
    ColorLookup* item = list->FindByHandle(id);
    if (item && weight > item->weight)
        item->weight = weight;
    RefreshColorLookups_1403a8990(list);
}

// @decomp va=0x1403a88f0 symbol=ResetDefaultLookup status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResetDefaultLookup(CorrectionSystem* list)
{
    if (list->FindByHandle(list->defaultHandle))
        ResetLookup_1403A9A10(list, list->defaultHandle);
}

// @decomp va=0x1403a87c0 symbol=LoadDefaultLookup status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadDefaultLookup(CorrectionSystem* list, const char* name)
{
    if (list->FindByHandle(list->defaultHandle))
        LoadLookup_1403A91A0(list, list->defaultHandle, name);
}
} // namespace src_m0

// --- Merged from zqfr_lookup_colors.cpp ---
namespace src_m1 {
// Color correction: copies color lookup entries.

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
} // namespace src_m1
