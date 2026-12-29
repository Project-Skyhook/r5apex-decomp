// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Entry
{
    int flags;
    struct Vec
    {
        float x, y, z;
        FORCEINLINE Vec& operator=(const Vec& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            return *this;
        }
    };
    Vec origin;
    float startTime;
    int data2_0, data2_1, data2_2, data2_3;
    float endTime;
    int data3;
    int key;
    int data4_0, data4_1, data4_2, data4_3, data4_4, data4_5;
    u64 context;
};
static_assert(sizeof(Entry) == 80, "Entry layout");
struct Setting
{
    byte reserved[0x6c];
    int enabled;
};
extern "C" Entry g_Entries_16073A2C0[32];
extern "C" Setting* g_RecordActive_1418093F8;
extern "C" unsigned g_Active_14B37BD20;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Setting* g_AllowReplacement_141808808;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
static DECOMP_NOINLINE int FindOverlaySlot_1402C0980(void*, void*, int key)
{
    if (key)
    {
        for (int i = 0; i < 32; ++i)
        {
            if (g_Entries_16073A2C0[i].key == key)
                return i;
        }
    }

    const float now = g_UseOverlayTicks_141822D48
        ? g_OverlayTick_14180A1D4 * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    for (int i = 0; i < 32; ++i)
    {
        if (g_Entries_16073A2C0[i].endTime < now)
            return i;
    }

    if (g_AllowReplacement_141808808->enabled && key < 0x64000000)
    {
        int oldest = -1;
        float time = 0;
        for (int i = 1; i < 32; ++i)
        {
            if (g_Entries_16073A2C0[i].key >= 0x64000000 && (time == 0 || g_Entries_16073A2C0[i].startTime < time))
            {
                time = g_Entries_16073A2C0[i].startTime;
                oldest = i;
            }
        }
        if (oldest != -1)
            return oldest;
    }
    return 0;
}
}

__declspec(dllexport) int FindEntry(int key)
{
    return FindOverlaySlot_1402C0980(nullptr, nullptr, key);
}

// @decomp va=0x1402c0c30 symbol=RefreshOverlaySlots_1402C0C30 status=cleaned name=RefreshOverlaySlots subsys=network
extern "C" DECOMP_NOINLINE void RefreshOverlaySlots_1402C0C30(const Entry* source, int count)
{
    const float now = g_UseOverlayTicks_141822D48
        ? g_OverlayTick_14180A1D4 * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    int available = 0;
    for (int i = 0; i != 32; ++i)
    {
        Entry& slot = g_Entries_16073A2C0[i];
        if ((slot.flags & 0x20) && slot.endTime >= now)
            slot.endTime = 0;
        if (slot.endTime < now)
            ++available;
    }
    if (count > available)
        count = available;
    const s64 total = count;
    if (!total)
        return;
    unsigned mask = g_Active_14B37BD20;
    for (s64 i = 0; i != total; ++i)
    {
        int index = FindOverlaySlot_1402C0980(nullptr, nullptr, 0);
        Entry& slot = g_Entries_16073A2C0[index];
        Clear_14119FFD0(&slot, 0, sizeof(Entry));
        slot.key = 0;
        if (g_RecordActive_1418093F8->enabled)
            g_Active_14B37BD20 = mask |= 1u << index;
        slot.flags = source[i].flags;
        slot.origin = source[i].origin;
        slot.startTime = source[i].startTime;
        slot.data2_0 = source[i].data2_0;
        slot.data2_1 = source[i].data2_1;
        slot.data2_2 = source[i].data2_2;
        slot.data2_3 = source[i].data2_3;
        slot.endTime = source[i].endTime;
        slot.data3 = source[i].data3;
        slot.key = source[i].key;
        slot.data4_0 = source[i].data4_0;
        slot.data4_1 = source[i].data4_1;
        slot.data4_2 = source[i].data4_2;
        slot.data4_3 = source[i].data4_3;
        slot.data4_4 = source[i].data4_4;
        slot.data4_5 = source[i].data4_5;
        slot.context = source[i].context;
    }
}
