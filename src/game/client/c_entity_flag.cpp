#include <intrin.h>
#include "tier0/platform.h"

extern "C" u8* g_Disable_141F29FC8;
extern "C" u8* g_Time_14171F448;
extern "C" void Update_1407F1510(u8*);
extern "C" void Refresh_1407D8FF0(u8*);

// @decomp va=0x140617090 symbol=UpdateEntityFlag_140617090 status=cleaned name=UpdateEntityFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityFlag_140617090(u8* self, bool enable)
{
    bool active = enable || !*reinterpret_cast<int*>(g_Disable_141F29FC8 + 0x6c);
    self[0x90] = active;
    if (active && *reinterpret_cast<int*>(self + 0x38))
        Update_1407F1510(self + 0x458);
    *reinterpret_cast<int*>(self + 0x8c0) = *reinterpret_cast<int*>(g_Time_14171F448 + 0x40);
    *reinterpret_cast<int*>(self + 0x124) = -1;
    _ReadWriteBarrier();
    if (self[0x90])
        Refresh_1407D8FF0(self);
}
