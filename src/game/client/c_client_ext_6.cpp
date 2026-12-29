// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>
#include "vscript/script_instance.h"
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from ce4_bitmap_button_settings.cpp ---
namespace src_u0 {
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
} // namespace src_u0

// --- Merged from ce4_bitmap_settings_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CBitmapPanel::vfunc_95 (BitmapPanel_ApplySettings).
// ---------------------------------------------------------------------------

namespace
{
struct Bitmap
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Bitmap*, unsigned);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*GetPanel)(Panel*);
    }* methods;
    byte pad[0x270];
    Bitmap* bitmap;
    int r, g, b, a;
    bool ownsBitmap, initialized;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ApplySettings_1404CA510(Panel*, void*);
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" Bitmap* InitBitmap_140748320(void*, void*, const char*);
}

// @decomp va=0x1407489b0 symbol=BitmapPanel_ApplySettings_1407489B0 status=cleaned name=CBitmapPanel::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapPanel_ApplySettings_1407489B0(Panel* panel, void* keys)
{
    ApplySettings_1404CA510(panel, keys);
    if (panel->bitmap && panel->ownsBitmap)
    {
        panel->bitmap->methods->Destroy(panel->bitmap, 1);
        panel->bitmap = nullptr;
    }

    panel->r = panel->g = panel->b = panel->a = 255;
    const char* color = GetString_140474AE0(keys, "color", "255 255 255 255");
    int r, g, b, a;
    if (color && *color && Scan_1401DBD60(color, "%i %i %i %i", &r, &g, &b, &a) == 4)
    {
        panel->r = r;
        panel->g = g;
        panel->b = b;
        panel->a = a;
    }

    panel->initialized = false;
    const char* material = GetString_140474AE0(keys, "material", "");
    if (material && *material && panel->ownsBitmap)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        void* memory = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, 0x58);
        panel->bitmap = memory ? InitBitmap_140748320(memory, panel->methods->GetPanel(panel), material) : nullptr;
    }
}
} // namespace src_u1

// --- Merged from ce4_caption_elapsed.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CCaptionSequencer::GetElapsedTime.
// ---------------------------------------------------------------------------

namespace
{
struct CaptionSequence
{
    byte reserved0[3];
    bool frozen;
    float begin;
    byte reserved1[8];
    float frameTime;
    float delay;
};

extern "C" double Plat_FloatTime_140466C00();
}

// @decomp va=0x140746590 symbol=CaptionSequence_Elapsed_140746590 status=cleaned name=CCaptionSequencer::GetElapsedTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CaptionSequence_Elapsed_140746590(CaptionSequence* caption)
{
    if (!caption->frozen)
        return float(Plat_FloatTime_140466C00() - caption->delay - caption->begin);
    return caption->frameTime - caption->delay - caption->begin;
}
} // namespace src_u2

// --- Merged from ce4_center_label_text.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CCenterStringLabel::vfunc_283, CCenterStringLabel::vfunc_282.
// ---------------------------------------------------------------------------

namespace
{
struct TextImage;
struct CenterLabel
{
    struct Methods
    {
        void* prefix[5];
        void (*InvalidateLayout)(CenterLabel*);
        void* slots1[66];
        void (*SetPaintFlags)(CenterLabel*, bool, bool);
        void* slots2[183];
        void (*SelectText)(CenterLabel*, unsigned short);
        void* slots3[15];
        unsigned short (*SetUnicodeText)(CenterLabel*, const wchar_t*);
        unsigned short (*SetAnsiText)(CenterLabel*, const char*);
    }* methods;
    byte reserved0[0x280];
    TextImage* image;
    byte reserved1[0x69];
    byte horizontalAlignment;
    byte activeHorizontalAlignment;
    byte verticalAlignment;
    byte activeVerticalAlignment;
    byte reserved2[0x23];
    float expiration;
};

struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};

struct PrintDuration
{
    byte reserved[0x68];
    float seconds;
};

struct ClientGlobals
{
    byte reserved[0x10];
    float currentTime;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" PrintDuration* g_PrintDuration_1422DDC88;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;

extern "C" void TextImage_SetPosition_1404FEE10(TextImage*, const char*, int, int);
extern "C" void CenterLabel_UpdateText_1404AB7F0(CenterLabel*, const wchar_t*, bool);

static FORCEINLINE void UpdateExpiration(CenterLabel* label)
{
    label->expiration = g_PrintDuration_1422DDC88->seconds + g_ClientGlobals_14171F448->currentTime;
}
}

// @decomp va=0x140749200 symbol=CenterLabel_SetText_140749200 status=cleaned name=CCenterStringLabel::vfunc_283 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetText_140749200(CenterLabel* label, const char* text)
{
    TextImage_SetPosition_1404FEE10(label->image, text, 0, 0);
    const CenterLabel::Methods* methods = label->methods;
    unsigned short index;
    if (*text == '#')
        index = methods->SetUnicodeText(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text));
    else
        index = methods->SetAnsiText(label, text);
    methods->SelectText(label, index);
    label->activeHorizontalAlignment = label->horizontalAlignment;
    label->activeVerticalAlignment = label->verticalAlignment;
    label->methods->SetPaintFlags(label, false, false);
    label->methods->InvalidateLayout(label);
    UpdateExpiration(label);
}

// @decomp va=0x1407492d0 symbol=CenterLabel_SetUnicodeText_1407492D0 status=cleaned name=CCenterStringLabel::vfunc_282 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetUnicodeText_1407492D0(CenterLabel* label, const wchar_t* text)
{
    CenterLabel_UpdateText_1404AB7F0(label, text, false);
    UpdateExpiration(label);
}
} // namespace src_u3

