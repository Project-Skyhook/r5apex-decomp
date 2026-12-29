// Engine core: queries and caches CPU descriptor information via CPUID.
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
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CpuInfo
{
    byte pad[0x58];
    byte* descriptors;
};

static FORCEINLINE void Scan(byte* found, int value)
{
    if (value >= 0)
    {
        u64 word = u64(unsigned(value));
        u64 bit = 0;
        for (byte i = 0; i < 4; ++i, bit += 8)
        {
            found[byte(word >> bit)] = 1;
        }
    }
}

// @decomp va=0x140466790 symbol=CacheDescriptors_140466790 status=cleaned name=CacheDescriptors subsys=engine_core
extern "C" void CacheDescriptors_140466790(CpuInfo* cpu, byte times)
{
    byte found[256];
    for (int i = 0; i < 32; ++i)
        reinterpret_cast<u64*>(found)[i] = 0;
    for (int i = 0; i < times; ++i)
    {
        int regs[4];
        __cpuid(regs, 2);
        if (!i)
            *reinterpret_cast<byte*>(regs) = 0;
        Scan(found, regs[0]);
        Scan(found, regs[1]);
        Scan(found, regs[2]);
        Scan(found, regs[3]);
    }
    int count = 0;
    for (int i = 0; i < 256; ++i)
        if (found[i])
            ++count;
    cpu->descriptors = static_cast<byte*>(GetMemAlloc()->Alloc(count));
    int out = 0;
    for (int i = 1; i < 256; ++i)
        if (found[i])
            cpu->descriptors[out++] = byte(i);
    cpu->descriptors[out] = 0;
}
