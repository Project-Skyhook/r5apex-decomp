// Selects the matching CPU Level KeyValues preset from logical/physical core counts and clock speed.
#include <intrin.h>
#include "tier0/platform.h"

struct CpuLevelKey
{
    byte reserved[48];
    CpuLevelKey* peer;
    CpuLevelKey* child;
};
struct CpuInfo
{
    byte reserved[5];
    byte logical;
    byte physical;
    __int64 frequency;
};
extern "C" {
CpuInfo* GetCpuInfo_140463890();
CpuLevelKey* FindKey_1404744E0(CpuLevelKey*, const char*, bool);
const char* GetString_140474AE0(CpuLevelKey*, const char*, const char*);
int KeyValues_GetInt(CpuLevelKey*, const char*, int);
void KV_CopySubkeyStrings(CpuLevelKey*, CpuLevelKey*);
}

static FORCEINLINE bool IsCpuLevel(CpuLevelKey* key)
{
    __int64 count = 9;
    const char* match = "CPU Level";
    CpuLevelKey* node = FindKey_1404744E0(key, "name", false);
    node = reinterpret_cast<CpuLevelKey*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)node)));
    const char* name = GetString_140474AE0(node, nullptr, "");
    __int64 delta = (__int64)name - (__int64)match;
    do
    {
        char c = match[delta];
        --count;
        if (c != *match) return false;
        if (!c) return true;
        ++match;
    }
    while (count > 0);
    return true;
}

// @decomp va=0x140366020 symbol=SelectCpuLevel_140366020 status=cleaned name=SelectCpuLevel subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SelectCpuLevel_140366020(CpuLevelKey* settings, CpuLevelKey* output)
{
    CpuInfo* info = GetCpuInfo_140463890();
    CpuLevelKey* best = nullptr;
    int bestLevel = 0;
    int logical = info->logical;
    int physical = info->physical;
    int mhz = int(info->frequency / 1000000);
    for (CpuLevelKey* key = settings ? settings->child : nullptr; key; key = key->peer)
    {
        if (!IsCpuLevel(key)) continue;
        CpuLevelKey* minLog = FindKey_1404744E0(key, "min_log_processor_count", false);
        CpuLevelKey* maxLog = FindKey_1404744E0(key, "max_log_processor_count", false);
        CpuLevelKey* minPhys = FindKey_1404744E0(key, "min_phys_processor_count", false);
        CpuLevelKey* maxPhys = FindKey_1404744E0(key, "max_phys_processor_count", false);
        CpuLevelKey* minClock = FindKey_1404744E0(key, "min_clockspeed", false);
        CpuLevelKey* maxClock = FindKey_1404744E0(key, "max_clockspeed", false);
        CpuLevelKey* level = FindKey_1404744E0(key, "cpu_level", false);
        if (!minLog || !maxLog || !minPhys || !maxPhys || !minClock || !maxClock || !level) continue;
        if (KeyValues_GetInt(minLog, nullptr, 0) > logical || logical > KeyValues_GetInt(maxLog, nullptr, 0) ||
            KeyValues_GetInt(minPhys, nullptr, 0) > physical || physical > KeyValues_GetInt(maxPhys, nullptr, 0) ||
            KeyValues_GetInt(minClock, nullptr, 0) > mhz || mhz > KeyValues_GetInt(maxClock, nullptr, 0)) continue;
        int value = KeyValues_GetInt(level, nullptr, 0);
        if (value >= bestLevel)
        {
            best = key;
            bestLevel = value;
        }
    }
    if (best) KV_CopySubkeyStrings(best, output);
}
