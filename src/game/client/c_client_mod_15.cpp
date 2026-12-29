#include "tier0/platform.h"

namespace ClientSmallVguiLeaves
{
// @decomp va=0x140674ab0 symbol=?CheckFlag3A92@ClientSmallVguiLeaves@@YA_NPEAE@Z status=cleaned name=sub_140674ab0 subsys=client_entities
DECOMP_NOINLINE bool CheckFlag3A92(u8* ent)
{
    typedef bool (*Fn)(u8*);
    if (ent && (*(Fn**)ent)[0x4b8 / 8](ent))
        return *(bool*)(ent + 0x3a92);
    return false;
}
}
