// Source Engine networksystem: LocalTimeOffset implementation.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void GetSystemTimeAsFileTime(u64*);
extern "C" __declspec(dllimport) int FileTimeToLocalFileTime(const u64*, u64*);

// @decomp va=0x14031e980 symbol=LocalTimeOffset_14031E980 status=cleaned name=LocalTimeOffset subsys=network
extern "C" DECOMP_NOINLINE int LocalTimeOffset_14031E980()
{
    u64 utc, local;
    GetSystemTimeAsFileTime(&utc);
    if (!FileTimeToLocalFileTime(&utc, &local))
        return 0;
    s64 seconds = s64(local / 10000000) - s64(utc / 10000000);
    return int(seconds / 3600);
}
