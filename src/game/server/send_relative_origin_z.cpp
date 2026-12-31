// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "send_cell_offset.h"

using namespace SendOrigin;

// @decomp va=0x140ce0d10 size=229 symbol=SendRelativeOrigin_140CE0D10 status=cleaned name=SendRelativeOriginZ subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendRelativeOrigin_140CE0D10(void*, Entity* entity, const void*, float* out)
{
    Encode<true>(entity, out);
}
