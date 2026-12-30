#include "tier0/platform.h"

namespace
{
extern "C" u64 AlignedHash_14046CD60(const char*);
extern "C" u64 UnalignedHash_14046CD70(const char*);
extern "C" void* g_Buckets_14C05F2D0[32];

static FORCEINLINE u16 Bucket(const char* name)
{
    auto hash = (uintptr_t(name) & 3) ? UnalignedHash_14046CD70 : AlignedHash_14046CD60;
    u64 value = hash(name);
    return u16((value ^ (value >> 11)) & 31);
}
}

// @decomp va=0x1402f5100 symbol=Network_FindNameBucket status=cleaned subsys=network
extern "C" DECOMP_NOINLINE u16 Network_FindNameBucket(const char* first, const char* fallback)
{
    u16 index = Bucket(first);
    if (!g_Buckets_14C05F2D0[index])
        index = Bucket(fallback);
    return index;
}
