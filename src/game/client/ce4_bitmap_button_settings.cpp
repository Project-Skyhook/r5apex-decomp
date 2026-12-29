#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CBitmapButton::ApplySettings, CBitmapPanel::vfunc_135, and 2 more.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;
struct ImageSlot
{
    byte data[0x58];
};

struct BitmapButton
{
    struct Methods
    {
        uintptr_t (*GetPanel)(BitmapButton*);
        void* slots[55];
        void (*PostActionSignal)(BitmapButton*, KeyValues*);
    }* methods;
    byte reserved[0x460];
    ImageSlot images[4];
    bool loaded[4];
    byte pad[4];
    KeyValues* action;
};

struct Color
{
    unsigned value;
};

struct Bitmap
{
    struct Methods
    {
        void* slots[5];
        void (*SetColor)(Bitmap*, Color);
        void (*Destroy)(Bitmap*, unsigned);
    }* methods;
};

struct BitmapPanel
{
    struct Methods
    {
        uintptr_t (*GetPanel)(BitmapPanel*);
    }* methods;
    byte reserved[0x270];
    Bitmap* bitmap;
    int red, green, blue, alpha;
    bool ownsBitmap;
};

extern "C" BitmapPanel::Methods g_BitmapPanelMethods_141426278;
extern "C" void Panel_Destroy_1404C3050(BitmapPanel*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void Bitmap_Paint_140748860(Bitmap*, uintptr_t, float, float);
extern "C" void Button_FireActionSignal_140499CE0(BitmapButton*);
extern "C" KeyValues* KeyValues_MakeCopy_140475760(KeyValues*);
extern "C" void Button_ApplySettings_140499450(BitmapButton*, KeyValues*);
extern "C" KeyValues* KeyValues_FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" bool ImageSlot_Load_140748430(ImageSlot*, uintptr_t, KeyValues*);
}

// @decomp va=0x140748100 symbol=BitmapButton_ApplySettings_140748100 status=cleaned name=CBitmapButton::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapButton_ApplySettings_140748100(BitmapButton* button, KeyValues* settings)
{
    Button_ApplySettings_140499450(button, settings);
    const char* names[4];
    names[0] = "enabledImage";
    bool* loaded = button->loaded;
    names[1] = "mouseOverImage";
    size_t left = 4;
    const char** name = names;
    names[2] = "pressedImage";
    ImageSlot* image = button->images;
    names[3] = "disabledImage";
    for (; left; --left)
    {
        KeyValues* imageSettings;
        bool result;
        if (*name)
        {
            imageSettings = KeyValues_FindKey_1404744E0(settings, *name, false);
            if (!imageSettings)
            {
                result = false;
                goto store;
            }
        }
        else
        {
            imageSettings = settings;
        }
        result = ImageSlot_Load_140748430(image, button->methods->GetPanel(button), imageSettings);
    store:
        *loaded = result;
        ++image;
        ++loaded;
        ++name;
    }
}

// @decomp va=0x140748b20 symbol=BitmapPanel_Paint_140748B20 status=cleaned name=CBitmapPanel::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapPanel_Paint_140748B20(BitmapPanel* panel)
{
    Bitmap* bitmap = panel->bitmap;
    if (bitmap)
    {
        const byte red = byte(panel->red);
        Color color;
        static_cast<volatile unsigned&>(color.value) = 0;
        byte* channels = reinterpret_cast<byte*>(&color.value);
        channels[0] = red;
        channels[1] = byte(panel->green);
        channels[2] = byte(panel->blue);
        channels[3] = byte(panel->alpha);
        bitmap->methods->SetColor(bitmap, color);
        const uintptr_t handle = panel->methods->GetPanel(panel);
        Bitmap_Paint_140748860(panel->bitmap, handle, 0.0f, 1.0f);
    }
}

// @decomp va=0x140748940 symbol=BitmapPanel_Destroy_140748940 status=cleaned name=CBitmapPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE BitmapPanel* BitmapPanel_Destroy_140748940(BitmapPanel* panel, unsigned flags)
{
    panel->methods = &g_BitmapPanelMethods_141426278;
    Bitmap* bitmap = panel->bitmap;
    if (bitmap && panel->ownsBitmap)
    {
        bitmap->methods->Destroy(bitmap, 1);
        panel->bitmap = nullptr;
    }
    Panel_Destroy_1404C3050(panel);
    if (flags & 1)
        SizedDelete_14117FCF0(panel, 0x398);
    return panel;
}

// @decomp va=0x140748270 symbol=BitmapButton_FireActionSignal_140748270 status=cleaned name=CBitmapButton::vfunc_111 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapButton_FireActionSignal_140748270(BitmapButton* button)
{
    Button_FireActionSignal_140499CE0(button);
    KeyValues* action = button->action;
    if (action)
        button->methods->PostActionSignal(button, KeyValues_MakeCopy_140475760(action));
}
