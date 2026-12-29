// Shared weapons: server and client recoil axis calculation helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Globals
{
    byte pad[0x28];
    float simtime;
};
extern "C" Globals* g_Client_14171F448;
extern "C" Globals* g_Server_14D4EC368;

template <Globals*& globals, int value, int burst, int alternate, int flag, int count,
          int freeze, int last, int delay, int rate>
static FORCEINLINE float Recoil(byte* self, int axis)
{
    float amount = axis == 0 ? *reinterpret_cast<float*>(self + value)
                             : *reinterpret_cast<float*>(self + value + 4);
    if (amount < FLT_EPSILON)
        return 0.f;
    float now = globals->simtime;
    if ((*reinterpret_cast<int*>(self + burst) > 0 || (!*reinterpret_cast<int*>(self + alternate) && !self[flag])) &&
        *reinterpret_cast<int*>(self + count) > 0)
        now = *reinterpret_cast<float*>(self + freeze);
    float elapsed = now - *reinterpret_cast<float*>(self + last) - *reinterpret_cast<float*>(self + delay);
    if (!(elapsed <= 0.f))
    {
        amount -= elapsed * *reinterpret_cast<float*>(self + rate);
        if (amount <= 0.f)
            return 0.f;
    }
    return amount;
}
}

// @decomp va=0x14101a180 symbol=ServerRecoilAxis_14101A180 status=cleaned name=ServerRecoilAxis subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ServerRecoilAxis_14101A180(byte* self, int axis)
{
    return Recoil<g_Server_14D4EC368, 0x127c, 0x1814, 0x2750, 0x1961, 0x29bc, 0x1200, 0x11f4, 0x1e94, 0x1e98>(self, axis);
}

// @decomp va=0x140a573f0 symbol=ClientRecoilAxis_140A573F0 status=cleaned name=ClientRecoilAxis subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ClientRecoilAxis_140A573F0(byte* self, int axis)
{
    return Recoil<g_Client_14171F448, 0x138c, 0x18a4, 0x27e0, 0x19f1, 0x2a4c, 0x1310, 0x1304, 0x1f24, 0x1f28>(self, axis);
}
