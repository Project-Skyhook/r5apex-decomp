// Source Engine vgui: vgui::ImageBorder::ApplySchemeSettings implementation.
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
    }* methods;
};

struct ImageBorder
{
    byte reserved[0x20];
    int backgroundType;
    int texture;
    bool tiled;
    char* image;
    bool paintFirst;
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


// @decomp va=0x14051af00 symbol=ImageBorder_ApplyScheme_14051AF00 status=cleaned name=ImageBorder::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImageBorder_ApplyScheme_14051AF00(ImageBorder* self, void*, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "tiled", false);
    self->tiled = (value ? ReadInt(value) : 0) != 0;
    const char* name = GetString_140474AE0(settings, "image", "");
    char* old = self->image;
    if (old)
    {
        Memory()->Free(old);
        self->image = nullptr;
        old = nullptr;
    }
    if (*name)
    {
        int size = static_cast<int>(strlen(name)) + 1;
        Memory()->Free(old);
        self->image = static_cast<char*>(Memory()->Alloc(size));
        Format_14047CBE0(self->image, size, "%s", name);
        g_Surface_14D410958->methods->SetTextureFile(g_Surface_14D410958, self->texture, self->image, 1, false);
    }
    value = FindKey_1404744E0(settings, "paintfirst", false);
    self->paintFirst = (value ? ReadInt(value) : 1) != 0;
}
