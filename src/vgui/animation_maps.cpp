// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <cstdlib>
#include <intrin.h>
namespace
{
struct Pool
{
    s32 blockSize;
    s32 blocksPerBlob;
    s32 growth;
    s32 allocated;
    s32 peak;
    u16 alignment;
    u16 blobCount;
    const char* owner;
    void* freeList;
    void* blobs;
};
struct AnimationMaps
{
    Pool pool;
    bool (*compare)(const void*, const void*);
    void* nodes;
    __m128i storage;
    __m128i indices;
    void* elements;
};
extern "C" AnimationMaps g_AnimationMaps_142865750;
extern "C" void AddBlob_1404795B0(Pool*);
extern "C" bool CompareMaps_1401B3420(const void*, const void*);
extern "C" void DestroyAnimationMaps_14121B260();
}

// @decomp va=0x140489e10 symbol=GetAnimations_140489E10 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnimationMaps* GetAnimations_140489E10()
{
    struct Registration
    {
        Registration()
        {
            auto* maps = &g_AnimationMaps_142865750;
            AddBlob_1404795B0(&maps->pool);
            maps->nodes = nullptr;
            maps->elements = nullptr;
            maps->compare = CompareMaps_1401B3420;
            maps->storage = _mm_setzero_si128();
            maps->indices = _mm_setr_epi32(-1, 0, -1, -1);
            std::atexit(DestroyAnimationMaps_14121B260);
        }
    };
    static Registration registration;
    return &g_AnimationMaps_142865750;
}
