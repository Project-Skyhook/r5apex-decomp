// Client resolve sequence.
#include <emmintrin.h>
#include "tier0/platform.h"

namespace ClientModelLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    void* gap[34];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D413E20;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindSequence_14033DBC0(Context*, const char*);
extern "C" int FindActivity_1407BF4F0(Context*, const char*);
extern "C" int LookupSequence_14033DD20(Context*, const char*);
extern "C" int SelectSequence_140B405D0(int, int (*)(), Context*, int, bool, void*, int, int);
extern "C" int SequenceSeed_1405A9A30();
}
using namespace ClientModelLookup;

// @decomp va=0x1408e6210 symbol=ResolveSequence_1408E6210 status=cleaned name=ResolveSequence subsys=client_entities
extern "C" DECOMP_NOINLINE bool ResolveSequence_1408E6210(int index, const char* name, int* result)
{
    void* model = g_models_14D413E20->methods->Find(g_models_14D413E20, index);
    if (!model)
        return false;
    u16 handle = g_models_14D413E20->methods->GetHandle(g_models_14D413E20, model);
    Context ctx;
    ctx.header = nullptr;
    ctx.aux = nullptr;
    ctx.size = 0;
    ctx.block = nullptr;
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, &ctx);
    Init_14033D8B0(&ctx, 0, header, g_cache_14D40B328);
    if (Valid_14033D9C0(&ctx))
    {
        int seq = FindSequence_14033DBC0(&ctx, name);
        if (seq < 0)
        {
            int activity = FindActivity_1407BF4F0(&ctx, name);
            if (activity != -1)
                seq = SelectSequence_140B405D0(0, SequenceSeed_1405A9A30, &ctx, activity, false, nullptr, 0, -1);
            else
            {
                seq = LookupSequence_14033DD20(&ctx, name);
                if (seq < 0)
                    return false;
            }
        }
        if (seq != -1)
        {
            *result = seq;
            return true;
        }
    }
    return false;
}
