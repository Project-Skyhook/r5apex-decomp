#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct HashEntry { u32 hash; u32 pad; };
extern "C" HashEntry* g_HashEntries_14C05F2A0;
extern "C" s32* g_HashBuckets_14C05F2A8;
extern "C" u32 g_HashMask_14C05F2C0;
extern "C" u64 __fastcall StrHash_Aligned_14046CD60(const char* s);
extern "C" u64 __fastcall StrHash_Unaligned_14046CD70(const char* s);
}

// @decomp va=0x1402fbf00 symbol=GlobalStrHash_FindOrMissing status=cleaned name=GlobalStrHash_FindOrMissing subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall GlobalStrHash_FindOrMissing(void* /*self*/, const char* s)
{
    if (s[0])
    {
        for (;;)
        {
            u64 h64 = (((uintptr_t)s & 3) ? StrHash_Unaligned_14046CD70 : StrHash_Aligned_14046CD60)(s);
            u32 h = (u32)(h64 >> 32) ^ (u32)h64;
            HashEntry* entries = g_HashEntries_14C05F2A0;
            u32 probe = h;
            HashEntry* found = nullptr;
            for (;;)
            {
                _ReadBarrier();
                probe &= g_HashMask_14C05F2C0;
                s32 idx = g_HashBuckets_14C05F2A8[probe];
                if (idx >= 0)
                {
                    const uintptr_t address = reinterpret_cast<uintptr_t>(entries) + static_cast<uintptr_t>(idx) * sizeof(HashEntry);
                    HashEntry* e = reinterpret_cast<HashEntry*>(address);
                    if (entries[idx].hash == h)
                    {
                        found = e;
                        break;
                    }
                }
                else if (idx == -1)
                    break;
                ++probe;
            }
            if (found)
                goto success;
            if (!strcmp(s, "missing"))
                return -1;
            s = "missing";
            continue;
        success:
            return static_cast<s32>(found - g_HashEntries_14C05F2A0);
        }
    }
    return -1;
}
