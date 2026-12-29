// Server linear and angular push motion advance helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace PushMotion
{
struct Vector { float x, y, z; };
extern "C" Vector g_zeroVelocity_167215060;
extern "C" Vector g_zeroAngles_167215070;
extern "C" u8* TryLinear_140D7FC70(u8*, u8*, float);
extern "C" u8* TryAngular_140D7F960(u8*, u8*, float);
}
using namespace PushMotion;

// @decomp va=0x140d80ed0 symbol=AdvanceLinear_140D80ED0 status=cleaned name=AdvanceLinear subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* AdvanceLinear_140D80ED0(u8* entity, float dt)
{
    float& time = *reinterpret_cast<float*>(entity + 0x434);
    time = dt + time;
    const Vector& velocity = *reinterpret_cast<Vector*>(entity + 0x468);
    if (g_zeroVelocity_167215060.x == velocity.x && g_zeroVelocity_167215060.y == velocity.y && g_zeroVelocity_167215060.z == velocity.z)
        return nullptr;
    u8* blocker = TryLinear_140D7FC70(entity, entity, dt);
    if (blocker)
        time -= dt;
    return blocker;
}

// @decomp va=0x140d80f70 symbol=AdvanceAngular_140D80F70 status=cleaned name=AdvanceAngular subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* AdvanceAngular_140D80F70(u8* entity, float dt)
{
    float& time = *reinterpret_cast<float*>(entity + 0x434);
    time = dt + time;
    const Vector& velocity = *reinterpret_cast<Vector*>(entity + 0x3e8);
    if (g_zeroAngles_167215070.x == velocity.x && g_zeroAngles_167215070.y == velocity.y && g_zeroAngles_167215070.z == velocity.z)
        return nullptr;
    u8* blocker = TryAngular_140D7F960(entity, entity, dt);
    if (blocker)
        time -= dt;
    return blocker;
}