// --- Merged from ce4_center_print_color.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CCenterStringLabel::vfunc_281, CCenterPrint::SetTextColor, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    unsigned char red, green, blue, alpha;
};

struct CenterLabel
{
    struct Methods
    {
        void* prefix[67];
        void (*SetForegroundColor)(CenterLabel*, Color);
        void* slots[213];
        void (*SetTextColor)(CenterLabel*, int, int, int, int);
        void* reserved[2];
        void (*ColorPrintUnicode)(CenterLabel*, int, int, int, int, const wchar_t*);
        void (*ColorPrintAnsi)(CenterLabel*, int, int, int, int, const char*);
    }* methods;
};

struct CenterPrint
{
    void* methods;
    CenterLabel* label;
};
}

// @decomp va=0x1407491d0 symbol=CenterLabel_SetTextColor_1407491D0 status=cleaned name=CCenterStringLabel::vfunc_281 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetTextColor_1407491D0(CenterLabel* label, int r, int g, int b, int a)
{
    Color color = {byte(r), byte(g), byte(b), byte(a)};
    label->methods->SetForegroundColor(label, color);
}

// @decomp va=0x140749400 symbol=CenterPrint_SetTextColor_140749400 status=cleaned name=CCenterPrint::SetTextColor subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_SetTextColor_140749400(CenterPrint* center, int r, int g, int b, int a)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->SetTextColor(label, r, g, b, a);
}

// @decomp va=0x1407494a0 symbol=CenterPrint_ColorPrintAnsi_1407494A0 status=cleaned name=CCenterPrint::ColorPrint subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_ColorPrintAnsi_1407494A0(CenterPrint* center, int r, int g, int b, int a, const char* text)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->ColorPrintAnsi(label, r, g, b, a, text);
}

// @decomp va=0x1407494c0 symbol=CenterPrint_ColorPrintUnicode_1407494C0 status=cleaned name=CCenterPrint::ColorPrint subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_ColorPrintUnicode_1407494C0(CenterPrint* center, int r, int g, int b, int a, const wchar_t* text)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->ColorPrintUnicode(label, r, g, b, a, text);
}
} // namespace src_u4

// --- Merged from ce4_clear_client_callbacks.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClearClientCallbackQueue, ClearSecondaryClientCallbacks.
// ---------------------------------------------------------------------------

namespace
{
struct CallbackEntry
{
    byte data[0xc0];
};

extern "C" bool IsClientActive_14061D440();
extern "C" void* g_ClientVM_14D4D9700;
extern "C" unsigned g_PendingClientCallbacks_168591388;
extern "C" CallbackEntry g_ClientCallbackQueue_1647B57E0[];
extern "C" unsigned g_SecondaryClientCallbackCount_168590DF4;
extern "C" CallbackEntry g_SecondaryClientCallbacks_16447F930[];
extern "C" void ClearClientCallback_140782C20(CallbackEntry*);
}

// @decomp va=0x140771f00 symbol=ClearClientCallbackQueue_140771F00 status=cleaned name=ClearClientCallbackQueue subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearClientCallbackQueue_140771F00()
{
    if (!IsClientActive_14061D440())
        return;
    if (g_ClientVM_14D4D9700)
    {
        const unsigned count = g_PendingClientCallbacks_168591388 < 200 ? g_PendingClientCallbacks_168591388 : 200;
        for (size_t i = 0; i < count; ++i)
            ClearClientCallback_140782C20(&g_ClientCallbackQueue_1647B57E0[i]);
    }
    g_PendingClientCallbacks_168591388 = 0;
}


// @decomp va=0x140782e80 symbol=ClearSecondaryClientCallbacks_140782E80 status=cleaned name=ClearSecondaryClientCallbacks subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearSecondaryClientCallbacks_140782E80()
{
    if (!IsClientActive_14061D440())
        return;
    if (g_ClientVM_14D4D9700)
    {
        const size_t count = g_SecondaryClientCallbackCount_168590DF4;
        for (size_t i = 0; i < count; ++i)
            ClearClientCallback_140782C20(&g_SecondaryClientCallbacks_16447F930[i]);
    }
    g_SecondaryClientCallbackCount_168590DF4 = 0;
}
} // namespace src_u5

// --- Merged from ce4_entity_console_callbacks.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CallEntityConsoleCallback.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptEntity;

struct Command
{
    byte reserved0[4];
    int argc;
    byte reserved[0x408];
    const char* argv[64];
};

