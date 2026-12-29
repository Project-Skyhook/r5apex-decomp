// @decomp-flags /d2Loop1
// Enumerates host network adapter bind addresses via GetAdaptersInfo.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct Adapter
{
    Adapter* next;
    byte reserved[0x1a4 - 8];
    unsigned type;
    byte other[0x18];
    char address[16];
    byte tail[0x2c0 - 0x1d0];
};
static_assert(sizeof(Adapter) == 0x2c0, "Adapter size");

struct Text
{
    char* data;
    s64 capacity, grow, length;
};
struct Flags
{
    byte* data;
    s64 capacity, grow;
    int count;
};

struct AdapterAllocation {};
FORCEINLINE void* operator new[](size_t bytes, AdapterAllocation)
{
    return GetMemAlloc()->Alloc(bytes);
}

extern "C" __declspec(dllimport) unsigned GetAdaptersInfo(Adapter*, unsigned*);
extern "C" void HostError_140295820(const char*, ...);
extern "C" void Set_14047FA30(Text*, const char*, size_t);
extern "C" void Add_1402695E0(void*, Text*);
extern "C" void Grow_1401E1080(Flags*, int);

// @decomp va=0x1402673d0 symbol=BuildBindAddresses_1402673D0 status=cleaned name=BuildBindAddresses subsys=engine_core
extern "C" void BuildBindAddresses_1402673D0(void* self, void* addresses, Flags* flags)
{
    Adapter temp;
    unsigned& size = *reinterpret_cast<unsigned*>(&self);
    size = 0;
    if (GetAdaptersInfo(&temp, &size) != 111)
        return;
    Adapter* adapters = new (AdapterAllocation{}) Adapter[size];
    if (!adapters)
    {
        HostError_140295820("BuildBindAddresses:  Out of memory allocating %d bytes\n", size * sizeof(Adapter));
        return;
    }
    if (!GetAdaptersInfo(adapters, &size))
    {
        for (Adapter* a = adapters; a; a = a->next)
        {
            if (a->type == 24)
                continue;
            char* address = a->address;
            s64 j = 0;
            do
            {
                char c = a->address[j];
                ++j;
                if (c != "0.0.0.0"[j - 1])
                    goto add;
            } while (j != 8);
            continue;
        add:
            Text text;
            _mm_storeu_si128(reinterpret_cast<__m128i*>(&text), _mm_setzero_si128());
            _mm_storeu_si128(reinterpret_cast<__m128i*>(&text) + 1, _mm_castps_si128(_mm_setzero_ps()));
            Set_14047FA30(&text, address, address ? strlen(reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)address)))) + 1 : 0);
            Add_1402695E0(addresses, &text);
            if (text.grow >= 0 && text.data)
            {
                char* old = text.data;
                GetMemAlloc()->Free(old);
            }
            bool wifi = a->type == 71;
            int index = flags->count;
            Grow_1401E1080(flags, 1);
            flags->data[index] = wifi;
        }
    }
    GetMemAlloc()->Free(adapters);
}
