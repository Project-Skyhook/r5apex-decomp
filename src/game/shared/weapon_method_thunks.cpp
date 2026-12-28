#include "tier0/platform.h"

extern "C" float Sub_140A613A0(); // 0x140a613a0
extern "C" float Sub_140A614A0(); // 0x140a614a0
extern "C" float Sub_140A61500(); // 0x140a61500

// @decomp va=0x140905450 symbol=Method_Forward_140905450 status=cleaned name=sub_140905450 subsys=client_entities
extern "C" DECOMP_NOINLINE float Method_Forward_140905450()
{
    return Sub_140A61500();
}

// @decomp va=0x1409054b0 symbol=Method_Forward_1409054B0 status=cleaned name=sub_1409054b0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Method_Forward_1409054B0()
{
    return Sub_140A614A0();
}

// @decomp va=0x140905680 symbol=Method_Forward_140905680 status=cleaned name=sub_140905680 subsys=client_entities
extern "C" DECOMP_NOINLINE float Method_Forward_140905680()
{
    return Sub_140A613A0();
}
