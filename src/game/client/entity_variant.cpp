// @decomp-flags /favor:AMD64
#include "game/shared/script_entity_variant.h"

// @decomp va=0x1406aab30 symbol=ReadClientEntityVariant_1406AAB30 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int ReadClientEntityVariant_1406AAB30(ScriptNumeric::VM* vm)
{
    return EntityVariants::ReadEntityVariant<true>(vm);
}
