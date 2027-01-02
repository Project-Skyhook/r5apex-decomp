// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

extern "C" void Changed_1405F5FC0(u8*, int, float, float);
extern "C" void Notify_1409E4590(u8*, int, int);
extern "C" u8* Player_1407DBCC0(u8*);
extern "C" void* g_Engine_14D415040;
extern "C" u8* g_Enabled_1418095A8;
extern "C" void Apply_140A1A480(u8*, u8*);

// @decomp va=0x1407dfd20 symbol=OnAnimationDataChanged_1407DFD20 status=cleaned name=OnAnimationDataChanged subsys=animation
extern "C" DECOMP_NOINLINE void OnAnimationDataChanged_1407DFD20(u8* network, int update, float oldTime, float newTime)
{
    Changed_1405F5FC0(network, update, oldTime, newTime);
    if (update == 1)
    {
        if (network[0x12e8])
            Notify_1409E4590(network - 0x18, *reinterpret_cast<int*>(network + 0x12ec), *reinterpret_cast<int*>(network + 0x12f8));
        network[0x257a] = 1;
    }
    u32 flags = *reinterpret_cast<u32*>(network + 0x37c) >> 18;
    _ReadBarrier();
    if (!(flags & 1))
        return;
    u8* player = Player_1407DBCC0(network - 0x18);
    if (!player)
        return;
    using Query = bool (*)(void*);
    if (player[0x3a93] && !(*reinterpret_cast<Query**>(g_Engine_14D415040))[0x7e8 / 8](g_Engine_14D415040) &&
        (*reinterpret_cast<Query**>(g_Engine_14D415040))[0x808 / 8](g_Engine_14D415040) &&
        *reinterpret_cast<int*>(g_Enabled_1418095A8 + 0x6c))
        return;
    Apply_140A1A480(player, network - 0x18);
}
