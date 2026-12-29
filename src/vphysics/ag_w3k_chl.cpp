// client: CHLClient event listener dispatch helper.
#include "tier0/platform.h"

namespace ChlW3K {

struct EventData {
    u8 bytes[0x40];
};

struct ListenerList {
    u8 pad00[0x10];
    void (__fastcall **callbacks)(EventData);  // 0x10
    u8 pad18[0x10];
    s32 count;                                  // 0x28
};

struct SlotEntry {
    u8 pad00[0x18];
    ListenerList* list;                         // 0x18
};

extern "C" {
extern SlotEntry* g_slots_142323388_w3kch;
extern s32 g_slotCount_1423233A4_w3kch;
}

} // namespace ChlW3K

using namespace ChlW3K;

// @decomp va=0x1405be110 size=185 status=cleaned symbol=CHLClient_vfunc59_w3k
extern "C" DECOMP_NOINLINE bool CHLClient_vfunc59_w3k(void* self, s32 idx, const EventData* data) {
    if (idx < 0 || idx >= g_slotCount_1423233A4_w3kch) {
        return false;
    }
    ListenerList* list = g_slots_142323388_w3kch[idx].list;
    if (!list) {
        return false;
    }
    s32 n = list->count;
    for (s32 i = 0; i < n; ++i) {
        list->callbacks[i](*data);
    }
    return true;
}
