#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Map
{
    bool (*compare)(const void*, const void*);
    void* nodes;
    int storage[4];
    int indices[4];
    void* elements;
};

struct Pool
{
    int blockSize;
    int blocksPerBlob;
    int growth;
    int allocated;
    int peak;
    u16 alignment;
    u16 blobCount;
    const char* owner;
    void* freeList;
    void* blobs;
};

struct alignas(16) Manager { Map map; Pool pool; };
static_assert(sizeof(Map) == 0x38, "key binding map size");
extern "C" Manager g_Manager_16A28BDC0;
extern "C" bool CompareMaps_1401B3420(const void*, const void*);
extern "C" void AddBlob_1404795B0(Pool*);
extern "C" void TreeFreeValues_1404D4B80(Map*);
}

// @decomp va=0x1404d4350 symbol=InitManager_1404D4350 status=cleaned name=CPanelKeyBindingMapDictionary::CPanelKeyBindingMapDictionary subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Map* InitManager_1404D4350()
{
    Map& map = g_Manager_16A28BDC0.map;
    Pool& pool = g_Manager_16A28BDC0.pool;
    _mm_store_si128(reinterpret_cast<__m128i*>(map.storage), _mm_setzero_si128());
    _mm_store_si128(reinterpret_cast<__m128i*>(map.indices), _mm_setr_epi32(-1, 0, -1, -1));
    map.compare = CompareMaps_1401B3420;
    map.nodes = nullptr;
    map.elements = nullptr;
    pool.allocated = 0;
    pool.peak = 0;
    pool.freeList = nullptr;
    pool.blobs = nullptr;
    pool.owner = "::m_PanelKeyBindingMapPool";
    pool.alignment = 8;
    pool.blobCount = 0;
    pool.blockSize = 120;
    pool.blocksPerBlob = 32;
    pool.growth = 1;
    AddBlob_1404795B0(&pool);
    TreeFreeValues_1404D4B80(&map);
    return &map;
}
