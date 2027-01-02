#include "tier0/index_bits.h"
#include "tier0/platform.h"

namespace {
struct Slot {
    u8 reserved[0xE];
    u16 handle;
    u8 gap[0x40];
    const char* name;
    void* material;
    u8 pad[0x20];
    const char* group;
    u8 tail[8];
};
static_assert(sizeof(Slot) == 0x90, "Slot stride");

struct Registry {
    struct Methods {
        void* reserved[10];
        void (*Find)(Registry*, const char*, u16*, const char*);
        void* tail[8];
        void* (*Get)(Registry*);
    }* methods;
};
extern "C" Registry g_Registry_1417406D0;
}
// @decomp va=0x14083c390 size=150 status=cleaned symbol=BindSlots_83c390
extern "C" DECOMP_NOINLINE void BindSlots_83c390(Slot* slots, u32 count)
{
    void* mat = g_Registry_1417406D0.methods->Get(&g_Registry_1417406D0);
    for (u32 i = 0; i < count; ++i)
    {
        u16 handle;
        Slot& slot = slots[i];
        g_Registry_1417406D0.methods->Find(&g_Registry_1417406D0, slot.name, &handle, slot.group);
        slot.handle = handle;
        slot.material = (handle == IndexOps::ThroughSimd(u16(0xffff))) ? nullptr : mat;
    }
}
