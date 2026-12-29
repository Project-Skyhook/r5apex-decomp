// @decomp-ltcg
// Source Engine vgui: vgui::ScalableImageBorder::ApplySchemeSettings implementation.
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

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}


struct Surface
{
    struct Methods
    {
        void* slots[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* unused[3];
        void (*GetTextureSize)(Surface*, int, int&, int&);
    }* methods;
};

struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Scheme
{
    struct Methods
    {
        void* slots[5];
        Color* (*GetColor)(Scheme*, Color*, const char*, Color);
    }* methods;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;

struct ScalableImageBorder
{
    byte reserved[0x20];
    int backgroundType;
    int sourceHeight, sourceWidth;
    int drawHeight, drawWidth;
    int texture;
    float u, v;
    char* image;
    bool paintFirst;
    Color color;
};

extern "C" Surface* g_Surface_14D410958;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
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


// @decomp va=0x140522750 symbol=ScalableImageBorder_ApplyScheme_140522750 status=matched name=ScalableImageBorder::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScalableImageBorder_ApplyScheme_140522750(ScalableImageBorder* self, Scheme* scheme, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_height", false);
    self->sourceHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_width", false);
    self->sourceWidth = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_height", false);
    self->drawHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_width", false);
    self->drawWidth = value ? ReadInt(value) : 0;
    self->drawHeight = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, self->drawHeight);
    self->drawWidth = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, self->drawWidth);
    const char* name = GetString_140474AE0(settings, "image", "");
    char* old = self->image;
    if (old)
    {
        Memory()->Free(old);
        self->image = nullptr;
        old = nullptr;
    }
    union { int width; Color color; };
    if (*name)
    {
        int size = static_cast<int>(strlen(name)) + 1;
        Memory()->Free(old);
        self->image = static_cast<char*>(Memory()->Alloc(size));
        Format_14047CBE0(self->image, size, "%s", name);
        g_Surface_14D410958->methods->SetTextureFile(g_Surface_14D410958, self->texture, self->image, 1, false);
        int height;
        g_Surface_14D410958->methods->GetTextureSize(g_Surface_14D410958, self->texture, width, height);
        self->u = width > 0 ? float(self->sourceWidth) / float(width) : 0.f;
        self->v = height > 0 ? float(self->sourceHeight) / float(height) : 0.f;
    }
    value = FindKey_1404744E0(settings, "paintfirst", false);
    self->paintFirst = (value ? ReadInt(value) : 1) != 0;
    const char* colorName = GetString_140474AE0(settings, "color", nullptr);
    if (colorName && *colorName)
    {
        color.r = 255; color.g = 255; color.b = 255; color.a = 255;
        self->color = *scheme->methods->GetColor(scheme, &color, colorName, color);
    }
    else
    {
        color.r = 255; color.g = 255; color.b = 255; color.a = 255;
        self->color = color;
    }
}
