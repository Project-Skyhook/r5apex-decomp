// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerAttachmentLookup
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
    void* (*GetHeader)(Cache*, u16, int);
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
extern "C" Models* g_models_14D4EC360;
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
using namespace ServerAttachmentLookup;


// @decomp va=0x140c76330 symbol=ResolveServerAttachment_140C76330 status=cleaned name=ResolveServerAttachment subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ResolveServerAttachment_140C76330(int index, const char* name, int* result)
{
    void* model = g_models_14D4EC360->methods->Find(g_models_14D4EC360, index);
    if (!model)
        return false;

    u16 handle = g_models_14D4EC360->methods->GetHandle(g_models_14D4EC360, model);
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, 0);
    Context context;
    Init_14033D8B0(&context, 1, header, g_cache_14D40B328);
    int resultIndex = -1;
    if (Valid_14033D9C0(&context))
    {
        volatile Header* record = context.header;
        int i = 0;
        const int count = record->attachmentCount;
        _ReadWriteBarrier();
        if (count > 0)
        {
            const auto* attachment = reinterpret_cast<const Attachment*>(
                reinterpret_cast<const byte*>(const_cast<Header*>(record)) + record->attachmentOffset);
            do
            {
                const auto* attachmentName = reinterpret_cast<const char*>(attachment) + attachment->name;
                if (!Compare_140466D30(name, attachmentName))
                {
                    resultIndex = i;
                    break;
                }
                ++i;
                ++attachment;
            } while (i < count);
        }
    }
    if (resultIndex < 0)
        return false;
    *result = resultIndex + 1;
    return true;
}
