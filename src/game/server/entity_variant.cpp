// @decomp-flags /favor:AMD64
#include "game/shared/script_entity_variant.h"

// @decomp va=0x140d19b00 symbol=ReadServerEntityVariant_140D19B00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadServerEntityVariant_140D19B00(ScriptNumeric::VM* vm)
{
    return EntityVariants::ReadEntityVariant<false>(vm);
}
