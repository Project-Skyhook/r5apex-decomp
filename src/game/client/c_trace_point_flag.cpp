#include "tier0/platform.h"
#include <intrin.h>

extern "C" void TraceInit_140258CD0(void*, const void*, const void*, u32);
extern "C" void TraceSetup_1402DC940(void*, void*, u32);
extern "C" void TraceExec_140220070(void*, void*);

// @decomp va=0x1409dfd80 size=97 symbol=Client_TraceFlagCheck_1409DFD80 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Client_TraceFlagCheck_1409DFD80(const void* point, void* target)
{
    u8 ray[0x110];
    u8 trace[0x1a40];
    TraceInit_140258CD0(ray, point, point, 0xBFFFFFFFu);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(ray), 0, &address);
    TraceSetup_1402DC940(trace, reinterpret_cast<void*>(address), 0);
    TraceExec_140220070(trace, target);
    return ray[0xd9] != 0;
}
