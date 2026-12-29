// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct ProfileEntry
{
    byte reserved[8];
    const char* name;
    int depth;
    byte pad14[4];
    bool nested;
};

struct Profile
{
    struct Methods
    {
        void* reserved[2];
        void (*End)(Profile*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void* g_DevShotEntries_160676EC8;
extern "C" void* g_DevShotStorage_160676ED0;
extern "C" void CloseDevShotOutput_140299500();
extern "C" volatile int g_ProfileEntryCount_16069FA80;
extern "C" ProfileEntry** volatile g_ProfileEntries_16069FA90;
extern "C" Profile g_Profile_1417330E8;

static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static DECOMP_NOINLINE int DevShotCompare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}

}

// @decomp va=0x140344460 symbol=DevShotGenerator_Shutdown_140344460 status=cleaned name=DevShotGenerator_Shutdown subsys=network
extern "C" DECOMP_NOINLINE void DevShotGenerator_Shutdown_140344460()
{
    constexpr const char* scopeName = "DevShotGenerator_Shutdown()";
    auto* allocator = g_Allocator_14D40B538;
    auto* entries = g_DevShotEntries_160676EC8;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, entries);
    allocator = g_Allocator_14D40B538;
    auto* storage = g_DevShotStorage_160676ED0;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, storage);
    CloseDevShotOutput_140299500();

    int count = g_ProfileEntryCount_16069FA80;
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ProfileEntry* entry;
            int depth;
            auto* cursor = g_ProfileEntries_16069FA90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && DevShotCompare_140466D30(entry->name, scopeName) && !entry->nested)
            {
                static_cast<volatile ProfileEntry*>(entry)->nested = true;
                count = g_ProfileEntryCount_16069FA80;
            }
        }

        if (count > 0)
        {
            auto* cursor = g_ProfileEntries_16069FA90;
            for (int j = 0; j < count; ++j, ++cursor)
            {
                auto* profile = *cursor;
                if (!CompareName(profile->name, scopeName))
                {
                    --profile->depth;
                    break;
                }
            }
        }
    }
    g_Profile_1417330E8.methods->End(&g_Profile_1417330E8);
}


extern "C" __declspec(dllexport) int DevShotCompareNames(const char* a, const char* b)
{
    return DevShotCompare_140466D30(a, b);
}
