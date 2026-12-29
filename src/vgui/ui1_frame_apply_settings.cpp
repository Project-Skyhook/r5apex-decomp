// Source Engine vgui: Frame_ApplySettings implementation.
#include "tier0/platform.h"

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

struct Panel
{
    struct Methods
    {
        void* slots[6];
        void (*ApplySettings)(Panel*, KeyValues*);
    }* methods;
};

struct Frame
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Frame*);
        void* slots1[238];
        void (*SetTitle)(Frame*, const char*, bool);
        void* slots2[20];
        void (*SetTitleBarVisible)(Frame*, bool);
    }* methods;
    byte reserved[0x278];
    Panel* client;
    byte reserved2[0xf8];
    int insetX;
    byte reserved3[0x14];
    u32 titleFont;
    char reserved4[1];
    byte flags;
};

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        u32 (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void PanelSettings_1404CA510(Frame*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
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

// @decomp va=0x1404a6cc0 symbol=Frame_ApplySettings_1404A6CC0 status=cleaned name=Frame_ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_ApplySettings_1404A6CC0(Frame* frame, KeyValues* settings)
{
    if (auto visibility = FindKey_1404744E0(settings, "visible", true))
    {
        visibility->value.integer = -1;
        visibility->type = 2;
    }
    PanelSettings_1404CA510(frame, settings);
    auto client = frame->client;
    client->methods->ApplySettings(client, settings);

    auto titleBarVisible = FindKey_1404744E0(settings, "settitlebarvisible", false);
    if (titleBarVisible && !ReadInt(titleBarVisible))
        frame->methods->SetTitleBarVisible(frame, false);

    auto title = GetString_140474AE0(settings, "title", "");
    if (title && *title)
        frame->methods->SetTitle(frame, title, true);
    auto font = GetString_140474AE0(settings, "title_font", "");
    if (font && *font)
    {
        auto manager = g_SchemeManager_14D40B3A8;
        auto methods = manager->methods;
        auto scheme = methods->GetScheme(manager, frame->methods->GetScheme(frame));
        if (scheme)
            frame->titleFont = scheme->methods->GetFont(scheme, font, false);
    }
    if (auto inset = FindKey_1404744E0(settings, "clientinsetx_override", false))
    {
        auto x = GetInt_1404748F0(inset, nullptr, 0);
        frame->flags |= 0x40;
        frame->insetX = x;
    }
}