struct ScriptArgument
{
    union
    {
        void* instance;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

struct EntitySlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte reserved[20];
};

union EntityHandle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_EntityConsoleCallbackA_141722568;
extern "C" void* g_EntityConsoleCallbackB_141722708;
extern "C" volatile EntityHandle g_LocalPlayer_141732B04;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void* GetScriptInstance_1407D9330(ScriptEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

static FORCEINLINE ScriptEntity* ResolvePlayer(int handle)
{
    if (handle != -1)
    {
        const EntitySlot& entry = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (entry.serial == g_LocalPlayer_141732B04.parts.serial)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE void CallEntityConsoleCallback(const Command* command, void*& binding)
{
    if (command->argc < 2)
        return;
    void* callback = binding;
    if (!callback)
        return;

    const int handle = g_LocalPlayer_141732B04.value;
    const char* argument = command->argv[1];
    ScriptArgument args[2];
    void* instance = GetScriptInstance_1407D9330(ResolvePlayer(handle));
    args[0].flags = 0;
    args[0].type = 0x23;
    args[1].flags = 0;
    args[1].type = 0x22;
    args[0].instance = instance;
    args[1].string = argument;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, args, 2, nullptr, nullptr);
}
}

// @decomp va=0x140782aa0 symbol=CallEntityConsoleCallback_140782AA0 status=cleaned name=CallEntityConsoleCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void CallEntityConsoleCallback_140782AA0(const Command* command)
{
    CallEntityConsoleCallback(command, g_EntityConsoleCallbackA_141722568);
}

// @decomp va=0x140782b60 symbol=CallEntityConsoleCallback_140782B60 status=cleaned name=CallEntityConsoleCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void CallEntityConsoleCallback_140782B60(const Command* command)
{
    CallEntityConsoleCallback(command, g_EntityConsoleCallbackB_141722708);
}
} // namespace src_u6

// --- Merged from ce4_hud_message_init_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMessage::VidInit.
// ---------------------------------------------------------------------------

namespace
{
struct Texture
{
    const char* name;
    void* texture;
};
struct TextureEntry
{
    int left, right, parent, color;
    Texture data;
};
struct TextureMap
{
    bool (*less)(const Texture&, const Texture&);
    TextureEntry* entries;
    size_t capacity, growSize;
    int root;
};
struct HudMessage
{
    byte pad[0x4c8];
    void* titleLife;
    void* titleHalf;
};

extern "C" TextureMap g_Textures_1422CD618;
extern "C" TextureEntry* TreeLinks_140711BF0(TextureMap*, int);

static FORCEINLINE int Find(const char* name)
{
    auto& tree = g_Textures_1422CD618;
    Texture key;
    key.name = name;
    int i = tree.root;
    while (i != -1)
    {
        if (tree.less(key, tree.entries[i].data))
            i = TreeLinks_140711BF0(&tree, i)->left;
        else if (tree.less(tree.entries[i].data, key))
            i = TreeLinks_140711BF0(&tree, i)->right;
        else
            break;
    }
    return i;
}

static FORCEINLINE void* GetIcon(const char* name)
{
    int i = Find(name);
    return i == -1 ? nullptr : g_Textures_1422CD618.entries[i].data.texture;
}
}

// @decomp va=0x140725d20 symbol=HudMessage_VidInit_140725D20 status=cleaned name=CHudMessage::VidInit subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMessage_VidInit_140725D20(HudMessage* hud)
{
    hud->titleHalf = GetIcon("title_half");
    hud->titleLife = GetIcon("title_life");
}
} // namespace src_u7

// --- Merged from ce4_hud_message_text_size.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMessage::vfunc_15 (HudMessage_GetTextSize).
// ---------------------------------------------------------------------------

namespace
{
struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, int);
        void* reserved[110];
        int (*GetTextWidth)(Surface*, int, const wchar_t*);
    }* methods;
};

struct HudMessage
{
    byte reserved[0x4d8];
    int font;
};

extern "C" Surface* g_Surface_14D40B360;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1407284d0 symbol=HudMessage_GetTextSize_1407284D0 status=cleaned name=CHudMessage::vfunc_15 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMessage_GetTextSize_1407284D0(HudMessage* hud, int& width, int& height, const wchar_t* text)
{
    const int textWidth = g_Surface_14D40B360->methods->GetTextWidth(g_Surface_14D40B360, hud->font, text);
    Surface* surface = g_Surface_14D40B3B0;
    width = textWidth;
    height = surface->methods->GetFontTall(surface, hud->font);
}
} // namespace src_u8

// --- Merged from ce4_hud_panel_setup.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHudTextureHandleProperty::SetData, CCenterPrint::Create, CHudTextureHandleProperty::GetData.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;
struct HudTexture
{
    char name[64];
};
struct HudTextureList;
struct PropertyMap
{
    const char* name;
    void* reserved[4];
    HudTexture** (*access)(void*);
};

struct CenterPrint
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(CenterPrint*);
    }* methods;
    void* panel;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" HudTextureList g_HudTextureList_1422CD610;
extern "C" HudTexture* HudTextureList_Find_1406F1B50(HudTextureList*, const char*);
extern "C" const char* KeyValues_GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* KeyValues_FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void KeyValues_SetStringValue_140474FD0(KeyValues*, const char*);
extern "C" const char g_EmptyString_141324120[];
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* CenterStringLabel_Construct_140748D30(void*, uintptr_t);
}

// @decomp va=0x14074c140 symbol=HudTextureHandleProperty_SetData_14074C140 status=cleaned name=CHudTextureHandleProperty::SetData subsys=client_entities
extern "C" DECOMP_NOINLINE void HudTextureHandleProperty_SetData_14074C140(void*, void* panel, KeyValues* settings, PropertyMap* map)
{
    HudTexture** texture = map->access(panel);
    const char* name = KeyValues_GetString_140474AE0(settings, map->name, g_EmptyString_141324120);
    if (name && *name)
        *texture = HudTextureList_Find_1406F1B50(&g_HudTextureList_1422CD610, name);
    else
        *texture = nullptr;
}

// @decomp va=0x140749500 symbol=CenterPrint_Create_140749500 status=cleaned name=CCenterPrint::Create subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_Create_140749500(CenterPrint* center, uintptr_t parent)
{
    if (center->panel)
        center->methods->Destroy(center);

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();

    void* storage = allocator->methods->Alloc(allocator, 0x328);
    if (storage)
        center->panel = CenterStringLabel_Construct_140748D30(storage, parent);
    else
        center->panel = nullptr;
}

// @decomp va=0x14074c0e0 symbol=HudTextureHandleProperty_GetData_14074C0E0 status=cleaned name=CHudTextureHandleProperty::GetData subsys=client_entities
extern "C" DECOMP_NOINLINE void HudTextureHandleProperty_GetData_14074C0E0(void*, void* panel, KeyValues* settings, PropertyMap* map)
{
    HudTexture* texture = *map->access(panel);
    KeyValues* value = KeyValues_FindKey_1404744E0(settings, map->name, true);
    if (texture)
    {
        if (value)
            KeyValues_SetStringValue_140474FD0(value, texture->name);
    }
    else
    {
        if (value)
            KeyValues_SetStringValue_140474FD0(value, g_EmptyString_141324120);
    }
}
} // namespace src_u9

