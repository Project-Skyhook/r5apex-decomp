// Engine core: initializes fixed-size engine memory pools from configured limits.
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

struct Setting
{
    byte pad[0x6c];
    unsigned value;
};

struct Pool
{
    unsigned first, last, stride, count;
    byte* base;
    unsigned used, reserved, mask, capacity;
};

extern "C" Pool g_Pool_1662EC5B8;
extern "C" byte* g_Buffer_1660AD138;
extern "C" Setting* g_Limit_1417309E8;
extern "C" Pool g_Pool_1662EC658;
extern "C" byte* g_Buffer_1662EC688;
extern "C" Setting* g_Limit_141732968;
extern "C" Pool g_Pool_1662EC628;
extern "C" byte* g_Buffer_1662E25A8;
extern "C" Setting* g_Limit_141731DA8;
extern "C" Pool g_Pool_1662EC5F8;
extern "C" byte* g_Buffer_1662E25A0;
extern "C" Setting* g_Limit_141730788;
extern "C" Pool g_Pool_1666EC690;
extern "C" byte* g_Buffer_14B37BCA0;
extern "C" Setting* g_Limit_141732238;
extern "C" byte g_State_15FA87840[0xBD01F8];

template<unsigned Size>
static FORCEINLINE void InitPool(Pool& pool, byte*& buffer, Setting*& setting)
{
    if (buffer)
        GetMemAlloc()->Free(buffer);
    pool.capacity = setting->value * 3;
    size_t bytes = size_t(pool.capacity) * Size;
    buffer = static_cast<byte*>(GetMemAlloc()->Alloc(bytes));
    byte* p = buffer;
    unsigned count = pool.capacity;
    unsigned last = count - 1;
    unsigned long bit;
    unsigned bits = _BitScanReverse(&bit, last) ? bit + 1 : 0;
    pool.first = 0;
    pool.last = last;
    pool.mask = (1u << (bits + 1)) - 1;
    pool.stride = Size;
    pool.count = count;
    pool.base = p;
    pool.used = 0;
    for (unsigned i = 0; i < last; ++i)
    {
        *reinterpret_cast<unsigned*>(p) = i + 1;
        p += Size;
    }
    *reinterpret_cast<unsigned*>(p) = count;
}

// @decomp va=0x140202960 symbol=InitPools_140202960 status=cleaned name=InitPools subsys=engine_core
extern "C" void InitPools_140202960()
{
    InitPool<0x1A0>(g_Pool_1662EC5B8, g_Buffer_1660AD138, g_Limit_1417309E8);
    InitPool<0x98>(g_Pool_1662EC658, g_Buffer_1662EC688, g_Limit_141732968);
    InitPool<0x14>(g_Pool_1662EC628, g_Buffer_1662E25A8, g_Limit_141731DA8);
    InitPool<0x28>(g_Pool_1662EC5F8, g_Buffer_1662E25A0, g_Limit_141730788);
    InitPool<0xCC>(g_Pool_1666EC690, g_Buffer_14B37BCA0, g_Limit_141732238);
    memset(g_State_15FA87840, 0, sizeof(g_State_15FA87840));
}
