// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "send_cell_offset.h"

using namespace SendOrigin;

// @decomp va=0x140c29520 symbol=SendProxy_CellOrigin_140C29520 status=cleaned name=SendProxy_CellOrigin subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendProxy_CellOrigin_140C29520(
    const void*, Entity* entity, const void*, Vector* result)
{
    Encode<false>(entity, result);
}

// @decomp va=0x140ce0a30 symbol=SendRelativeOrigin_140CE0A30 status=cleaned name=SendRelativeOrigin subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendRelativeOrigin_140CE0A30(
    const void*, Entity* entity, const void*, Vector* result)
{
    Encode<true>(entity, result);
}

// @decomp va=0x140ce0bd0 symbol=SendRelativeOriginXY_140CE0BD0 status=cleaned name=SendRelativeOriginXY subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendRelativeOriginXY_140CE0BD0(
    const void*, Entity* entity, const void*, Vector2D* result)
{
    Encode<true>(entity, result);
}
