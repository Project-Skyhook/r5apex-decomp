#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"

namespace
{
struct Font
{
    struct Methods
    {
        void (*Destroy)(Font*, int);
        bool (*Create)(Font*, const char*, int, int, int, int, int);
        void* pad10[1];
        bool (*IsEqual)(Font*, const char*, int, int, int, int, int);
        void* pad20[7];
        int (*GetFlags)(Font*);
        bool (*InitBitmap)(Font*, const char*, float, float, int);
        bool (*IsBitmapEqual)(Font*, const char*, float, float, int);
    }* methods;
};

struct BitmapFont : Font
{
    byte baseData[0xc48];
    int index;
    float scaleX;
    float scaleY;
};
static_assert(sizeof(BitmapFont) == 0xc60, "Bitmap font size");

extern "C" Font::Methods g_BitmapFont_141399898;

struct FontManager
{
    byte reserved[0x20];
    CUtlVector<Font*> fonts;
};

extern "C" int AppendGlyphSlot_140533710(void* vector);
extern "C" Font* Construct_140534640(void*);
extern "C" void* Move_14119E100(void*, const void*, size_t);

static FORCEINLINE IMemAlloc* FontAllocator()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

static inline Font** At(CUtlVector<Font*>& fonts, int index)
{
    return reinterpret_cast<Font**>(reinterpret_cast<byte*>(fonts.Base()) + size_t(index) * sizeof(Font*));
}

static FORCEINLINE void RemoveSlot(CUtlVector<Font*>& fonts, int index)
{
    s64 count = fonts.Count() - index - 1;
    if (count > 0)
        Move_14119E100(&fonts[index], &fonts[index + 1], size_t(count) * sizeof(Font*));
    --fonts.m_Size;
}

static FORCEINLINE Font* FindBitmap(FontManager* self, const char* name, float sx, float sy, int flags)
{
    for (int i = 0; i < self->fonts.Count(); ++i)
    {
        Font* font = PointerOps::ThroughCarry(self->fonts[i]);
        if ((font->methods->GetFlags(font) & 0x800) && font->methods->IsBitmapEqual(font, name, sx, sy, flags))
            return font;
    }

    return nullptr;
}
}

// @decomp va=0x140532d00 symbol=GetBitmapFont_140532D00 status=cleaned name=FontManager::GetBitmapFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Font* GetBitmapFont_140532D00(FontManager* self, const char* name, float sx, float sy, int flags)
{
    self = PointerOps::ThroughCarry(self);

    if (auto existing = FindBitmap(self, name, sx, sy, flags))
        return existing;

    int index = AppendGlyphSlot_140533710(&self->fonts);
    // Font creation requires a successful allocation.
    auto font = static_cast<BitmapFont*>(FontAllocator()->AllocImpl(sizeof(BitmapFont)));
    if (font)
    {
        Construct_140534640(font);
        font->methods = &g_BitmapFont_141399898;
        font->scaleX = 1.0f;
        font->scaleY = 1.0f;
        font->index = -1;
    }

    else
    {
        font = nullptr;
    }

    flags = static_cast<int>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(flags))));
    if (font->methods->InitBitmap(font, name, sx, sy, flags))
    {
        PointerOps::ThroughSimd(self->fonts.Base())[index] = font;
        return font;
    }
    font->methods->Destroy(font, 1);
    RemoveSlot(self->fonts, index);
    return nullptr;
}

// @decomp va=0x140532b60 symbol=GetFont_140532B60 status=cleaned name=FontManager::GetFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Font* GetFont_140532B60(FontManager* self, const char* name, int tall, int weight, int blur, int scanlines, int flags)
{
    for (int i = 0; i < self->fonts.Count(); ++i)
    {
        Font* font = self->fonts[i];
        if (font->methods->IsEqual(font, name, tall, weight, blur, scanlines, flags))
        {
            if (self->fonts[i])
                return self->fonts[i];
            break;
        }
    }

    int index = AppendGlyphSlot_140533710(&self->fonts);
    void* memory = FontAllocator()->AllocImpl(0xc50);
    self->fonts[index] = memory ? Construct_140534640(memory) : nullptr;
    Font* font = *At(self->fonts, index);
    if (font->methods->Create(font, name, tall, weight, blur, scanlines, flags))
        return *PointerOps::ThroughSimd(At(self->fonts, index));

    font = *At(self->fonts, index);
    if (font)
        font->methods->Destroy(font, 1);
    RemoveSlot(self->fonts, index);
    return nullptr;
}
