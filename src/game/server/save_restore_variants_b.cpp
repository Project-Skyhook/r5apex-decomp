#include "tier0/platform.h"

namespace
{
struct SaveBlock
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Process() = 0;
};

struct SaveBlockSet
{
    u8 reserved[0x28];
    SaveBlock** blocks;
    u8 pad[0x10];
    s32 count;
};
}

// @decomp va=0x140c11c90 symbol=SaveBlockSet_Process_140C11C90 status=cleaned name=CSaveRestoreBlockSet::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveBlockSet_Process_140C11C90(SaveBlockSet* self)
{
    for (s32 i = 0; i < self->count; ++i)
        self->blocks[i]->Process();
}
