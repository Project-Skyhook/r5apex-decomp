#include <intrin.h>
// Source Engine vgui: vgui::RichTextCommon::ApplySettings implementation.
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



struct FileSystem
{
    void* reserved;
    struct Methods
    {
        size_t (*Read)(Methods**, void*, size_t, void*);
        void* write;
        void* (*Open)(Methods**, const char*, const char*, const char*, int);
        void (*Close)(Methods**, void*);
        void* unused[3];
        size_t (*Size)(Methods**, void*);
    }* methods;
};
struct RichText
{
    struct Methods
    {
        void* slots[240];
        void (*SetText)(RichText*, const char*);
        void* pad[3];
        void (*SetFont)(RichText*, const char*);
        void* pad2[2];
        void (*SetFontHeight)(RichText*, int);
        void* pad3;
        void (*SetDrawTextRui)(RichText*, const char*);
        void* pad4[16];
        void (*SetScrollbar)(RichText*, bool);
        void (*SetMaxChars)(RichText*, int);
    }* methods;
    byte reserved[0x100];
    byte flags;
    byte reserved2[0x28f];
    char* text;
};
extern "C" FileSystem* g_Files_14D40B390;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void ApplyPanel_1404CA510(RichText*, KeyValues*);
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



// @decomp va=0x1404df1e0 symbol=RichText_ApplySettings_1404DF1E0 status=cleaned name=vgui::RichTextCommon::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_ApplySettings_1404DF1E0(RichText* self, KeyValues* settings)
{
    ApplyPanel_1404CA510(self, settings);
    auto value = FindKey_1404744E0(settings, "maxchars", false);
    self->methods->SetMaxChars(self, value ? ReadInt(value) : -1);
    value = FindKey_1404744E0(settings, "scrollbar", false);
    self->methods->SetScrollbar(self, (value ? ReadInt(value) : 1) != 0);
    if (*GetString_140474AE0(settings, "consoleStyle", ""))
        self->flags |= 8;
    const char* text = GetString_140474AE0(settings, "text", "");
    if (*text)
    {
        char* old = self->text;
        Memory()->Free(old);
        int chars = static_cast<int>(strlen(text));
        if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        long long size = chars + 1LL;
        char* buffer = self->text = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        Strncpy_1411BD6D0(buffer, text, size);
        if (size > 0)
            buffer[_mm_cvtsi128_si64(_mm_cvtsi64_si128(size)) - 1] = 0;
        self->methods->SetText(self, text);
    }
    else if (auto path = GetString_140474AE0(settings, "textfile", nullptr))
    {
        void* file = g_Files_14D40B390->methods->Open(&g_Files_14D40B390->methods, path, "rt", nullptr, 0);
        if (!file)
            return;
        // Text files must be nonempty. The last byte is overwritten with a terminator.
        size_t length = g_Files_14D40B390->methods->Size(&g_Files_14D40B390->methods, file);
        char* old = self->text;
        Memory()->Free(old);
        self->text = static_cast<char*>(Memory()->Alloc(length + 1));
        g_Files_14D40B390->methods->Read(&g_Files_14D40B390->methods, self->text, length, file);
        reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->text))))[length - 1] = 0;
        self->methods->SetText(self, self->text);
        g_Files_14D40B390->methods->Close(&g_Files_14D40B390->methods, file);
    }
    const char* font = GetString_140474AE0(settings, "font", "");
    self->methods->SetFont(self, font);
    value = FindKey_1404744E0(settings, "fontHeight", false);
    self->methods->SetFontHeight(self, value ? ReadInt(value) : 16);
    const char* drawText = GetString_140474AE0(settings, "drawTextRui", "drawtext_vgui_outlined");
    self->methods->SetDrawTextRui(self, drawText);
}