// --- Merged from ce4_install_panel_type.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CPanelMetaClassMgrImp::InstallPanelType.
// ---------------------------------------------------------------------------

namespace
{
struct PanelType
{
    uintptr_t name;
    void* factory;
};

struct TreeLinks
{
    unsigned short left;
    unsigned short right;
    unsigned short parent;
    unsigned short color;
};

struct Node
{
    TreeLinks links;
    PanelType value;
};

struct PanelTypeTree
{
    bool (*Less)(const PanelType&, const PanelType&);
    Node* nodes;
    byte padding[16];
    unsigned short root;
    unsigned short count;
};

struct PanelMetaClassManager
{
    void* methods;
    PanelTypeTree types;
};

extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" int LowerChar_1411BC5AC(int);
extern "C" uintptr_t InternPanelName_1401B3310(const char*);
extern "C" TreeLinks* GetTreeLinks_1407B6AE0(PanelTypeTree*, unsigned short);
extern "C" unsigned short AllocatePanelTypeNode_1401B5280(PanelTypeTree*);
extern "C" void BalancePanelTypes_1407B8580(PanelTypeTree*, unsigned short);

FORCEINLINE void LowerName(char* text, size_t capacity)
{
    if (!text || !capacity)
        return;
    --capacity;
    while (capacity)
    {
        const char c = *text;
        if (!c)
            return;
        *text++ = static_cast<char>(LowerChar_1411BC5AC(c));
        --capacity;
    }
    *text = '\0';
}
}

// @decomp va=0x14072b930 symbol=InstallPanelType_14072B930 status=cleaned name=CPanelMetaClassMgrImp::InstallPanelType subsys=client_entities
extern "C" DECOMP_NOINLINE void InstallPanelType_14072B930(
    PanelMetaClassManager* manager, const char* name, void* factory)
{
    const int length = static_cast<int>(strlen(name));
    char* lowerName = static_cast<char*>(_alloca((static_cast<size_t>(length) + 16) & ~size_t(15)));
    const ptrdiff_t capacity = static_cast<ptrdiff_t>(length) + 1;
    CopyName_1411BD6D0(lowerName, name, capacity);
    if (capacity > 0)
        lowerName[capacity - 1] = '\0';
    LowerName(lowerName, capacity);

    const auto nameSymbol = InternPanelName_1401B3310(lowerName);
    PanelType type{nameSymbol, factory};
    auto& tree = manager->types;
    unsigned short current = tree.root;
    constexpr unsigned short invalid = 0xffff;
    unsigned short parent = invalid;
    bool left = false;
    while (current != invalid)
    {
        parent = current;
        const bool less = tree.Less(type, tree.nodes[current].value);
        auto* links = GetTreeLinks_1407B6AE0(&tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }

    const unsigned short index = AllocatePanelTypeNode_1401B5280(&tree);
    auto& links = tree.nodes[index].links;
    links.parent = parent;
    links.left = invalid;
    links.right = invalid;
    links.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree.nodes[parent].links.left = index;
        else
            tree.nodes[parent].links.right = index;
    }
    else
        tree.root = index;

    BalancePanelTypes_1407B8580(&tree, index);
    auto& storedType = static_cast<const volatile PanelTypeTree&>(tree).nodes[index].value;
    const volatile PanelType& source = type;
    const auto storedName = source.name;
    ++tree.count;
    storedType.name = storedName;
    storedType.factory = source.factory;
}
} // namespace src_u10

// --- Merged from ce4_loading_disc_visibility.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CLoadingDisc::SetLoadingVisible, CLoadingDisc::SetPausedVisible.
// ---------------------------------------------------------------------------

namespace
{
struct LoadingPanel
{
    struct Methods
    {
        uintptr_t (*GetPanel)(LoadingPanel*);
        void* prefix[37];
        void (*SetVisible)(LoadingPanel*, bool);
        void* slots[225];
        void (*SetText)(LoadingPanel*, const char*);
    }* methods;
};

struct LoadingDisc
{
    void* methods;
    LoadingPanel* loading;
    LoadingPanel* paused;
    uintptr_t parent;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[112];
        void (*SetTopmost)(Surface*, uintptr_t, bool);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" LoadingPanel* LoadingPanel_Construct_14074DC60(void*, uintptr_t);
extern "C" void Panel_MakePopup_1404C9710(LoadingPanel*);

static FORCEINLINE LoadingPanel* CreatePanel(LoadingDisc* disc)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    void* storage = allocator->methods->Alloc(allocator, 0x2e8);
    LoadingPanel* panel = storage ? LoadingPanel_Construct_14074DC60(storage, disc->parent) : nullptr;
    Panel_MakePopup_1404C9710(panel);
    Surface* surface = g_Surface_14D40B3B0;
    surface->methods->SetTopmost(surface, panel->methods->GetPanel(panel), true);
    return panel;
}
}

// @decomp va=0x14074dfd0 symbol=LoadingDisc_SetLoadingVisible_14074DFD0 status=cleaned name=CLoadingDisc::SetLoadingVisible subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDisc_SetLoadingVisible_14074DFD0(LoadingDisc* disc, bool visible)
{
    if (visible && !disc->loading)
        disc->loading = CreatePanel(disc);

    LoadingPanel* panel = disc->loading;
    if (panel)
        panel->methods->SetVisible(panel, visible);
}

