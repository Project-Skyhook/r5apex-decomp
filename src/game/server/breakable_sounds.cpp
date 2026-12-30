#include "game/shared/random_stream.h"
#include "tier0/pointer_bits.h"

extern "C" void EmitBreakSound_14103EAB0(u8* self, const char* name);

// @decomp va=0x140d4b820 symbol=CBreakable_EmitBreakSound_140D4B820 status=cleaned name=CBreakable::EmitBreakSound subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBreakable_EmitBreakSound_140D4B820(u8* self)
{
    s32 mat = *reinterpret_cast<s32*>(self + 0xb18);
    u8* breakable = PointerOps::ThroughSimd(self);
    if (mat == 6)
    {
        auto& random = GameRandom::g_Random_14241D000;
        if (random.methods->RandomInt(&random, 0, 1))
            mat = 2;
    }
    if (mat >= 0 && mat <= 9)
    {
        switch (mat)
        {
        case 0:
        case 7:
            EmitBreakSound_14103EAB0(PointerOps::ThroughSimd(breakable), "Breakable.MatGlass");
            return;
        case 1:
            EmitBreakSound_14103EAB0(breakable, "Breakable.MatWood");
            return;
        case 2:
        case 9:
            EmitBreakSound_14103EAB0(breakable, "Breakable.MatMetal");
            return;
        case 4:
        case 8:
            EmitBreakSound_14103EAB0(breakable, "Breakable.MatConcrete");
            return;
        case 6:
            EmitBreakSound_14103EAB0(breakable, "Breakable.Computer");
            break;
        default:
            break;
        }
    }
}
