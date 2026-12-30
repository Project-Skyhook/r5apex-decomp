#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Peer { byte reserved[12]; char name[204]; };
extern "C" bool NetRelay_GetPeerInfo(int, Peer*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x140200180 symbol=EngineClient_GetRelayName status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineClient_GetRelayName(void*, int index, char* dest, int length)
{
    Peer info;
    s64 count = length;
    if (NetRelay_GetPeerInfo(index, &info))
    {
        Copy_1411BD6D0(dest, info.name, count);
        if (count > 0)
            dest[count - 1] = 0;
        return true;
    }
    Copy_1411BD6D0(dest, "", count);
    if (count > 0)
        dest[count - 1] = 0;
    return false;
}