// @decomp va=0x14074e0b0 symbol=LoadingDisc_SetPausedVisible_14074E0B0 status=cleaned name=CLoadingDisc::SetPausedVisible subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDisc_SetPausedVisible_14074E0B0(LoadingDisc* disc, bool visible)
{
    if (visible && !disc->paused)
    {
        LoadingPanel* panel = CreatePanel(disc);
        disc->paused = panel;
        panel->methods->SetText(panel, "#gameui_paused");
    }

    LoadingPanel* panel = disc->paused;
    if (panel)
        panel->methods->SetVisible(panel, visible);
}
} // namespace src_u11

// --- Merged from ce4_local_ability_binding.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetLocalPlayerAbilityBinding.
// ---------------------------------------------------------------------------

namespace
{
struct Entity;

struct Player
{
    byte prefix[0x3a93];
    bool local;
};

struct EntityMethods
{
    void* reserved[0x4b8 / 8];
    bool (*IsPlayer)(Entity*);
    void* reservedAfterIsPlayer[(0x550 - 0x4c0) / 8];
    Player* (*GetPlayer)(Entity*);
};

struct Entity
{
    EntityMethods* methods;
};

extern "C" void BindingWarning_1408DDB70(const char*, ...);
extern "C" void SetAbilityBinding_140774780(int, int, const char*, const char*, int);
}

// @decomp va=0x140774880 symbol=SetLocalPlayerAbilityBinding_140774880 status=cleaned name=SetLocalPlayerAbilityBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void SetLocalPlayerAbilityBinding_140774880(
    Entity* entity, int index, const char* binding, const char* alternate, const volatile unsigned type)
{
    const unsigned bindType = type;
    if (entity && entity->methods->IsPlayer(entity))
    {
        if (!entity->methods->GetPlayer(entity)->local)
            BindingWarning_1408DDB70("Given player ent is not local player.");
        else if (bindType <= 1)
            SetAbilityBinding_140774780(0, index, binding, alternate, bindType);
        else
            BindingWarning_1408DDB70("Invalid key bind type.");
    }
    else
        BindingWarning_1408DDB70("Given ent is not a player.");
}
} // namespace src_u12

// --- Merged from ce4_menu_flag.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetMenuFlag.
// ---------------------------------------------------------------------------

namespace
{
struct Menu;
struct MenuMethods
{
    void* reserved[0x170 / 8];
    void* (*GetType)(Menu*);
};

struct Menu
{
    MenuMethods* methods;
    byte padding[0x3d1 - sizeof(MenuMethods*)];
    bool flag;
};

extern "C" Menu* GetMenu_1407861B0(ScriptBinding::Value*);
extern "C" void* g_MenuType_14D4DCFE8;
}

// @decomp va=0x140786a40 symbol=SetMenuFlag_140786A40 status=cleaned name=SetMenuFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void SetMenuFlag_140786A40(ScriptBinding::Value* value, bool enabled)
{
    auto* menu = GetMenu_1407861B0(value);
    if (!menu)
        return ScriptBinding::SQ_ReportError_1408DDB70("Not a menu");
    auto* expectedType = g_MenuType_14D4DCFE8;
    if (menu->methods->GetType(menu) != expectedType)
        return ScriptBinding::SQ_ReportError_1408DDB70("Not a menu");
    menu->flag = enabled;
}
} // namespace src_u13

// --- Merged from ce4_message_chars_text_size.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CMessageCharsPanel::vfunc_240 (MessageCharsPanel_GetTextSize).
// ---------------------------------------------------------------------------

namespace
{
struct MessagePanel
{
    struct Methods
    {
        void* slots[26];
        unsigned (*GetScheme)(MessagePanel*);
    }* methods;
};

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        unsigned (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, unsigned);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, unsigned);
        void* reserved[110];
        int (*GetTextWidth)(Surface*, unsigned, const wchar_t*);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Surface* g_TextSurface_14D40B360;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14074e5d0 symbol=MessageCharsPanel_GetTextSize_14074E5D0 status=cleaned name=CMessageCharsPanel::vfunc_240 subsys=client_entities
extern "C" DECOMP_NOINLINE void MessageCharsPanel_GetTextSize_14074E5D0(MessagePanel* panel, unsigned font, int& width, int& height, const wchar_t* text)
{
    if (!font)
    {
        SchemeManager* manager = g_SchemeManager_14D40B3A8;
        Scheme* scheme = manager->methods->GetScheme(manager, panel->methods->GetScheme(panel));
        font = scheme->methods->GetFont(scheme, "Default", false);
    }

    const int textWidth = g_TextSurface_14D40B360->methods->GetTextWidth(g_TextSurface_14D40B360, font, text);
    Surface* surface = g_Surface_14D40B3B0;
    width = textWidth;
    height = surface->methods->GetFontTall(surface, font);
}
} // namespace src_u14

// --- Merged from ce4_model_cache_handle.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_GetModelCacheHandle.
// ---------------------------------------------------------------------------

namespace
{
struct Model;
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        const Model* (*GetModel)(ModelInfo*, int);
        int (*GetModelIndex)(ModelInfo*, const char*);
        void* slots[33];
        unsigned short (*GetCacheHandle)(ModelInfo*, const Model*);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" void Script_Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140771020 symbol=Script_GetModelCacheHandle_140771020 status=cleaned name=Script_GetModelCacheHandle subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned short Script_GetModelCacheHandle_140771020(const char* caller, const char* modelName)
{
    constexpr unsigned short InvalidHandle = 0xffff;
    if (!modelName)
    {
        Script_Error_1408DDB70("%s: Null model name.", caller, modelName);
        return InvalidHandle;
    }

    const int index = g_ModelInfo_14D413E20->methods->GetModelIndex(g_ModelInfo_14D413E20, modelName);
    if (index == -1)
    {
        Script_Error_1408DDB70("%s: GetModelIndex failed for model '%s'", caller, modelName);
        return InvalidHandle;
    }

    const Model* model = g_ModelInfo_14D413E20->methods->GetModel(g_ModelInfo_14D413E20, index);
    if (!model)
    {
        Script_Error_1408DDB70("%s: GetModel failed for model '%s'.", caller, modelName);
        return InvalidHandle;
    }

    const unsigned short handle = g_ModelInfo_14D413E20->methods->GetCacheHandle(g_ModelInfo_14D413E20, model);
    if (handle != InvalidHandle)
        return handle;
    Script_Error_1408DDB70("%s: GetCacheHandle failed for model '%s'.", caller, modelName);
    return InvalidHandle;
}
} // namespace src_u15

