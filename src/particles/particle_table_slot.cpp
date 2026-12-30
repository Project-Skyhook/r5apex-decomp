#include "tier0/platform.h"
#include <string.h>

namespace
{
struct TimerSlotEntry
{
    u64 value;
    union { u64 flags; u8 active; };
    const char* name;
    union { u64 time; s32 tick; };
};
static_assert(sizeof(TimerSlotEntry) == 0x20, "TimerSlotEntry size");

struct TimerVec
{
    TimerSlotEntry* data;
    u8              pad[0x10];
    s32             count;
};

}

extern "C" u8 g_SymTbl_1657893a8[];
extern "C" s32 ParticleTable_FindName_140B5CCB0(void* self, const char* name);
extern "C" const char* Sym_Alloc_14047bda0(void* tbl, const char* name);
extern "C" void UtlVecAddMult_140bca490(void* vec, s32 count);

// @decomp va=0x140b5cd50 symbol=Timer_AllocSlot_140B5CD50 status=cleaned name=sub_140b5cd50 subsys=particles
extern "C" DECOMP_NOINLINE s32 Timer_AllocSlot_140B5CD50(u8* self, const char* name)
{
    s32 idx = ParticleTable_FindName_140B5CCB0(self, name);
    if (idx != -1)
        return idx;
    TimerSlotEntry entry;
    memset(&entry.flags, 0, sizeof(entry.flags));
    entry.time = 0;
    entry.active = 0;
    entry.tick = 0;
    memset(&entry.name, 0, sizeof(entry.name));
    entry.value = 0;
    const char* sym = nullptr;
    if (name && name[0])
    {
        sym = Sym_Alloc_14047bda0(g_SymTbl_1657893a8, name);
        if (!sym || !sym[0])
            sym = nullptr;
    }
    entry.name = sym;
    auto* vec = reinterpret_cast<TimerVec*>(self + 0x98);
    s32 pos = vec->count;
    UtlVecAddMult_140bca490(vec, 1);
    vec->data[pos] = entry;
    return pos;
}
