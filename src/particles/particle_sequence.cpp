#include "tier0/platform.h"
#include <intrin.h>
namespace ParticleActivity
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct ModelInfo;
struct StudioHdr;
struct Cache;
struct ModelMethods
{
    void* reserved[0xf8/8];
    void* (*getStudioModel)(ModelInfo*, void*);
};
struct ModelInfo { ModelMethods* methods; };
struct CacheMethods
{
    void* reserved[0x160/8];
    void (*release)(Cache*, StudioHdr*);
};
struct Cache { CacheMethods* methods; };
struct StudioHdr
{
    byte pad[0x18];
    Storage storage;
    int count;
    int capacity;
    int initial;
    int padding;
    int* data;
    byte reserved[0x800];
    void* mapping;
    u64 spare;
    u64 key;
    byte fields[16];
    Cache* cache;
    void* model;
    u64 info;
    u16 index;
    u16 reserved2;
    int id;
};
static_assert(sizeof(StudioHdr) == 0x890, "StudioHdr size");

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" Cache* g_Cache_14D40B328;
extern "C" void InitStudioHdr_14033D8B0(StudioHdr*, int, void*, Cache*);
extern "C" int LookupSequence_14033DBC0(StudioHdr*, const char*);
extern "C" void ReleaseMapping_14033F180(int, u64);

// @decomp va=0x140bc0ff0 symbol=ParticleSequenceNumber_140BC0FF0 status=cleaned name=CParticleSystemQuery::LookupSequence subsys=particles
extern "C" DECOMP_NOINLINE int ParticleSequenceNumber_140BC0FF0(void*, void* model, const char* name)
{
    void* header = g_ModelInfo_14D4EC360->methods->getStudioModel(g_ModelInfo_14D4EC360, model);
    if (!header)
        return -1;
    alignas(16) StudioHdr studio;
    studio.storage.memory = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&studio.storage.capacity), _mm_setzero_si128());
    studio.count = 0;
    studio.initial = 0;
    studio.data = &studio.initial;
    studio.cache = nullptr;
    studio.model = nullptr;
    studio.info = 0;
    studio.index = 0xffff;
    studio.mapping = nullptr;
    InitStudioHdr_14033D8B0(&studio, 1, header, g_Cache_14D40B328);
    int result = LookupSequence_14033DBC0(&studio, name);
    ReleaseMapping_14033F180(studio.id, studio.key);
    studio.key = 0;
    if (studio.cache)
        studio.cache->methods->release(studio.cache, &studio);
    studio.count = 0;
    studio.storage.Purge();
    studio.storage.Purge();
    return result;
}

// @decomp va=0x140841670 symbol=ParticleSequenceNumber_140841670 status=cleaned name=C_ParticleSystemQuery::LookupSequence subsys=client_entities
extern "C" DECOMP_NOINLINE int ParticleSequenceNumber_140841670(void*, void* model, const char* name)
{
    void* header = g_ModelInfo_14D413E20->methods->getStudioModel(g_ModelInfo_14D413E20, model);
    if (!header)
        return -1;
    alignas(16) StudioHdr studio;
    studio.storage.memory = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&studio.storage.capacity), _mm_setzero_si128());
    studio.count = 0;
    studio.initial = 0;
    studio.data = &studio.initial;
    studio.cache = nullptr;
    studio.model = nullptr;
    studio.info = 0;
    studio.index = 0xffff;
    studio.mapping = nullptr;
    InitStudioHdr_14033D8B0(&studio, 0, header, g_Cache_14D40B328);
    int result = LookupSequence_14033DBC0(&studio, name);
    ReleaseMapping_14033F180(studio.id, studio.key);
    studio.key = 0;
    if (studio.cache)
        studio.cache->methods->release(studio.cache, &studio);
    studio.count = 0;
    studio.storage.Purge();
    studio.storage.Purge();
    return result;
}
}
