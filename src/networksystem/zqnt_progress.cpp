// @decomp-ltcg
// @decomp-flags /fp:precise
// Reads Origin enumeration progress records under lock and reports error-level metrics.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}


struct Record
{
    byte pad[8];
    const char* name;
    byte reserved[104];
    double value;
    const char* text;
    double next;
    const char* nextText;
    byte tail[40];

    static void* operator new[](size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }
};

extern "C" void EndRead_1410A2BE0(void*);

extern "C" int Read_1410A37C0(void*, Record*, size_t, size_t, size_t, size_t*);

static_assert(sizeof(Record) == 192, "Record layout");
struct CriticalSection { u64 data[5]; };
struct MetricSetting { byte pad[0x6c]; int enabled; };
extern "C" CriticalSection g_Lock_160697B30;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" const char** g_Names_160697A80;
extern "C" int g_Count_160697A98;
extern "C" char** g_Labels_160697AA0;
extern "C" unsigned* g_Values_160697AC0;
extern "C" char** g_Next_160697AE0;
extern "C" bool g_Complete_1634F16A4;
extern "C" int g_ErrorLevel_1634F16A8;
extern "C" MetricSetting* g_Metrics_141871D58;
extern "C" void SubmitMetric_140234980(const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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
}
}

// @decomp va=0x1403308d0 symbol=ReadProgress_1403308D0 status=cleaned name=ReadProgress subsys=network
extern "C" DECOMP_NOINLINE int ReadProgress_1403308D0(void*, void* reader, size_t count, size_t, int)
{
    EnterCriticalSection(&g_Lock_160697B30);
    int numNames = g_Count_160697A98;
    Record* records = new Record[count];
    size_t received = 0;
    int result = Read_1410A37C0(reader, records, count * sizeof(Record), 0, count, &received);
    if (!result)
    {
        for (int i = 0; size_t(i) < count; ++i)
        {

            const char* name = records[i].name;
            for (int j = 0; j < numNames; ++j)
            {
                if (Compare_140466D30(name, g_Names_160697A80[j]))
                    continue;
                char* text = g_Labels_160697AA0[j];
                Copy_1411BD6D0(text, records[i].text, 16);
                text[15] = 0;
                _ReadWriteBarrier();
                g_Values_160697AC0[j] = unsigned(records[i].value * 100.0 + 0.5);
                if (records[i].next > records[i].value)
                {
                    text = g_Next_160697AE0[j];
                    Copy_1411BD6D0(text, records[i].nextText, 16);
                    text[15] = 0;
                }
                break;
            }
        }
        g_Complete_1634F16A4 = true;
    }
    else
    {
        g_ErrorLevel_1634F16A8 = result;
        if (g_Metrics_141871D58->enabled)
            SubmitMetric_140234980("s_origin.errorLevel.%s.%d:1|c\n", "OriginReadEnumerationSync", result);
    }
    EnsureAllocator();
    g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records);
    EndRead_1410A2BE0(reader);
    LeaveCriticalSection(&g_Lock_160697B30);
    return result;
}
