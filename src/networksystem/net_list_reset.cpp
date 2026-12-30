#include "tier0/pointer_bits.h"
#include "tier0/sized_delete.h"

namespace
{
struct NetListItem
{
    u8 pad00[0x18];
    s32 state;    // +0x18
    u8 pad1c[0x04];
};

struct NetListObj
{
    void* head;          // +0x00
    u8 pad08[0x08];
    NetListItem* items;  // +0x10
    u8 pad18[0x10];
    s32 count;           // +0x28
};

extern "C" void __fastcall NetList_Load_14033E440(NetListObj* self, void* arg); // 0x14033e440
}

// @decomp va=0x14033ec00 symbol=NetList_ResetAndLoad status=cleaned name=NetList_ResetAndLoad subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetList_ResetAndLoad(NetListObj* self, void* arg)
{
    arg = PointerOps::ThroughSimd(arg);
    if (self->head)
    {
        operator_delete_sized(self->head, 0x18);
        self = PointerOps::ThroughCarry(self);
        self->head = nullptr;
    }
    s32 n = self->count;
    _WriteBarrier();
    for (s32 i = 0; i < n; ++i)
        self->items[i].state = 0;
    NetList_Load_14033E440(self, PointerOps::ThroughSimd(arg));
}
