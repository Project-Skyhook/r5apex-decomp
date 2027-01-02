#include "tier0/platform.h"
#include <cstring>
extern "C" void PostInit8A6_1408A6910(u8*);

// @decomp va=0x1408a6340 symbol=Ctor8A6_1408A6340 status=cleaned name=sub_1408a6340 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Ctor8A6_1408A6340(u8* self)
{
    u64* p = reinterpret_cast<u64*>(self + 0x48);
    p[0] = 0;
    memset(&p[1], 0, sizeof(u64));
    memset(&p[2], 0, sizeof(u64));
    memset(&p[3], 0, sizeof(u64));
    memset(&p[4], 0, sizeof(u64));
    memset(&p[5], 0, sizeof(u64));
    memset(&p[6], 0, sizeof(u64));
    memset(&p[7], 0, sizeof(u64));
    memset(&p[8], 0, sizeof(u64));
    u64* q = reinterpret_cast<u64*>(self + 0x90);
    q[0] = 0;
    memset(&q[1], 0, sizeof(u64));
    memset(&q[2], 0, sizeof(u64));
    memset(&q[3], 0, sizeof(u64));
    memset(&q[4], 0, sizeof(u64));
    memset(&q[5], 0, sizeof(u64));
    memset(&q[6], 0, sizeof(u64));
    memset(&q[7], 0, sizeof(u64));
    memset(&q[8], 0, sizeof(u64));
    PostInit8A6_1408A6910(self);
    return self;
}