// --- Merged from ce4_particle_manager_destructor_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyParticleManager.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

template<class T>
struct Storage
{
    T* data;
    size_t capacity;
    intptr_t grow;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Vector
{
    Storage<void*> storage;
    int count;
    FORCEINLINE void Destroy()
    {
        count = 0;
        storage.Purge();
        storage.Purge();
    }
};
struct Node
{
    u16 left, right, parent, tag;
    void* key;
    void* value;
};
struct Tree
{
    void* less;
    Storage<Node> storage;
    u16 root, count, firstFree, last;
};
struct Manager
{
    void* methods;
    byte reserved[0x68];
    Storage<void*> bindings;
    byte pad[0x38];
    Vector active;
    byte pad2[0x48];
    Vector materials;
    Tree materialTree;
    byte pad3[0x30];
    Tree effects;
};
static_assert(offsetof(Manager, effects) == 0x1a0, "Effect tree");
extern "C" void* g_ParticleMgrMethods_141429E80[];
extern "C" void Shutdown_14072EE70(Manager*);
extern "C" Node* Links_1407B4060(Tree*, u16);
extern "C" void ClearEntries_1407B3DE0(Tree*);
extern "C" void RemoveEntries_1407B29C0(Tree*);
extern "C" void RemoveBindings_1406B3190(Storage<void*>*);

static FORCEINLINE void DestroyMaterials(Tree* materials)
{
    ClearEntries_1407B3DE0(materials);
    RemoveEntries_1407B29C0(materials);
    RemoveEntries_1407B29C0(materials);
    materials->storage.Purge();
}

static FORCEINLINE void Clear(Tree* tree)
{
    if (tree->last != 0xffff)
    {
        for (u16 i = u16(0) >= u16(tree->storage.capacity) ? u16(0xffff) : u16(0); i != 0xffff;
            i = u16(i + 1) < u16(tree->storage.capacity) ? u16(i + 1) : u16(0xffff))
        {
            if (i < u16(tree->storage.capacity) && i <= tree->last && Links_1407B4060(tree, i)->left != i)
            {
                tree->storage.data[i].right = tree->firstFree;
                tree->storage.data[i].left = i;
                tree->firstFree = i;
            }
            if (i == tree->last)
                break;
        }
        tree->root = 0xffff;
        tree->count = 0;
    }
    tree->firstFree = 0xffff;
    tree->storage.Purge();
    tree->last = 0xffff;
    tree->storage.Purge();
}
}

// @decomp va=0x14072e490 symbol=DestroyParticleManager_14072E490 status=cleaned name=DestroyParticleManager subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyParticleManager_14072E490(Manager* self)
{
    self->methods = g_ParticleMgrMethods_141429E80;
    Shutdown_14072EE70(self);
    Clear(&self->effects);
    DestroyMaterials(&self->materialTree);
    self->materials.Destroy();
    self->active.Destroy();
    RemoveBindings_1406B3190(&self->bindings);
    self->bindings.Purge();
}
} // namespace src_u16

// --- Merged from ce4_particle_release_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ParticleManager_ReleaseMaterials.
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Material*);
    }* methods;
};
struct MaterialEntry
{
    byte pad[0x20];
    Material* material;
};
struct Node
{
    u16 left, right, parent, tag;
    void* key;
    MaterialEntry* entry;
};
struct Tree
{
    void* less;
    Node* nodes;
    size_t capacity, grow;
    u16 root;
};
struct Binding
{
    void* effect;
    u16 prev, next;
};
struct Manager
{
    byte pad[0x70];
    Binding* bindings;
    byte reserved[16];
    u16 head;
    byte reserved2[0x9e];
    Material*** materials;
    size_t capacity, grow;
    int count;
    Tree tree;
};
static_assert(offsetof(Manager, tree) == 0x148, "Particle material tree");
extern "C" void Reset_1407303A0(Manager*);
extern "C" void RemoveEffect_14072F3B0(Manager*, void*);
extern "C" void Update_14072F5F0(Manager*, int);
extern "C" Node* Links_1407B6720(Tree*, u16);

static FORCEINLINE u16 First(Tree* tree)
{
    u16 cur = tree->root;
    while (Links_1407B6720(tree, cur)->left != 0xffff)
        cur = Links_1407B6720(tree, cur)->left;
    return cur;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (Links_1407B6720(tree, index)->right != 0xffff)
    {
        u16 cur = Links_1407B6720(tree, index)->right;
        while (Links_1407B6720(tree, cur)->left != 0xffff)
            cur = Links_1407B6720(tree, cur)->left;
        return cur;
    }
    u16 parent = Links_1407B6720(tree, index)->parent;
    while (Links_1407B6720(tree, Links_1407B6720(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = Links_1407B6720(tree, parent)->parent;
    }
    return parent;
}
}

// @decomp va=0x14072f880 symbol=ParticleManager_ReleaseMaterials_14072F880 status=cleaned name=ParticleManager_ReleaseMaterials subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleManager_ReleaseMaterials_14072F880(Manager* self)
{
    Reset_1407303A0(self);
    for (int i = self->head; i != 0xffff;)
    {
        int next = self->bindings[unsigned(i)].next;
        RemoveEffect_14072F3B0(self, self->bindings[unsigned(i)].effect);
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(next));
    }
    Update_14072F5F0(self, 0);
    for (int i = First(&self->tree); i != 0xffff; i = Next(&self->tree, i))
    {
        Material* mat = self->tree.nodes[u16(i)].entry->material;
        if (mat)
            mat->methods->Release(mat);
        self->tree.nodes[u16(i)].entry->material = nullptr;
    }
    for (int i = self->count - 1; i >= 0; --i)
    {
        Material* mat = *self->materials[i];
        if (mat)
            mat->methods->Release(mat);
        *self->materials[i] = nullptr;
    }
}
} // namespace src_u17

