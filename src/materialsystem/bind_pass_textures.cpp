#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct TextureEntry
{
    byte pad00[0x18];
    void* view;
    byte pad20[0x30];
    u16 layer;
    byte pad52[6];
};

static_assert(sizeof(TextureEntry) == 0x58, "Texture entry stride");

struct Pass
{
    byte reserved[16];
    void* buffer;
};

struct Context
{
    using Bind = void (*)(Context*, int, u32, void**);
    Bind* methods;
};

extern "C" Context* g_Context_14D3F7F10;
extern "C" s16 g_DefaultTexture_141322DF8;
extern "C" s16 g_TextureBase_141322F68;
extern "C" TextureEntry** g_TexturePages_167200588;
extern "C" u32 g_TextureCache_14D403210[2];

static FORCEINLINE TextureEntry* Lookup(s16 handle)
{
    const u64 relative = static_cast<u32>(handle - g_TextureBase_141322F68);
    return &g_TexturePages_167200588[relative >> 7][relative & 127];
}
}

// @decomp va=0x14041f460 symbol=Render_BindPassTextures_14041F460 status=cleaned name=Render_BindPassTextures subsys=rendering
extern "C" DECOMP_NOINLINE void Render_BindPassTextures_14041F460(Pass* pass, bool bindTextures)
{
    if (bindTextures)
    {
        s16 handle = static_cast<s16>(g_DefaultTexture_141322DF8 + 33);
        g_Context_14D3F7F10->methods[25](g_Context_14D3F7F10, 0, 1, &Lookup(handle)->view);
        auto* context = g_Context_14D3F7F10;
        context->methods[31](context, 0, 1, &Lookup(handle)->view);
        const u64 index = static_cast<u32>(handle - g_TextureBase_141322F68);
        const u64 offset = (index & 127) * sizeof(TextureEntry);
        const u32 viewOffset = static_cast<u32>(offset + offsetof(TextureEntry, view));
        auto* page = g_TexturePages_167200588[index >> 7];
        auto* base = reinterpret_cast<byte*>(page);
        auto* entry = reinterpret_cast<TextureEntry*>(base + offset);
        auto* ptr = reinterpret_cast<void**>(viewOffset + base);
        void** first = entry->layer ? static_cast<void**>(*ptr) : ptr;
        void* view = *first;
        g_Context_14D3F7F10->methods[8](g_Context_14D3F7F10, 0, 1, &view);
        g_TextureCache_14D403210[0] = g_TextureCache_14D403210[1] = 0;
    }
    g_Context_14D3F7F10->methods[16](g_Context_14D3F7F10, 0, 1, &pass->buffer);
    g_Context_14D3F7F10->methods[7](g_Context_14D3F7F10, 0, 1, &pass->buffer);
    g_Context_14D3F7F10->methods[22](g_Context_14D3F7F10, 0, 1, &pass->buffer);
}
