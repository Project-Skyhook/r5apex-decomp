// Source Engine vphysics: CreateTexture implementation.
#include <new>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Array
{
    void* base;
    u64 capacity, grow;
    int count;
    FORCEINLINE void Init() { base = nullptr; capacity = 0; grow = 0; count = 0; }
};
struct Texture
{
    struct Methods
    {
        void* slots[58];
        void (*Reset)(Texture*, bool);
    }* methods;
    int major, minor, width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3], scale;
    int start, lowResSize, lowResFormat, lowWidth, lowHeight;
    byte* lowRes;
    Array original;
    float alpha, coverage;
    u32 status;
    Array entries, resources, auxiliary;
    FORCEINLINE Texture();
    struct Options { int size; byte data[32]; } options;
};
extern "C" Texture::Methods g_TextureMethods_1413AA468;
static_assert(sizeof(Texture) == 0x128, "Texture layout");

FORCEINLINE Texture::Texture()
{
    this->methods = &g_TextureMethods_1413AA468;
    original.Init();
    this->status &= ~3u;
    entries.Init();
    resources.Init();
    auxiliary.Init();
    this->image = nullptr;
    this->allocated = this->flags = 0;
    this->lowRes = nullptr;
    this->major = this->minor = 0;
    this->width = this->height = 0;
    this->depth = 1;
    this->format = -1;
    this->frames = this->faces = this->mips = 0;
    this->scale = 1.0f;
    this->start = 0;
    this->coverage = this->alpha = -1.0f;
    this->reflectivity[2] = this->reflectivity[1] = this->reflectivity[0] = 1.0f;
    this->methods->Reset(this, true);
    this->image = nullptr;
    this->allocated = this->flags = 0;
    this->lowResFormat = -1;
    this->lowWidth = this->lowHeight = 0;
    if (this->lowRes)
    {
        byte* data = this->lowRes;
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        this->lowRes = nullptr;
    }
    this->lowResSize = 0;
    memset(&this->options, 0, sizeof(this->options));
    this->options.size = sizeof(this->options);
}
}

// @decomp va=0x1405a0d00 symbol=CreateTexture_1405A0D00 status=cleaned name=CreateTexture subsys=physics
extern "C" DECOMP_NOINLINE Texture* CreateTexture_1405A0D00()
{
    Memory();
    Texture* t = static_cast<Texture*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Texture)));
    return t ? new (t) Texture : nullptr;
}
