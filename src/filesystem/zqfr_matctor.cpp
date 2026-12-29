// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <cstring>

namespace
{
struct FreeBlock
{
    FreeBlock* next;
    void* state;
};

struct Pool
{
    int blockSize;
    int blocksPerBlob;
    int growMode;
    int allocated;
    int peak;
    u16 alignment;
    u16 blobs;
    u64 reserved;
    FreeBlock* freeList;
};

extern "C" Pool g_StatePool_14187AB60;
extern "C" void GrowPool_1404795B0(Pool*);
struct Material
{
    void* vtable;
    void* shader;
    void* vars;
    int numVars;
    u16 name, pad;
    int group;
    u16 unused, flags;
    volatile long refs, enumeration;
    int version, alignment;
    struct
    {
        byte data[26];
        bool procedural;
        byte pad[5];
    } params;
    void* texture;
    void* resources;
    struct
    {
        int id;
        byte pad[12];
        void* owned;
        byte rest[104];
    } info;
    FreeBlock* state;
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    int reserved;
    void* entries;
    float color[3];
    int mode;
    byte tail[16];
    void* config;
};
static_assert(sizeof(Material) == 0x140, "Material size");
extern "C" byte g_MaterialVtable_1413585D8[];
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void CleanPath_14047D030(const char*, char*, size_t);
extern "C" void SetSymbol_14047FE40(u16*, const char*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE FreeBlock* Allocate()
{
    Pool& pool = g_StatePool_14187AB60;
    if (pool.blockSize < sizeof(FreeBlock))
        return nullptr;

    FreeBlock* block = pool.freeList;
    if (!block)
    {
        if (!pool.growMode && pool.blobs > 0)
            return nullptr;
        GrowPool_1404795B0(&pool);
        block = pool.freeList;
        if (!block)
            return nullptr;
    }

    ++pool.allocated;
    if (pool.peak <= pool.allocated)
        pool.peak = pool.allocated;
    pool.freeList = block->next;
    return block;
}
}

// @decomp va=0x1403ab5a0 symbol=ConstructMaterial_1403AB5A0 status=cleaned name=ConstructMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* ConstructMaterial_1403AB5A0(void* storage, const char* name, bool procedural, int group, void* data)
{
    auto* self = static_cast<Material*>(storage);
    volatile Material* init = self;
    init->vtable = g_MaterialVtable_1413585D8;
    init->name = 0xffff;
    init->refs = 0;
    init->enumeration = 0;
    init->allocation = nullptr;
    init->capacity = 0;
    init->growth = 0;
    init->count = 0;
    init->color[0] = 0.2f;
    init->color[1] = 0.2f;
    init->color[2] = 0.2f;

    size_t length = std::strlen(name);
    auto* path = static_cast<char*>(_alloca((length + 16) & ~size_t(15)));
    CleanPath_14047D030(name, path, length + 1);
    NormalizeCase_1411C1878(path);
    SetSymbol_14047FE40(&self->name, path);
    self->flags = 0;
    self->vars = nullptr;
    self->version = 0;
    std::memset(&self->params, 0, sizeof(self->params));
    self->params.procedural = procedural;
    _InterlockedExchange(&self->refs, 0);
    (void)self->refs;
    _InterlockedExchange(&self->enumeration, 0);
    (void)self->enumeration;
    self->entries = nullptr;
    self->numVars = 0;
    self->texture = nullptr;
    self->shader = nullptr;
    self->group = group;
    self->config = data;
    if (data)
        self->flags |= 0x40;
    if (path[0] == '/' && path[1] == '/' && path[2] != '/')
        self->flags |= 0x80;
    self->resources = nullptr;
    Clear_14119FFD0(&self->info, 0, sizeof(self->info));
    self->info.owned = nullptr;
    self->info.id = -1;
    // The original constructor assumes the state pool can satisfy this request.
    FreeBlock* state = Allocate();
    std::memset(state, 0, sizeof(FreeBlock));
    self->state = state;
    self->mode = 0;
    return self;
}
