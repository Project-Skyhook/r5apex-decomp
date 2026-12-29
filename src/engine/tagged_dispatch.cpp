// @decomp-flags /Os
// Source Engine: Forwards tagged engine dispatch calls for 'stgs', 'stlt', and 'efct'.
#include "tier0/platform.h"

extern "C" u64 Dispatch_140297BE0(u32 tag, int size, int kind, u64, u64, u64, u64);

// @decomp va=0x14029f0b0 symbol=Dispatch_73746773 status=cleaned name=Engine_DispatchTag_stgs subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Dispatch_73746773(u64 a, u64 b, u64 c, u64 d)
{
    return Dispatch_140297BE0(0x73746773, 0x48, 0x1f, a, b, c, d);
}

// @decomp va=0x14029f0e0 symbol=Dispatch_73746c74 status=cleaned name=Engine_DispatchTag_stlt subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Dispatch_73746c74(u64 a, u64 b, u64 c, u64 d)
{
    return Dispatch_140297BE0(0x73746c74, 0x48, 0x14, a, b, c, d);
}

// @decomp va=0x14029f140 symbol=Dispatch_65666374 status=cleaned name=Engine_DispatchTag_efct subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Dispatch_65666374(u64 a, u64 b, u64 c, u64 d)
{
    return Dispatch_140297BE0(0x65666374, 0x10, 0x1c, a, b, c, d);
}
