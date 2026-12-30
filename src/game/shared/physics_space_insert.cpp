// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

#include "game/shared/dx_geom_move.h"

using PhysicsSpace::Geometry;

static DECOMP_NOINLINE void MarkSpaceMoved_140A816D0(Geometry* space)
{
    PhysicsSpace::MarkMoved(space);
}

// @decomp va=0x140aa43a0 size=87 status=cleaned symbol=Phys_SweepSpaceAdd
extern "C" DECOMP_NOINLINE void Phys_SweepSpaceAdd(u8* space, u8* item) {
    *reinterpret_cast<u8**>(item + 0x30) = space;
    _WriteBarrier();
    u8** head = reinterpret_cast<u8**>(space + 0x2e98);
    u8** nextSlot = reinterpret_cast<u8**>(item + 0x20);
    *nextSlot = *head;
    *reinterpret_cast<u8***>(item + 0x28) = head;
    if (*head) {
        *reinterpret_cast<u8***>(*head + 0x28) = nextSlot;
    }
    *head = item;
    ++*reinterpret_cast<s32*>(space + 0x2e90);
    *reinterpret_cast<u64*>(space + 0x2ea8) = 0;
    *reinterpret_cast<u32*>(item + 0x38) |= 0x43u;
    MarkSpaceMoved_140A816D0(reinterpret_cast<Geometry*>(space));
    *reinterpret_cast<s32*>(item + 0x14) = -1;
}
