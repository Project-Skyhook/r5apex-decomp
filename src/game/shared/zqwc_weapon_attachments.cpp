// Shared weapons: resolves viewmodel and worldmodel attachment indices.
#include <emmintrin.h>
#include "tier0/platform.h"

namespace ClientWeaponAttachmentLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    int (*Index)(Models*, const char*);
    void* pad2;
    const char* (*Name)(Models*, int);
    void* gap[31];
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

extern "C" void* Model_LookupStudioHdr_Cl_140a39f00(int);
extern "C" int FindAttachment_1401D7070(Context*, const char*);

static FORCEINLINE int Lookup(const char* model, const char* attachment)
{
    if (!model || !*model)
        return -1;
    int index = g_models_14D413E20->methods->Index(g_models_14D413E20, model);
    void* header = Model_LookupStudioHdr_Cl_140a39f00(index);
    if (!header)
        return -1;
    Context context;
    Init_14033D8B0(&context, 0, header, g_cache_14D40B328);
    return FindAttachment_1401D7070(&context, attachment) + 1;
}
}
using namespace ClientWeaponAttachmentLookup;

// @decomp va=0x140a39f60 symbol=LookupViewAttachment_140A39F60 status=cleaned name=LookupViewAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupViewAttachment_140A39F60(byte* weapon, const char* attachment)
{
    int slot = *reinterpret_cast<int*>(weapon + 0x1434);
    const char* data = *reinterpret_cast<const char**>(weapon + 0x16b8);
    const char* model;
    if (slot < 0 || !*(model = data + 0x579d8 + 256LL * slot))
        model = data + 0x6e4 + *reinterpret_cast<u16*>(weapon + 0x2804);
    return Lookup(model, attachment);
}

// @decomp va=0x140a3a140 symbol=LookupWorldAttachment_140A3A140 status=cleaned name=LookupWorldAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupWorldAttachment_140A3A140(byte* weapon, const char* attachment)
{
    const char* data = *reinterpret_cast<const char**>(weapon + 0x16b8);
    int index = *reinterpret_cast<int*>(weapon + 0x1314);
    const char* model = index > 0 ? g_models_14D413E20->methods->Name(g_models_14D413E20, index)
                                 : data + 0x6e4 + *reinterpret_cast<u16*>(weapon + 0x2806);
    return Lookup(model, attachment);
}
