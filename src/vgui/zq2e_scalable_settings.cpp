#include <intrin.h>
// @decomp-ltcg
// Source Engine vgui: vgui::ScalableImagePanel::ApplySettings implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct Color
{
    byte r, g, b, a;
};
struct Scheme
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
        void* reserved[5];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};
struct ScalableImage
{
    struct Methods
    {
        void* slots[26];
        int (*GetScheme)(ScalableImage*);
        bool (*IsProportional)(ScalableImage*);
        void* pad[44];
        void (*Invalidate)(ScalableImage*, bool, bool);
        void* pad2[166];
        void (*SetImage)(ScalableImage*, const char*);
    }* methods;
    byte reserved[0x274];
    int srcHeight, srcWidth, drawHeight, drawWidth;
    byte pad[0x14];
    char* colorName;
    Color color;
};
extern "C" SchemeManager* g_Scheme_14D40B3A8;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void ApplyPanel_1404CA510(ScalableImage*, KeyValues*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x1404e2fc0 symbol=Scalable_ApplySettings_1404E2FC0 status=cleaned name=vgui::ScalableImagePanel::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Scalable_ApplySettings_1404E2FC0(ScalableImage* self, KeyValues* settings)
{
    ApplyPanel_1404CA510(self, settings);
    char* old = self->colorName;
    Memory()->Free(old);
    self->colorName = nullptr;
    const char* text = GetString_140474AE0(settings, "drawcolor", "");
    if (*text)
    {
        Color result;
        int r = 0, g = 0, b = 0, a = 255;
        int chars = static_cast<int>(strlen(text));
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        long long size = chars + 1LL;
        char* buffer = self->colorName = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        Strncpy_1411BD6D0(buffer, text, size);
        if (size > 0)
            buffer[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(size))) - 1] = 0;
        if (Scan_1401DBD60(text, "%d %d %d %d", &r, &g, &b, &a) >= 3)
        {
            result.r = byte(r);
            result.g = byte(g);
            result.b = byte(b);
            result.a = byte(a);
            self->color = result;
        }
        else
        {
            SchemeManager* manager = g_Scheme_14D40B3A8;
            auto* scheme = manager->methods->GetScheme(manager, self->methods->GetScheme(self));
            result.r = result.g = result.b = result.a = 0;
            self->color = scheme->GetColor(text, result);
        }
    }
    auto* value = FindKey_1404744E0(settings, "src_corner_height", false);
    self->srcHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_width", false);
    self->srcWidth = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_height", false);
    self->drawHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_width", false);
    self->drawWidth = value ? ReadInt(value) : 0;
    if (self->methods->IsProportional(self))
    {
        SchemeManager* manager = g_Scheme_14D40B3A8;
        self->drawHeight = manager->methods->Scale(manager, self->methods->GetScheme(self), self->drawHeight);
        manager = g_Scheme_14D40B3A8;
        self->drawWidth = manager->methods->Scale(manager, self->methods->GetScheme(self), self->drawWidth);
    }
    const char* image = GetString_140474AE0(settings, "image", "");
    self->methods->SetImage(self, image);
    self->methods->Invalidate(self, false, false);
}
