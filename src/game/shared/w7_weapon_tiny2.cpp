// Weapon-side doubly-linked list node unlink and reset helper.

#include "tier0/platform.h"

// Unlinks self from its parent's intrusive doubly-linked list (head at parent+0x38,
// count at parent+0x40, prev at +0x28, next at +0xC0), sets bit 0x4 in flags (+0x40),
// and zeroes embedded range/state fields.
// @decomp va=0x140aa66a0 symbol=WeaponListNode_UnlinkAndClear status=cleaned name=WeaponListNode::UnlinkAndClear subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(u8* self)
{
    u8* parent = *reinterpret_cast<u8**>(self + 0x00);
    u8* next = *reinterpret_cast<u8**>(self + 0xc0);
    if (*reinterpret_cast<u8**>(parent + 0x38) == self)
    {
        *reinterpret_cast<u8**>(parent + 0x38) = next;
        u8* n2 = *reinterpret_cast<u8**>(self + 0xc0);
        if (n2)
            *reinterpret_cast<u8**>(n2 + 0x28) = nullptr;
    }
    else
    {
        u8* prev = *reinterpret_cast<u8**>(self + 0x28);
        *reinterpret_cast<u8**>(prev + 0xc0) = next;
        u8* n2 = *reinterpret_cast<u8**>(self + 0xc0);
        if (n2)
            *reinterpret_cast<u8**>(n2 + 0x28) = *reinterpret_cast<u8**>(self + 0x28);
    }
    u8* p2 = *reinterpret_cast<u8**>(self + 0x00);
    *reinterpret_cast<u8**>(self + 0xc0) = nullptr;
    *reinterpret_cast<u8**>(self + 0x28) = nullptr;
    (*reinterpret_cast<s32*>(p2 + 0x40))--;
    *reinterpret_cast<u32*>(self + 0x40) |= 4u;
    *reinterpret_cast<u64*>(self + 0x38) = 0;
    *reinterpret_cast<u64*>(self + 0x1b4) = 0;
    *reinterpret_cast<u32*>(self + 0x1b0) = 0;
    *reinterpret_cast<u64*>(self + 0x1c4) = 0;
    *reinterpret_cast<u32*>(self + 0x1c0) = 0;
    *reinterpret_cast<u64*>(self + 0x224) = 0;
    *reinterpret_cast<u32*>(self + 0x220) = 0;
    *reinterpret_cast<u64*>(self + 0x234) = 0;
    *reinterpret_cast<u32*>(self + 0x230) = 0;
}
