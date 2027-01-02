#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct AINavNode
{
    using Update = void (*)(AINavNode*, int*);
    Update* vtbl;
    byte reserved[0x480];
    int slot488;
    int slot48c;
};
}

// @decomp va=0x140e86bb0 symbol=AI_SetNavSlots status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetNavSlots(AINavNode* self, int val)
{
    const int clamped = (val <= 0x7ffff) ? val : 0x7ffff;
    AINavNode* node = PointerOps::ThroughSimd(self);
    if (node->slot48c == -1 && clamped != -1)
    {
        node->vtbl[0x7b8 / 8](self, &self->slot48c);
        node->slot48c = clamped;
    }
    if (node->slot488 == -1 && clamped != -1)
    {
        node->vtbl[0x7a0 / 8](self, &self->slot488);
        node->slot488 = clamped;
    }
}