// --- Merged from ce4_rui_float4.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RuiSetFloat4.
// ---------------------------------------------------------------------------

namespace ClientRuiFloat4
{
using namespace ScriptNumeric;

struct Definition { const char* name; };
struct Instance { Definition* definition; };
struct ArgumentList { Instance* instance; void* data; };
struct Panel
{
    byte pad[6];
    u8 group;
    byte flags;
    Instance* instance;
    void* reserved;
    bool deferred;
    byte padding[15];
};

struct Block { byte pad[12]; int used; };
struct Queue { byte pad[24]; Block* block; };

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void* (*FindArgument_14D4109F0)(ArgumentList*, const char*, int, u8);
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);

struct Vector3 { float x, y, z; };
struct Vector4 { float x, y, z, w; };

extern "C" byte* Apply_1407B5060(byte*);

static FORCEINLINE bool Invalid(const float& value)
{
    return (*reinterpret_cast<const u32*>(&value) & 0x7f800000) == 0x7f800000;
}

// @decomp va=0x140722290 symbol=RuiSetFloat4_140722290 status=cleaned name=RuiSetFloat4 subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat4_140722290(VM* vm)
{
    const unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    if (!panel)
        return -1;

    ArgumentList args = {panel->instance, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
    const char* name = vm->args[2].stringObject;
    Vector4* output = static_cast<Vector4*>(FindArgument_14D4109F0(&args, name + 0x40, 0, 8));
    if (!output)
    {
        ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name + 0x40, g_ArgumentTypeNames_141319FA0[8]);
        return -1;
    }

    const Value* slots = vm->args;
    const float w = slots[4].type == 0x5000004 ? slots[4].number : static_cast<float>(slots[4].integer);
    const auto& input = *reinterpret_cast<const Vector3*>(reinterpret_cast<const byte*>(&slots[3]) + 4);
    if (Invalid(input.x) || Invalid(input.y) || Invalid(input.z) || Invalid(w))
    {
        ScriptError_1408DDB70("Tried to set a NAN.");
        return -1;
    }

    if (!panel->deferred)
    {
        _mm_storeu_ps(&output->x, _mm_set_ps(w, input.z, input.y, input.x));
    }
    else
    {
        Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
        const float x = input.x;
        const float y = input.y;
        const float z = input.z;
        byte* command = Allocate_140437FB0(queue, 32);
        *reinterpret_cast<decltype(&Apply_1407B5060)*>(command) = Apply_1407B5060;
        command += 8;
        const unsigned offset = -reinterpret_cast<u64>(command) & 7;
        byte* data = command + offset;
        auto* value = reinterpret_cast<Vector4*>(data + 16);
        value->x = x;
        value->y = y;
        value->z = z;
        value->w = w;
        *reinterpret_cast<Vector4**>(data + 8) = output;
        queue->block->used += offset + 40;
    }
    return 0;
}
}
} // namespace src_u18

// --- Merged from ce4_screen_effects_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CScreenSpaceEffectManager::InitScreenSpaceEffects.
// ---------------------------------------------------------------------------

namespace
{
struct Effect
{
    virtual void Init() = 0;
    virtual void Shutdown() = 0;
    virtual void SetParameters(void*) = 0;
    virtual void Render(int, int, int, int) = 0;
    virtual void Enable(bool) = 0;
    virtual bool IsEnabled() = 0;
};
struct Manager
{
    virtual void Init() = 0;
    virtual void Shutdown() = 0;
    virtual Effect* Find(const char*) = 0;
};
struct Registration
{
    const char* name;
    Effect* effect;
    Registration* next;
};
struct CommandLine
{
    struct Methods
    {
        void* slots[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};

extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" Registration* g_Effects_14D44BBA8;
}

// @decomp va=0x1407449e0 symbol=InitScreenSpaceEffects_1407449E0 status=cleaned name=CScreenSpaceEffectManager::InitScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void InitScreenSpaceEffects_1407449E0(Manager* self)
{
    CommandLine* args = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (args->methods->FindParm(args, "-filmgrain"))
        self->Find("filmgrain")->Enable(true);

    for (Registration* it = g_Effects_14D44BBA8; it; it = it->next)
    {
        Effect* effect = it->effect;
        if (effect)
        {
            bool enabled = effect->IsEnabled();
            effect->Init();
            effect->Enable(enabled);
        }
    }
}
} // namespace src_u19

// --- Merged from ce4_script_binding_check.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptBinding_IsValid.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptEntity;

struct EntitySlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte reserved[20];
};

struct ScriptBinding
{
    byte reserved[8];
    int kind;
    unsigned handle;
    struct Value
    {
        void* handle;
        u64 data;
    } value;
};

extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void* GetScriptInstance_1407D9330(ScriptEntity*);
}

