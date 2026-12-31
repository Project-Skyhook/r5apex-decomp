// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "entity_send_state.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <stdlib.h>

namespace SendOrigin
{
using namespace ServerEntityProxy;

static FORCEINLINE float Offset(float value, int cell, int width)
{
    int distance = abs(width * IndexOps::ThroughCarry(cell) - 65536);
    float delta = value < 0 ? distance + value : value - distance;
    if (delta < 0)
        return 0;
    return delta > width ? float(width) : delta;
}
}
using namespace SendOrigin;

// @decomp va=0x140c29520 symbol=SendProxy_CellOrigin_140C29520 status=cleaned name=SendProxy_CellOrigin subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendProxy_CellOrigin_140C29520(
    const void*, Entity* entity, const void*, Vector* result)
{
    int x, y, z;
    Vector* origin;
    bool valid = false;
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (u8(entity->flags >> 2) & 1))
    {
        // Recorded entities have a live provider and state during the send pass.
        State* sample;
        if (!g_Provider_14238DC98)
            sample = nullptr;
        else
            sample = g_Provider_14238DC98->Get(entity);
        Update_140D03560(entity, sample);
        x = sample->cell.x;
        y = sample->cell.y;
        z = sample->cell.z;
        origin = &sample->origin;
        valid = sample->hasOrigin;
    }
    if (!valid)
    {
        x = entity->cell.x;
        y = entity->cell.y;
        z = entity->cell.z;
        origin = &entity->origin;
    }
    int width = int(float(entity->width));
    result->x = Offset(origin->x, IndexOps::ThroughCarry(x), width);
    PointerOps::ThroughCarry(result)->y = Offset(origin->y, y, width);
    result->z = Offset(origin->z, z, width);
}
