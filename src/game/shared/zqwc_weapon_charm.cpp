// @decomp-ltcg
// Validates a charm model asset and viewmodel attachment before applying a weapon charm.
#include <emmintrin.h>
#include "tier0/platform.h"

namespace WeaponCharm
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
    void* gap[26];
    void* (*Studio)(Models*, void*);
    void* gap3[4];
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
            ((CacheMethods*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)cache->methods)))->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindAttachment_1401D7070(Context*, const char*);


extern "C" const char* WeaponName_140B61E30(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);

static DECOMP_NOINLINE const char* ViewName_141013A20(byte* self)
{
    int index = *reinterpret_cast<int*>(self + 0x1324);
    const char* info = *reinterpret_cast<const char**>(self + 0x15a8);
    if (index >= 0)
    {
        const char* name = info + ((s64)index << 8) + 0x570a4;
        if (*name)
            return name;
    }
    return info + *reinterpret_cast<u16*>(self + 0x2774) + 0x6f8;
}

static FORCEINLINE void Set(byte* self, int offset, int value)
{
    int& old = *reinterpret_cast<int*>(self + offset);
    if (old != value)
    {
        using Change = void (*)(void*, void*);
        auto* field = reinterpret_cast<Change**>(self + 0x1258);
        (*field)[0](field, &old);
        old = value;
    }
}

// @decomp va=0x141002560 symbol=SetWeaponCharm_141002560 status=cleaned name=SetWeaponCharm subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponCharm_141002560(byte* self, const char* model, const char* attachment)
{
    if (!model || !*model)
    {
        Warning_1408DDB70("\nInvalid model asset. Trying to set weapon charm for weapon %s\n", WeaponName_140B61E30(self));
        return;
    }
    int index = g_models_14D4EC360->methods->Index(g_models_14D4EC360, model);
    if (index < 0)
    {
        Warning_1408DDB70("\nCould not find model index for weapon charm model %s. Model should be precached.\n", model);
        return;
    }
    int view = g_models_14D4EC360->methods->Index(g_models_14D4EC360, ViewName_141013A20(self));
    if (view < 0)
    {
        Warning_1408DDB70("\nCould not find viewmodel index for weapon %s; trying to set weapon charm %s. Model should be precached.\n", WeaponName_140B61E30(self), model);
        return;
    }
    int slot = 0;
    bool found = false;
    void* asset = g_models_14D4EC360->methods->Find(g_models_14D4EC360, view);
    if (asset)
    {
        Cache* cache = g_cache_14D40B328;
        void* header = g_models_14D4EC360->methods->Studio(g_models_14D4EC360, asset);
        Context context;
        Init_14033D8B0(&context, 1, header, cache);
        if (context.header)
        {
            slot = FindAttachment_1401D7070(&context, attachment) + 1;
            found = true;
        }
    }
    if (!found)
    {
        Warning_1408DDB70("\nCould not find viewmodel for weapon. Setting weapon charm for %s\n", WeaponName_140B61E30(self));
        return;
    }
    if (slot <= 0)
    {
        Warning_1408DDB70("\nCould not find attachment %s for weapon %s.\n", attachment, WeaponName_140B61E30(self));
        return;
    }
    Set(self, 0x1328, index);
    Set(self, 0x132c, slot);
}
}


