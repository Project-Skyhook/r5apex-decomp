#include <intrin.h>
// @decomp-flags /fp:precise
#include "entity_send_state.h"

namespace ServerAngleProxy
{
using namespace ServerEntityProxy;
extern "C" float Floor_141201848(float);

static FORCEINLINE float Wrap(float degrees)
{
    float turns = degrees / 360.0f;
    return (turns - Floor_141201848(turns)) * 360.0f;
}

static FORCEINLINE void Send(Entity* entity, float* out)
{
    const float* overrideAngles;
    bool valid;
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (byte(entity->flags >> 2) & 1))
    {
        // Entities with recorded physics must have a history before the send pass.
        State* state;
        if (!g_Provider_14238DC98)
            state = nullptr;
        else
            state = g_Provider_14238DC98->Get(entity);
        Update_140D03560(entity, state);
        valid = state->hasAngles;
        overrideAngles = reinterpret_cast<const float*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(state->angles))));
    }
    else
        valid = false;
    u64 current;
    _addcarry_u64(0, reinterpret_cast<u64>(entity->angles), 0, &current);
    const float* angles = valid ? overrideAngles : reinterpret_cast<const float*>(current);
    out[0] = Wrap(angles[0]);
    out[1] = Wrap(angles[1]);
    out[2] = Wrap(angles[2]);
}
}
using namespace ServerAngleProxy;

// @decomp va=0x140ce0520 symbol=SendAngles_140CE0520 status=cleaned name=sub_140ce0520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendAngles_140CE0520(void*, Entity* entity, const void*, float* out)
{
    Send(entity, out);
}

// @decomp va=0x140e39a30 symbol=SendAngles_140E39A30 status=cleaned name=sub_140e39a30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendAngles_140E39A30(void*, Entity* entity, const void*, float* out)
{
    Send(entity, out);
}
