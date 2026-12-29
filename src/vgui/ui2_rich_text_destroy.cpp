// Source Engine vgui: DestroyRichText implementation.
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

struct ScrollBar
{
    struct Methods
    {
        void* reserved[37];
        void (*Delete)(ScrollBar*, unsigned);
    }* methods;
};

struct RichText
{
    void** methods;
    byte panel[0x288];
    Vector text;
    Vector lineBreaks;
    Vector formats;
    byte settings[0x68];
    Vector links;
    byte state[0x18];
    ScrollBar* scrollbar;
    void* scratch;
};

extern "C" void* g_RichTextMethods_141387828[];
extern "C" void DestroyPanel_1404C3050(void*);
}

// @decomp va=0x1404da920 symbol=DestroyRichText_1404DA920 status=cleaned name=DestroyRichText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyRichText_1404DA920(RichText* self)
{
    void* scratch = self->scratch;
    self->methods = g_RichTextMethods_141387828;
    auto* allocator = BufferCleanup::g_pMemAlloc;
    if (!allocator)
    {
        allocator = BufferCleanup::CreateGlobalMemAlloc();
        BufferCleanup::g_pMemAlloc = allocator;
    }
    allocator->Free(scratch);
    if (self->scrollbar)
        self->scrollbar->methods->Delete(self->scrollbar, 1);

    self->links.Destroy();
    self->formats.Destroy();
    self->lineBreaks.Destroy();
    self->text.Destroy();
    DestroyPanel_1404C3050(self);
}