// @decomp va=0x140782ff0 symbol=ScriptBinding_IsValid_140782FF0 status=cleaned name=ScriptBinding_IsValid subsys=client_entities
extern "C" DECOMP_NOINLINE bool ScriptBinding_IsValid_140782FF0(const ScriptBinding* binding)
{
    void* value = nullptr;
    switch (binding->kind)
    {
    case 1:
    case 3:
    {
        ScriptBinding::Value copied;
        memcpy(&copied, &binding->value, sizeof(copied));
        value = static_cast<void* volatile&>(copied.handle);
        break;
    }
    case 2:
    {
        const unsigned handle = binding->handle;
        if (handle != 0xffffffffu)
        {
            const EntitySlot& entry = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
            if (entry.serial == handle >> 16 && entry.entity)
                value = GetScriptInstance_1407D9330(entry.entity);
        }
        break;
    }
    }
    return value != nullptr;
}
} // namespace src_u20

// --- Merged from ce4_script_player_mute.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_MutePlayer, Script_MuteUser.
// ---------------------------------------------------------------------------

namespace
{
struct Player
{
    byte reserved0[0x38];
    int entityIndex;
    byte reserved1[0x21e4];
    u64 userId;
    byte reserved2[0x186b];
    bool muteRestricted;
};

struct PlayerView
{
    struct Methods
    {
        void* slots[170];
        Player* (*GetPlayer)(PlayerView*);
    }* methods;
};

struct CVar
{
    byte reserved[0x6c];
    int value;
};

struct Client
{
    struct Methods
    {
        void* slots[103];
        void (*PlaySound)(Client*, const char*);
    }* methods;
};

struct EngineClient
{
    struct Methods
    {
        void* slots[393];
        void (*MuteUser)(EngineClient*, u64);
    }* methods;
};

extern "C" CVar* volatile g_MuteRestrictedOverride_142337C58;
extern "C" Client* g_ClientSound_14D40B3B0;
extern "C" EngineClient* g_EngineClient_14D415040;
extern "C" void MutePlayerByIndex_1409A8250(int);

static FORCEINLINE bool PlayMuteFeedback(Player* player)
{
    if (player->muteRestricted && g_MuteRestrictedOverride_142337C58->value == 0)
    {
        g_ClientSound_14D40B3B0->methods->PlaySound(g_ClientSound_14D40B3B0, "Menu.Mute.Deny");
        return false;
    }
    g_ClientSound_14D40B3B0->methods->PlaySound(g_ClientSound_14D40B3B0, "UI_Menu_Accept");
    return true;
}
}

// @decomp va=0x1407727c0 symbol=Script_MutePlayer_1407727C0 status=cleaned name=Script_MutePlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_MutePlayer_1407727C0(PlayerView* view)
{
    Player* player;
    if (!view)
        player = nullptr;
    else
        player = view->methods->GetPlayer(view);
    if (!PlayMuteFeedback(player))
        return false;
    MutePlayerByIndex_1409A8250(player->entityIndex - 1);
    return true;
}

// @decomp va=0x1407728c0 symbol=Script_MuteUser_1407728C0 status=cleaned name=Script_MuteUser subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_MuteUser_1407728C0(PlayerView* view)
{
    Player* player;
    if (!view)
        player = nullptr;
    else
        player = view->methods->GetPlayer(view);
    if (!PlayMuteFeedback(player))
        return false;
    g_EngineClient_14D415040->methods->MuteUser(g_EngineClient_14D415040, player->userId);
    return true;
}
} // namespace src_u21

// --- Merged from ce4_script_replay.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_IsInReplay.
// ---------------------------------------------------------------------------

namespace
{
struct EngineClient
{
    struct Methods
    {
        void* prefix[253];
        bool (*IsPlayingDemo)(EngineClient*);
        void* reserved;
        bool (*IsPaused)(EngineClient*);
    }* methods;
};

struct Player;
struct EntitySlot
{
    Player* entity;
    unsigned serial;
    byte reserved[20];
};

union Handle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

extern "C" EngineClient* volatile g_EngineClient_14D415040;
extern "C" volatile Handle g_LocalPlayerHandle_14172E9CC;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" unsigned char LocalPlayer_IsInReplay_14066CE30(Player*);
}

// @decomp va=0x140772630 symbol=Script_IsInReplay_140772630 status=cleaned name=Script_IsInReplay subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_IsInReplay_140772630()
{
    EngineClient* engine = g_EngineClient_14D415040;
    if (engine->methods->IsPlayingDemo(engine))
    {
        engine = g_EngineClient_14D415040;
        if (!engine->methods->IsPaused(engine))
        {
            const int handle = g_LocalPlayerHandle_14172E9CC.value;
            if (handle == -1)
                return false;
            const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
            if (slot.serial == g_LocalPlayerHandle_14172E9CC.parts.serial)
            {
                Player* player = slot.entity;
                if (player)
                    return LocalPlayer_IsInReplay_14066CE30(player) != 0;
            }
        }
    }
    return false;
}
} // namespace src_u22

// --- Merged from ce4_subtitle_panel_destroy.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CSubtitlePanel::vfunc_37 (SubtitlePanel_Destroy).
// ---------------------------------------------------------------------------

namespace
{
struct SubtitlePanel
{
    byte reserved[0x2a0];
    void* entries;
    size_t allocated;
    intptr_t growSize;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Panel_Destroy_1404C3050(SubtitlePanel*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140746c80 symbol=SubtitlePanel_Destroy_140746C80 status=cleaned name=CSubtitlePanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE SubtitlePanel* SubtitlePanel_Destroy_140746C80(SubtitlePanel* panel, unsigned flags)
{
    if (panel->growSize >= 0)
    {
        if (panel->entries)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            allocator->methods->Free(allocator, panel->entries);
            panel->entries = nullptr;
        }
        panel->allocated = 0;
    }
    Panel_Destroy_1404C3050(panel);
    if (flags & 1)
        SizedDelete_14117FCF0(panel, 0x420);
    return panel;
}
} // namespace src_u23
