// vgui::TextImage destruction helper
#include "tier1/utl_buffer_purge.h"

using namespace BufferCleanup;

namespace TextImageCleanup
{
struct TextData
{
    Buffer memory;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        // The vector and the underlying memory each release their storage.
        Purge(memory);
        Purge(memory);
    }
};
struct TextImage
{
    const char* table;
    byte image[24];
    void* text;
    byte layout[48];
    TextData first, second, third;
};

extern const char vtable_14138F1E0[];
extern const char vtable_141379F00[];

}
using namespace TextImageCleanup;

// @decomp va=0x1404fec00 symbol=DestroyTextImage_1404FEC00 status=cleaned name=DestroyTextImage_1404FEC00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyTextImage_1404FEC00(TextImage* self)
{
    void* text = self->text;
    self->table = vtable_14138F1E0;
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->Free(text);
    self->third.Clear();
    self->second.Clear();
    self->first.Clear();
    self->table = vtable_141379F00;
}
