// Source Engine vgui: DestroyVectorPair and ClearGlyphBuffers helpers.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct VectorPair
{
    void* owner;
    Vector first;
    Vector second;
};

struct GlyphBuffer
{
    Vector glyphs;
    byte reserved[0x10];
};

struct GlyphBuffers
{
    GlyphBuffer* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
}

// @decomp va=0x140527ae0 symbol=DestroyVectorPair_140527AE0 status=cleaned name=DestroyVectorPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyVectorPair_140527AE0(VectorPair* pair)
{
    pair->second.Destroy();
    pair->first.Destroy();
}

// @decomp va=0x140533600 symbol=ClearGlyphBuffers_140533600 status=cleaned name=ClearGlyphBuffers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearGlyphBuffers_140533600(GlyphBuffers* buffers)
{
    for (int index = buffers->count - 1; index >= 0; --index)
        buffers->entries[index].glyphs.Destroy();
    buffers->count = 0;
}
