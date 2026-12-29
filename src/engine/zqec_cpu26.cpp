// Engine core: detects CPU vendor string (Intel/AMD) and populates processor feature flags.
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

struct CpuString
{
    union { char local[16]; char* data; };
    size_t length;
    size_t capacity;
    FORCEINLINE void Init()
    {
        length = 0;
        capacity = 15;
        local[0] = 0;
    }
};

struct CpuInfo
{
    CpuString vendor;
    int type;
    CpuString brand;
    int signature, features, flags;
    byte* descriptors;
};

struct CpuAllocation {};
FORCEINLINE void* operator new[](size_t bytes, CpuAllocation)
{
    return GetMemAlloc()->Alloc(bytes);
}

extern "C" void Assign_1401E1300(CpuString*, const char*, size_t);
extern "C" __declspec(noalias) int Compare_1411C3A50(const char*, const char*);
extern "C" void CacheDescriptors_140466790(CpuInfo*, byte);

static FORCEINLINE unsigned ExtendedMax()
{
    int ext[4];
    __cpuid(ext, 0x80000000u);
    return ext[0];
}

// @decomp va=0x140466500 symbol=InitCpuInfo_140466500 status=cleaned name=InitCpuInfo subsys=engine_core
extern "C" CpuInfo* InitCpuInfo_140466500(CpuInfo* cpu)
{
    cpu->vendor.Init();
    cpu->brand.Init();
    cpu->descriptors = nullptr;

    unsigned last;
    {
        struct { int regs[4]; char end; } value;
        int* info = value.regs;
        value.end = 0;
        __cpuid(info, 0);
        last = info[0];
        char* vendor = reinterpret_cast<char*>(info + 1);
        Assign_1401E1300(&cpu->vendor, vendor, strlen(vendor));
    }

    int* data = new (CpuAllocation{}) int[4 * last];
    for (unsigned leaf = 1; leaf <= last; ++leaf)
        __cpuid(data + 4 * (leaf - 1), leaf);
    if (last >= 1)
    {
        cpu->signature = data[0];
        cpu->features = data[1];
        cpu->flags = data[3];
    }
    if (last >= 2)
        CacheDescriptors_140466790(cpu, byte(data[4]));
    GetMemAlloc()->Free(data);

    last = ExtendedMax();
    if (int(last) < 0)
    {
        data = new (CpuAllocation{}) int[4 * (last - 0x80000000u)];
        for (unsigned leaf = 0x80000001u; leaf <= last; ++leaf)
            __cpuid(data + 4 * (leaf - 0x80000001u), leaf);
        if (last >= 0x80000002u)
        {
            const char* brand = reinterpret_cast<const char*>(data + 4);
            Assign_1401E1300(&cpu->brand, brand, strlen(brand));
        }
        GetMemAlloc()->Free(data);
    }

    size_t capacity = cpu->vendor.capacity;
    if (!Compare_1411C3A50(capacity < 16 ? cpu->vendor.local : cpu->vendor.data, "GenuineIntel"))
        cpu->type = 0;
    else if (!Compare_1411C3A50(capacity < 16 ? cpu->vendor.local : cpu->vendor.data, "AuthenticAMD"))
        cpu->type = 1;
    else
        cpu->type = 2;
    return cpu;
}
