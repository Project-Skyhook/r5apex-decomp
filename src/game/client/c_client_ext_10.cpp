#include "game/client/weapon_viewmodel.h"
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "game/shared/script_class_registration.h"

// --- Merged from ce6_dialog_update_layout.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateDialogLayout.
// ---------------------------------------------------------------------------

namespace {
struct Frame;
struct Localize;
struct Surface;
struct PanelSurface;
struct Registry;
struct Footer;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
};
struct SurfaceMethods {
    void* pad00[0x1a8 / 8];
    void (*GetScreenSize)(Surface*, int*, int*);
    void* pad1b0[(0x2e8 - 0x1b0) / 8];
    void (*GetTextSize)(Surface*, int, const wchar_t*, int*, int*);
};
struct LocalizeMethods {
    void* pad00[0x58 / 8];
    const wchar_t* (*Find)(Localize*, const char*);
};
struct GeometryMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
    void* pad68[(0x270 - 0x68) / 8];
    Footer* (*Resolve)(PanelSurface*, void*, const char*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct Localize { LocalizeMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelSurface { GeometryMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Frame {
    FrameMethods* methods;
    byte pad008[0x41c - 8];
    int footerMode;
    byte pad420[0x458 - 0x420];
    int style;
    int titleFont;
    wchar_t title[256];
    int titleWidth;
    int titleHeight;
    int titleX;
    byte pad66c[0x678 - 0x66c];
    int tileWidth;
    int tileHeight;
    int height;
    int width;
    int tileColumns;
    int tileRows;
    int minimumColumns;
    int pinBottom;
    int pinLeft;
    int footerY;
    byte pad6a0[0x6c8 - 0x6a0];
    bool childrenPositioned;
    byte pad6c9[3];
    int buttonFont;
    bool showXboxIcon;
};
struct GameUI {
    byte pad000[0x328];
    int64 footer;
};
struct FooterPosition {
    byte pad00[0x3c];
    int x;
    int y;
    byte pad44[0xd8 - 0x44];
};
struct Footer {
    byte pad000[0x7a8];
    FooterPosition positions[3];
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Localize* g_Localize_14D40B388;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void Panel_SetBounds_1404C3930(Frame*, int, int, int, int);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);

static FORCEINLINE Footer* GetFooter(GameUI* ui) {
    if (!ui || ui->footer == -1)
        return nullptr;
    void* found = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, ui->footer);
    if (!found)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->Resolve(g_PanelSurface_14D40B358, found, g_ClientModule_167F4FAF0);
}
}

// @decomp va=0x140929960 symbol=UpdateDialogLayout_140929960 status=cleaned name=UpdateDialogLayout subsys=client_entities
extern "C" void UpdateDialogLayout_140929960(Frame* frame) {
    frame->childrenPositioned = false;
    Surface* drawSurface = g_Surface_14D40B3B0;
    const int font = frame->titleFont;
    int* measuredWidth = &frame->titleWidth;
    int* measuredHeight = &frame->titleHeight;
    SurfaceMethods* drawMethods = drawSurface->methods;
    drawMethods->GetTextSize(drawSurface, font, frame->title, measuredWidth, measuredHeight);
    const int minimum = frame->minimumColumns * frame->tileWidth;
    int& titleWidth = *measuredWidth;
    titleWidth = titleWidth > minimum ? titleWidth : minimum;
    if (titleWidth && frame->title[0]) {
        titleWidth += frame->titleX * 2;
    }
    if (frame->showXboxIcon) {
        const wchar_t* icon = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, "#GameUI_Icons_XboxButton");
        if (icon) {
            int iconWidth, iconHeight;
            g_Surface_14D40B3B0->methods->GetTextSize(g_Surface_14D40B3B0, frame->buttonFont, icon, &iconWidth, &iconHeight);
            titleWidth += frame->titleX + iconWidth;
        }
    }
    int screenWidth, screenHeight;
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int x, y;
    PanelSurface* surface = g_PanelSurface_14D40B358;
    GeometryMethods* methods = surface->methods;
    methods->GetPosition(surface, frame->methods->GetVPanel(frame), &x, &y);
    int width, height;
    surface = g_PanelSurface_14D40B358;
    methods = surface->methods;
    methods->GetSize(surface, frame->methods->GetVPanel(frame), &width, &height);

    const int title = titleWidth;
    const int tileWidth = frame->tileWidth;
    const int baseWidth = frame->tileColumns * tileWidth;
    const int tileHeight = frame->tileHeight;
    const int baseHeight = frame->tileRows * tileHeight;
    int panelWidth = title - (title % tileWidth);
    frame->width = baseWidth;
    frame->height = baseHeight;
    if (panelWidth && panelWidth < title)
        panelWidth += tileWidth;
    if (panelWidth < baseWidth) {
        panelWidth = baseWidth;
    } else if (frame->style != 4) {
        panelWidth += tileWidth;
    }
    const int panelHeight = title ? baseHeight + tileHeight : baseHeight;
    x = frame->pinLeft;
    y = screenHeight - frame->pinBottom - panelHeight;
    Panel_SetBounds_1404C3930(frame, x, y, panelWidth, panelHeight);
    if (Footer* footer = GetFooter(g_pGameUI_14D4DCFE8)) {
        const int footerY = frame->footerY + panelHeight + y;
        const int mode = frame->footerMode;
        int index;
        if (mode == 4)
            index = mode - 3;
        else
            index = mode == 3 ? 2 : 0;
        footer->positions[index].x = x;
        footer->positions[index].y = footerY;
        FooterPanel_UpdateLayout_14093E940(footer);
    }
}
} // namespace src_u0

// --- Merged from ce6_door_move.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DoorMover_Client::vfunc_108 (DoorMover_Move).
// ---------------------------------------------------------------------------

namespace
{
struct DoorMover
{
    struct Methods
    {
        void* reserved[259];
        void (*Move)(DoorMover*, float, void*, float);
    }* methods;
    byte pad[0x1434];
    int moveMode;
};

extern "C" int BaseMover_Move_1405F4D40(DoorMover*, float, void*, float);
extern "C" void DoorMover_FinishMove_140A16380(DoorMover*);
}

// @decomp va=0x14088eb70 symbol=DoorMover_Move status=cleaned name=DoorMover_Client::vfunc_108 subsys=client_entities
extern "C" DECOMP_NOINLINE int DoorMover_Move(DoorMover* door, float frameTime, void* movement, float fraction)
{
    if (door->moveMode == 3)
        door->methods->Move(door, frameTime, movement, fraction);
    int result = BaseMover_Move_1405F4D40(door, frameTime, movement, fraction);
    if (result)
        DoorMover_FinishMove_140A16380(door);
    return result;
}
} // namespace src_u1

// --- Merged from ce6_dropdown_flyout.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DropDown_GetFlyoutMenu.
// ---------------------------------------------------------------------------

namespace
{
struct Key;
struct Panel;
struct FlyoutMenu;

struct Button
{
    struct Methods
    {
        void* reserved[317];
        Key* (*GetCommand)(Button*);
    }* methods;
};

struct DropDown
{
    byte pad[0x2d8];
    Button* button;
    byte reserved[8];
    FlyoutMenu* menu;
};

extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" Panel* FindChild_1404C4E20(DropDown*, const char*);
extern "C" FlyoutMenu* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_FlyoutMenuType_14288DDB8[];
}

// @decomp va=0x14093af70 symbol=DropDown_GetFlyoutMenu status=cleaned name=DropDown_GetFlyoutMenu subsys=client_entities
extern "C" DECOMP_NOINLINE FlyoutMenu* DropDown_GetFlyoutMenu(DropDown* panel)
{
    if (!panel->menu)
    {
        if (panel->button && panel->button->methods->GetCommand(panel->button))
        {
            Key* key = panel->button->methods->GetCommand(panel->button);
            const char* command = GetString_140474AE0(key, "command", nullptr);
            panel->menu = DynamicCast_14119FA5C(
                FindChild_1404C4E20(panel, command), 0, g_PanelType_1428825B0, g_FlyoutMenuType_14288DDB8, 0);
        }
    }
    return panel->menu;
}
} // namespace src_u2

// --- Merged from ce6_dropdown_key_code.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::DropDownMenu::vfunc_128 (Dropdown_OnKeyCode).
// ---------------------------------------------------------------------------

namespace {
struct GameUI {
    byte pad000[0x34c];
    int inputSlot;
};
struct Dropdown {
    byte pad000[0x3f4];
    bool expanded;
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" void SelectAdjacent_14093AC20(Dropdown*, int);
extern "C" void Panel_OnKeyCode_1404C72B0(Dropdown*, int);

static FORCEINLINE int InputSlot(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) > 193)
        return 0;
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick / 32;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction / 4;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis / 12;
    return 0;
}

static FORCEINLINE int BaseKeyCode(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick % 32 + 115;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction % 4 + 243;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis % 12 + 259;
    return code;
}
}

// @decomp va=0x14093b3c0 symbol=Dropdown_OnKeyCode status=cleaned name=BaseModUI::DropDownMenu::vfunc_128 subsys=client_entities
extern "C" void Dropdown_OnKeyCode(Dropdown* panel, int code) {
    const int joystick = code - 115;
    const int inputSlot = InputSlot(code, joystick);
    const int baseCode = BaseKeyCode(code, joystick);
    if (inputSlot != g_pGameUI_14D4DCFE8->inputSlot || inputSlot < 0)
        return;
    switch (baseCode) {
    case 0x5b:
    case 0x78:
    case 0xf4:
    case 0x103:
    case 0x109:
        if (panel->expanded)
            return SelectAdjacent_14093AC20(panel, 0);
        break;
    case 0x59:
    case 0x77:
    case 0xf6:
    case 0x104:
    case 0x10a:
        if (panel->expanded)
            return SelectAdjacent_14093AC20(panel, 1);
        break;
    }
    Panel_OnKeyCode_1404C72B0(panel, code);
}
} // namespace src_u3

// --- Merged from ce6_flyout_init_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FlyoutMenu_Create.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods
{
    void* (*GetVPanel)(void*);
    void* reserved[89];
    void (*SetScheme)(void*, int);
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
        void* pad[13];
        u16 (*AllocateHandle)(VGui*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
struct Panel
{
    Methods* methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte data2[0x1cf];
    void* button;
    void* listener;
    void* first;
    void* last;
    void* current;
    char name[256];
    char command[260];
    int width, height;
    bool visible, pending, closing;
};
extern "C" void EditablePanel_Init_14049E5B0(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" Methods g_Methods_141489538;
extern "C" void* Create_140927130();
static bool g_MessagesRegistered_1696E9B0C;
static bool g_AnimationsRegistered_1696E9899;
static bool g_VariablesRegistered_1696E9B10;
}

// @decomp va=0x14093b610 symbol=FlyoutMenu_Create_14093B610 status=cleaned name=FlyoutMenu_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* FlyoutMenu_Create_14093B610()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x510));
    if (self)
    {
        EditablePanel_Init_14049E5B0(self, nullptr, nullptr);
        self->methods = &g_Methods_141489538;
        if (!g_MessagesRegistered_1696E9B0C)
        {
            g_MessagesRegistered_1696E9B0C = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "FlyoutMenu");
            entry->factory = Create_140927130;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
        }

        if (!g_AnimationsRegistered_1696E9899)
        {
            g_AnimationsRegistered_1696E9899 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "FlyoutMenu");
            entry->factory = Create_140927130;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
        }

        if (!g_VariablesRegistered_1696E9B10)
        {
            g_VariablesRegistered_1696E9B10 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "FlyoutMenu");
            entry->factory = Create_140927130;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
        }

        Enable_1404CDFD0(self, true);
        self->current = nullptr;
        self->button = nullptr;
        self->first = nullptr;
        self->last = nullptr;
        self->name[0] = 0;
        self->listener = nullptr;
        self->command[0] = 0;
        self->width = self->height = 0;
        self->visible = false;
        self->pending = false;
        self->closing = false;
        return self;
    }
    return nullptr;
}
} // namespace src_u4

// --- Merged from ce6_flyout_scheme.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::FlyoutMenu::vfunc_94 (FlyoutMenu_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
        void* reserved[23];
        const char* (*GetName)(Panel*);
        void* pad[13];
        void (*SetVisible)(Panel*, bool);
        void* unused[38];
        void (*SetInputEnabled)(Panel*, bool);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[2];
        void (*SetPos)(PanelSurface*, void*, int, int);
        void (*GetPos)(PanelSurface*, void*, int*, int*);
        void* pad[7];
        void (*SetSize)(PanelSurface*, void*, int, int);
        void (*GetSize)(PanelSurface*, void*, int*, int*);
        void* unused[20];
        int (*GetChildCount)(PanelSurface*, void*);
        void* (*GetChild)(PanelSurface*, void*, int);
        void* extra[43];
        Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
    }* methods;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_ButtonType_142883450[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int ChildCount(Panel* panel)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface)
    {
        auto* methods = surface->methods;
        return methods->GetChildCount(surface, panel->methods->GetVPanel(panel));
    }
    return 0;
}

static FORCEINLINE Panel* ChildAt(Panel* panel, int index)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    void* child = methods->GetChild(surface, panel->methods->GetVPanel(panel), index);
    return methods->ResolvePanel(surface, child, g_ClientModule_167F4FAF0);
}

static FORCEINLINE void QuerySize(Panel* panel, int* width, int* height)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    methods->GetSize(surface, panel->methods->GetVPanel(panel), width, height);
}

static FORCEINLINE void RefreshButtonPositions(Panel* panel)
{
    for (int index = 0; index < ChildCount(panel); ++index)
    {
        Panel* child = DynamicCast_14119FA5C(ChildAt(panel, index), 0, g_PanelType_1428825B0, g_ButtonType_142883450, 0);
        if (!child)
            continue;
        int x, y;
        PanelSurface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetPos(surface, child->methods->GetVPanel(child), &x, &y);
        surface = g_PanelSurface_14D40B358;
        methods = surface->methods;
        const int childY = y;
        const int childX = x;
        methods->SetPos(surface, child->methods->GetVPanel(child), childX, childY);
    }
}
}

// @decomp va=0x14093c0c0 symbol=FlyoutMenu_ApplySchemeSettings status=cleaned name=BaseModUI::FlyoutMenu::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_ApplySchemeSettings(Panel* panel, const void* scheme)
{
    if (scheme)
    {
        for (int index = 0; index < ChildCount(panel); ++index)
        {
            Panel* background = ChildAt(panel, index);
            if (!background || Compare_140466D30(background->methods->GetName(background), "PnlBackground"))
                continue;

            int backgroundWidth, backgroundHeight, menuWidth, menuHeight;
            QuerySize(background, &backgroundWidth, &backgroundHeight);
            QuerySize(panel, &menuWidth, &menuHeight);
            const int height = backgroundHeight;
            const int width = backgroundWidth;
            if (width != menuWidth || height != menuHeight)
            {
                PanelSurface* surface = g_PanelSurface_14D40B358;
                auto* methods = surface->methods;
                methods->SetSize(surface, panel->methods->GetVPanel(panel), width, height);
                RefreshButtonPositions(panel);
            }
            background->methods->SetVisible(background, false);
            break;
        }
    }
    panel->methods->SetInputEnabled(panel, true);
}
} // namespace src_u5

// --- Merged from ce6_flyout_settings.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::FlyoutMenu::vfunc_95 (FlyoutMenu_ApplySettings).
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Panel;
struct BuildGroup
{
    struct Methods
    {
        void* reserved[6];
        void (*ApplySettings)(BuildGroup*, Key*);
    }* methods;
};
struct Flyout
{
    struct Methods
    {
        void* reserved[239];
        void (*LoadControlSettings)(Flyout*, const char*, void*, void*, void*);
    }* methods;
    byte pad[0x278];
    BuildGroup* buildGroup;
    byte reserved[0x58];
    Panel* initialFocus;
    byte other[0x10];
    Panel* commandTarget;
    char resourceFile[256];
    char focusOverride[0x108];
    bool onlyActiveUser, expandUp;
    byte padding;
    bool standalonePositioning, directCommandTarget;
};
extern "C" void Panel_ApplySettings_1404CA510(Flyout*, Key*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" void CopyString_14047CBE0(char*, size_t, const char*);
extern "C" Panel* FindChild_1404C4D30(Flyout*, const char*, bool);

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x14093be70 symbol=FlyoutMenu_ApplySettings status=cleaned name=BaseModUI::FlyoutMenu::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_ApplySettings(Flyout* menu, Key* settings)
{
    Panel_ApplySettings_1404CA510(menu, settings);
    menu->buildGroup->methods->ApplySettings(menu->buildGroup, settings);
    const char* resource = GetString_140474AE0(settings, "ResourceFile", nullptr);
    if (resource)
    {
        CopyString_14047CBE0(menu->resourceFile, sizeof(menu->resourceFile), resource);
        menu->methods->LoadControlSettings(menu, resource, nullptr, nullptr, nullptr);
    }
    menu->commandTarget = nullptr;
    const char* focus = GetString_140474AE0(settings, "InitialFocus", nullptr);
    if (menu->focusOverride[0])
        focus = menu->focusOverride;
    if (focus && *focus)
        menu->initialFocus = FindChild_1404C4D30(menu, focus, false);

    menu->onlyActiveUser = GetInt(settings, "OnlyActiveUser") != 0;
    menu->expandUp = GetInt(settings, "ExpandUp") != 0;
    menu->standalonePositioning = GetInt(settings, "StandalonePositioning") != 0;
    menu->directCommandTarget = GetInt(settings, "DirectCommandTarget") != 0;
}
} // namespace src_u6

// --- Merged from ce6_footer_bitmap_paint.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CFooterBitmapButton::vfunc_134 (FooterBitmapButton_Paint).
// ---------------------------------------------------------------------------

namespace {
struct Button;
struct Geometry;
struct Surface;
struct GeometryMethods {
    void* pad00[3];
    void (*GetPosition)(Geometry*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(Geometry*, void*, int*, int*);
};
struct SurfaceMethods {
    void* pad00[0x68 / 8];
    void (*SetColor)(Surface*, uint32);
    void (*SetColorComponents)(Surface*, int, int, int, int);
    void* pad78[(0x98 - 0x78) / 8];
    void (*DrawOutline)(Surface*, int, int, int, int);
    void* padA0[(0x158 - 0xa0) / 8];
    void (*SetTexture)(Surface*, int);
    void* pad160;
    void (*DrawTexture)(Surface*, int, int, int, int);
};
struct ButtonMethods {
    void* (*GetVPanel)(Button*);
    void* pad08[(0x8d0 - 8) / 8];
    bool (*IsFocused)(Button*);
    bool (*IsPressed)(Button*);
};
struct Geometry { GeometryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
#pragma pack(push, 1)
struct Button {
    ButtonMethods* methods;
    byte pad008[0x46b - 8];
    uint32 defaultColor;
    uint32 focusColor;
    uint32 pressColor;
    byte pad477;
    int defaultTexture;
    int focusTexture;
    int pressTexture;
};
#pragma pack(pop)

extern "C" Geometry* g_PanelSurface_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14093de00 symbol=FooterBitmapButton_Paint status=cleaned name=CFooterBitmapButton::vfunc_134 subsys=client_entities
extern "C" void FooterBitmapButton_Paint(Button* button) {
    int x, y, width, height;
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->GetPosition(geometry, button->methods->GetVPanel(button), &x, &y);
    geometry = g_PanelSurface_14D40B358;
    methods = geometry->methods;
    methods->GetSize(geometry, button->methods->GetVPanel(button), &width, &height);
    g_Surface_14D40B3B0->methods->SetColorComponents(g_Surface_14D40B3B0, 255, 255, 255, 255);
    int texture;
    if (button->methods->IsPressed(button)) {
        texture = button->pressTexture;
    } else if (button->methods->IsFocused(button)) {
        texture = button->focusTexture;
    } else {
        texture = button->defaultTexture;
    }
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, texture);
    g_Surface_14D40B3B0->methods->DrawTexture(g_Surface_14D40B3B0, 0, 0, width, height);
    uint32 color;
    if (button->methods->IsPressed(button)) {
        color = button->pressColor;
    } else if (button->methods->IsFocused(button)) {
        color = button->focusColor;
    } else {
        color = button->defaultColor;
    }
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    g_Surface_14D40B3B0->methods->DrawOutline(g_Surface_14D40B3B0, 0, 0, width, height);
}
} // namespace src_u7

// --- Merged from ce6_footer_buffers.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FooterBuffers_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Allocator;
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocatorMethods* methods; };
struct Buffer {
    void* data;
    uint64 capacity;
    int64 allocationFlags;
    uint64 size;
};
struct FooterBuffers {
    Buffer buffers[6];
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void Clear(Buffer& buffer, uint64 empty) {
    buffer.size = empty;
    if (buffer.allocationFlags >= static_cast<int64>(empty)) {
        void* data = buffer.data;
        if (data) {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator) {
                allocator = GetAllocator_140462930();
                data = buffer.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
            buffer.data = nullptr;
        }
        buffer.capacity = empty;
    }
}
}

// @decomp va=0x14093e430 symbol=FooterBuffers_Destroy status=cleaned name=FooterBuffers_Destroy subsys=client_entities
extern "C" void FooterBuffers_Destroy(FooterBuffers* buffers) {
    const uint64 empty = 0;
    Clear(buffers->buffers[5], empty);
    Clear(buffers->buffers[4], empty);
    Clear(buffers->buffers[3], empty);
    Clear(buffers->buffers[2], empty);
    Clear(buffers->buffers[1], empty);
    Clear(buffers->buffers[0], empty);
}
} // namespace src_u8

// --- Merged from ce6_footer_close.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::CBaseModFooterPanel::vfunc_110 (FooterPanel_OnClose).
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Flyout;
struct Child;
struct InputContext;
struct Surface;
struct PanelRegistry;
struct PanelMethods {
    void* pad00[0x78 / 8];
    void (*SetEnabled)(Panel*, bool);
    void* pad80[(0x9e8 - 0x80) / 8];
    void (*SetFooterText)(Panel*, const char*);
};
struct ChildMethods {
    void* pad00[0x5d8 / 8];
    void (*Refresh)(Child*);
};
struct FlyoutMethods {
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct InputMethods {
    void* pad00[0x240 / 8];
    void (*SetCapture)(InputContext*, void*);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const void*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(PanelRegistry*, long long);
};
struct Panel {
    PanelMethods* methods;
    unsigned char pad008[0x3b8 - 8];
    Child* child;
    unsigned char pad3c0[0x418 - 0x3c0];
    int mode;
    unsigned char pad41c[0x6e8 - 0x41c];
    void* footerText;
};
struct Flyout {
    FlyoutMethods* methods;
    unsigned char pad008[0x2d8 - 8];
    Panel* owner;
};
struct Child { ChildMethods* methods; };
struct InputContext { InputMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelRegistry { RegistryMethods* methods; };
struct GameUI {
    unsigned char pad000[0x308];
    long long handles[5];
};
}
extern "C" InputContext g_InputContext_1422D0710;
extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" PanelRegistry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" const char* GetFooterText_140929BF0();
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" int GetMode_14092B210(void*);
extern "C" void Panel_OnClose_1404A7610(Panel*, int);

// @decomp va=0x14093fb00 symbol=FooterPanel_OnClose status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_110 subsys=client_entities
extern "C" void FooterPanel_OnClose(Panel* panel, int reason) {
    g_InputContext_1422D0710.methods->SetCapture(&g_InputContext_1422D0710, nullptr);
    if (panel->footerText) {
        const char* text = GetFooterText_140929BF0();
        panel->methods->SetFooterText(panel, text);
    }
    if (Flyout* flyout = g_ActiveFlyout_14D4DCFD8) {
        Panel* owner = flyout->owner;
        if (flyout->methods->IsOpen(flyout)) {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, owner);
        }
    }
    const int mode = panel->mode;
    if (GetMode_14092B210(g_pGameUI_14D4DCFE8) == mode) {
        panel->methods->SetEnabled(panel, false);
        if (Child* child = panel->child) {
            child->methods->Refresh(child);
        }
    }
    Panel_OnClose_1404A7610(panel, reason);
    const int activeMode = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    const long long handle = g_pGameUI_14D4DCFE8->handles[activeMode];
    if (handle != -1) {
        void* rawPanel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
        if (rawPanel) {
            Panel* footer = g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, rawPanel, g_Module_167F4FAF0);
            if (footer) {
                footer->methods->SetEnabled(footer, false);
                if (Child* child = footer->child) {
                    child->methods->Refresh(child);
                }
            }
        }
    }
}
} // namespace src_u9

// --- Merged from ce6_game_menu_closed.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: OnGameMenuPanelClosed.
// ---------------------------------------------------------------------------

namespace {
using PanelHandle = int64;
constexpr PanelHandle InvalidPanel = -1;
constexpr int FooterHandleIndex = 4;
struct Footer;
struct MenuPanel;
struct VGui;
struct Surface;
struct UISystem;

struct VGuiMethods {
    void* pad00[0x98 / 8];
    void* (*ResolveHandle)(VGui*, PanelHandle);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    void* (*ResolvePanel)(Surface*, void*, const char*);
};
struct UISystemMethods {
    void* pad00[4];
    bool (*IsActive)(UISystem*);
    void* pad28[2];
    void (*Deactivate)(UISystem*);
};
struct MenuMethods {
    void* pad00[0x130 / 8];
    void (*SetVisible)(MenuPanel*, bool);
    void* pad138[(0x240 - 0x138) / 8];
    void (*Activate)(MenuPanel*, void*, void*);
    void* pad248[(0x850 - 0x248) / 8];
    void (*Focus)(MenuPanel*);
    void* pad858[(0x9a8 - 0x858) / 8];
    void (*Refresh)(MenuPanel*);
};
struct MenuPanel { MenuMethods* methods; };
struct VGui { VGuiMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct UISystem { UISystemMethods* methods; };
struct GameUI {
    byte pad000[0x308];
    PanelHandle handles[5];
    int panelStack[7];
    byte pad34c[0x37b - 0x34c];
    bool closing;
};
struct Footer {
    byte pad000[0x714];
    int mode;
    byte pad718[0x7d8 - 0x718];
    void* primaryText;
    byte pad7e0[0x8b0 - 0x7e0];
    void* secondaryText;
};

extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" UISystem* g_UISystem_14D4EC358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" int g_MenuOpenCount_1647B5698;
extern "C" bool HasVisiblePanels_14092B0E0(GameUI*);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);
extern "C" void PurgePanelList_140786E60();

static FORCEINLINE void ClearMatchingPanel(int& index, int closedPanel) {
    if (index == closedPanel)
        index = 0;
}

template<class T>
static FORCEINLINE T* ResolvePanel(PanelHandle handle) {
    if (handle == InvalidPanel)
        return nullptr;
    void* raw = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
    if (!raw)
        return nullptr;
    return static_cast<T*>(g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, raw, g_ClientModule_167F4FAF0));
}
}

// @decomp va=0x14092b380 symbol=OnGameMenuPanelClosed status=cleaned name=OnGameMenuPanelClosed subsys=client_entities
extern "C" void OnGameMenuPanelClosed(GameUI* ui, int reason, int panel) {
    ui->handles[panel] = InvalidPanel;
    if (!ui->closing && reason > 2) {
        ClearMatchingPanel(ui->panelStack[0], panel);
        ClearMatchingPanel(ui->panelStack[1], panel);
        ClearMatchingPanel(ui->panelStack[2], panel);
        ClearMatchingPanel(ui->panelStack[3], panel);
        ClearMatchingPanel(ui->panelStack[4], panel);
        ClearMatchingPanel(ui->panelStack[5], panel);
        ClearMatchingPanel(ui->panelStack[6], panel);

        int remaining = 7;
        uintp position = reinterpret_cast<uintp>(ui->panelStack + 7);
        while (true) {
            const int available = remaining--;
            position -= sizeof(int);
            if (available <= 0)
                break;
            const int index = *reinterpret_cast<const int*>(position);
            if (!index)
                continue;
            MenuPanel* window = ResolvePanel<MenuPanel>(ui->handles[index]);
            if (!window)
                continue;

            if (Footer* footer = ResolvePanel<Footer>(ui->handles[FooterHandleIndex])) {
                int mode = remaining == 4 ? 1 : remaining == 3 ? 2 : 0;
                if (mode != footer->mode) {
                    footer->mode = mode;
                    FooterPanel_UpdateLayout_14093E940(footer);
                }
            }
            window->methods->Activate(window, nullptr, nullptr);
            window->methods->Refresh(window);
            window->methods->SetVisible(window, true);
            window->methods->Focus(window);
            break;
        }
    }

    if (!HasVisiblePanels_14092B0E0(ui)) {
        if (Footer* footer = ResolvePanel<Footer>(ui->handles[FooterHandleIndex])) {
            footer->primaryText = nullptr;
            FooterPanel_UpdateLayout_14093E940(footer);
            footer->secondaryText = nullptr;
            FooterPanel_UpdateLayout_14093E940(footer);
        }
        PurgePanelList_140786E60();
    }

    if (g_MenuOpenCount_1647B5698 <= 0 && !HasVisiblePanels_14092B0E0(ui) &&
        !g_UISystem_14D4EC358->methods->IsActive(g_UISystem_14D4EC358)) {
        g_UISystem_14D4EC358->methods->Deactivate(g_UISystem_14D4EC358);
    }
}
} // namespace src_u10

// --- Merged from ce6_get_mode.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetMode.
// ---------------------------------------------------------------------------

namespace {
struct ModePanel;
struct Surface;
struct PanelRegistry;

struct ModePanelMethods {
    void* pad00[0x138 / 8];
    bool (*IsOpen)(ModePanel*);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    ModePanel* (*ResolvePanel)(Surface*, void*, const void*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(PanelRegistry*, long long);
};

struct ModePanel { ModePanelMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelRegistry { RegistryMethods* methods; };
struct GameUI {
    unsigned char pad000[0x308];
    long long handles[5];
    int modes[7];
};
}

extern "C" PanelRegistry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];

// @decomp va=0x14092b210 symbol=GetMode_14092B210 status=cleaned name=GetMode subsys=client_entities
extern "C" int GetMode_14092B210(void* object) {
    GameUI* ui = static_cast<GameUI*>(object);
    const int* modes = ui->modes + 7;
    int index = 7;
    do {
        const int mode = *--modes;
        --index;
        if (mode != 0) {
            const long long handle = ui->handles[mode];
            if (handle != -1) {
                void* rawPanel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
                if (rawPanel) {
                    ModePanel* panel = g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, rawPanel, g_Module_167F4FAF0);
                    if (panel && panel->methods->IsOpen(panel)) {
                        return ui->modes[index];
                    }
                }
            }
        }
    } while (index > 0);
    return 0;
}
} // namespace src_u11

// --- Merged from ce6_grid_button_focus.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GridButton::vfunc_187 (GridButton_RequestFocus).
// ---------------------------------------------------------------------------

namespace {
struct Button;
struct KeyValues;
struct KeyValuesSystem;
struct Flyout;
struct FocusListener;
struct ButtonMethods {
    void* pad00[0x138 / 8];
    bool (*IsVisible)(Button*);
    void* pad140[(0x170 - 0x140) / 8];
    Button* (*GetParent)(Button*);
    void* pad178[(0x1c0 - 0x178) / 8];
    void (*Post)(Button*, KeyValues*);
    void* pad1c8[(0x1f8 - 0x1c8) / 8];
    bool (*IsEnabled)(Button*);
    void* pad200[(0x5d8 - 0x200) / 8];
    void (*RequestFocus)(Button*);
    void (*OnFocusLost)(Button*);
};
struct KeyValuesMethods {
    void* pad00;
    KeyValues* (*Allocate)(KeyValuesSystem*, size_t);
};
struct ListenerMethods {
    void (*OnSelected)(FocusListener*, Button*);
};
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct FocusListener { ListenerMethods* methods; };
struct Button {
    ButtonMethods* methods;
    byte pad008[0x18 - 8];
    int movement;
    byte pad01c[0x485 - 0x1c];
    bool focused;
    byte pad486[0x778 - 0x486];
    int index;
};
struct Flyout {
    byte pad000[0x2e8];
    Button* selected;
    FocusListener* listener;
};

extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues*, const char*, const char*, int);
extern "C" Button* PreviousButton_1404D3A90(Button*);
extern "C" Button* NextButton_1404D3930(Button*);
extern "C" void SetFocus_1404D3460(Button*);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_FlyoutType_14288DDB8[];
extern "C" Flyout* DynamicCast_14119FA5C(Button*, int, const void*, const void*, int);

}

// @decomp va=0x14092ecb0 symbol=GridButton_RequestFocus status=cleaned name=GridButton::vfunc_187 subsys=client_entities
extern "C" void GridButton_RequestFocus(Button* button) {
    const bool visible = button->methods->IsVisible(button);
    const int initialCount = 0;
    if (!visible && button->movement != 5) {
        KeyValues* message = g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, 0x50);
        if (message) {
            message = InitKeyValueInt_140472FB0(message, "ScrollToItem", "nIndex", button->index);
        } else {
            message = nullptr;
        }
        button->methods->Post(button, message);
    }
    if (!button->methods->IsEnabled(button)) {
        Button* replacement = button;
        int count = initialCount;
        if (button->movement) {
            do {
                replacement = PreviousButton_1404D3A90(replacement);
                if (!replacement)
                    return;
                if (replacement->methods->IsEnabled(replacement) && replacement->methods->IsVisible(replacement))
                    break;
                ++count;
                if (replacement == button)
                    return;
            } while (count < 1000);
        } else {
            do {
                replacement = NextButton_1404D3930(replacement);
                if (!replacement)
                    return;
                if (replacement->methods->IsEnabled(replacement) && replacement->methods->IsVisible(replacement))
                    break;
                ++count;
                if (replacement == button)
                    return;
            } while (count < 1000);
        }
        if (replacement != button) {
            button->methods->OnFocusLost(button);
            replacement->methods->RequestFocus(replacement);
        }
    } else {
        SetFocus_1404D3460(button);
        Button* parent = button->methods->GetParent(button);
        if (Flyout* flyout = DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_FlyoutType_14288DDB8, initialCount)) {
            FocusListener* listener = flyout->listener;
            flyout->selected = button;
            if (listener) {
                listener->methods->OnSelected(listener, button);
            }
        }
        button->focused = true;
    }
}
} // namespace src_u12

// --- Merged from ce6_grid_button_layout.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GridButton::vfunc_135 (GridButton_Layout).
// ---------------------------------------------------------------------------

namespace
{
struct RuiState
{
    u32 handle;
};

struct RuiInstance;
struct RuiSlot
{
    RuiInstance* instance;
    byte pad[0x20];
};

struct RuiLookup
{
    RuiInstance* instance;
    u64 flags;
};
struct Button
{
    struct Methods
    {
        void* reserved[240];
        void (*GetText)(Button*, char*, int);
    }* methods;
    byte pad[0x47d];
    bool layoutDirty;
    byte reserved[0xe];
    int layoutMode;
    byte data[0x238];
    RuiState rui;
    byte unused[0x8c];
    bool label;
};

extern "C" void RebuildGridLayout_1409495A0(Button*);
extern "C" bool EnsureRui_140937EF0(RuiState*, void*);
extern "C" RuiSlot g_RuiSlots_1646E4688[];
extern "C" void* (*g_RuiFindField_14D4109F0)(RuiLookup*, const char*, void*, byte);
extern "C" byte g_RuiStringPool[];
extern "C" const char* InternRuiString_1407A1BF0(void*, const char*);
extern "C" void ReleaseRuiString_1407A1D70(void*, const char*);
extern "C" void RefreshLabel_1404AE230(Button*);
extern "C" void UpdateRui_140937F80(RuiState*, Button*);

static FORCEINLINE void SetButtonText(Button* button, const char* text)
{
    if (!EnsureRui_140937EF0(&button->rui, button))
        return;
    const u32 handle = button->rui.handle;
    if (handle == 0xffffffff)
        return;
    RuiInstance* instance = g_RuiSlots_1646E4688[handle & 0xfff].instance;
    if (!instance)
        return;
    RuiLookup lookup = {instance};
    auto* output = static_cast<const char**>(g_RuiFindField_14D4109F0(&lookup, "buttonText", nullptr, 1));
    if (!output)
        return;

    static const char noStringMemory[] = "!!! OUT OF STRING MEM !!!";
    const char* value;
    if (!*text)
        value = noStringMemory + sizeof(noStringMemory) - 1;
    else
    {
        value = InternRuiString_1407A1BF0(g_RuiStringPool, text);
        if (!value)
            value = noStringMemory;
    }
    const char* previous = *output;
    if (reinterpret_cast<size_t>(previous) - reinterpret_cast<size_t>(noStringMemory) >= sizeof(noStringMemory))
        ReleaseRuiString_1407A1D70(g_RuiStringPool, previous);
    *output = value;
}
}

// @decomp va=0x140938d80 symbol=GridButton_Layout status=cleaned name=GridButton::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_Layout(Button* button)
{
    if (button->layoutMode == 3)
        RebuildGridLayout_1409495A0(button);
    button->layoutDirty = false;
    if (button->label)
    {
        char text[512];
        button->methods->GetText(button, text, sizeof(text));
        SetButtonText(button, text);
        RefreshLabel_1404AE230(button);
    }
    UpdateRui_140937F80(&button->rui, button);
}
} // namespace src_u13

// --- Merged from ce6_grid_keys.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GridButtonListPanel::vfunc_129 (GridList_OnKeyCodeTyped).
// ---------------------------------------------------------------------------

namespace GridKeyValuePair
{
struct System
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    union { void* value; int integer; };
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    Key* child;
    Key* chain;
    byte reservedTail[8];

    FORCEINLINE void Init(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};
static_assert(sizeof(Key) == 0x50, "KeyValues allocation size");
}
using namespace GridKeyValuePair;

namespace
{
struct GridList
{
    struct Methods
    {
        void* reserved[56];
        void (*PostActionSignal)(GridList*, Key*);
    }* methods;
    byte pad[0x2e8];
    int count;
    byte reserved[0x38];
    int columns;
    int selected;
};

struct KeyAllocator
{
    struct Methods
    {
        void* reserved;
        Key* (*Allocate)(KeyAllocator*, size_t);
    }* methods;
};

extern "C" void ButtonList_OnKeyCodeTyped_14049EA60(GridList*, int);
extern "C" void GridList_Select_1409304F0(GridList*, int);

static FORCEINLINE Key* NewSelectionChanged()
{
    auto* pool = reinterpret_cast<KeyAllocator*>(g_KeyValues_141F105C0);
    Key* key = pool->methods->Allocate(pool, sizeof(Key));
    if (key)
    {
        key->Init("ButtonSelectionChanged");
        return key;
    }
    return nullptr;
}
}

// @decomp va=0x140930700 symbol=GridList_OnKeyCodeTyped status=cleaned name=GridButtonListPanel::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridList_OnKeyCodeTyped(GridList* list, int key)
{
    if (static_cast<unsigned>(key) - 88 > 3)
    {
        ButtonList_OnKeyCodeTyped_14049EA60(list, key);
        return;
    }

    int next = list->selected;
    if (next == -1)
        return;

    if (key == 88)
        next -= list->columns;
    else if (key == 90)
        next += list->columns;
    else if (key == 89)
        --next;
    else if (key == 91)
        ++next;

    const int columns = list->columns;
    const int count = list->count;
    unsigned roundedCount;
    _addcarry_u32(0, count - 1, columns, &roundedCount);
    const int lastRow = static_cast<int>(roundedCount) / columns - 1;
    if (next / columns >= lastRow && next >= count)
        next = count - 1;
    if (next < 0 || next >= count)
        return;

    GridList_Select_1409304F0(list, next);
    list->methods->PostActionSignal(list, NewSelectionChanged());
}
} // namespace src_u14

// --- Merged from ce6_menu_init_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DropDownMenu_Create.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods
{
    void* (*GetVPanel)(void*);
    void* reserved[89];
    void (*SetScheme)(void*, int);
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
        void* pad[13];
        u16 (*AllocateHandle)(VGui*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
struct Panel
{
    Methods* methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte data2[0x1cf];
    void* button;
    void* item;
    void* menu;
    char name[260];
    bool enabled;
    bool selected;
    void* listener;
};
extern "C" void EditablePanel_Init_14049E5B0(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" Methods g_Methods_141483838;
extern "C" void* Create_14093A870();
static bool g_MessagesRegistered_1696E99D0;
static bool g_AnimationsRegistered_1696E98CD;
static bool g_VariablesRegistered_1696E9B82;
}

// @decomp va=0x14093a880 symbol=DropDownMenu_Create_14093A880 status=cleaned name=DropDownMenu_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* DropDownMenu_Create_14093A880()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x400));
    if (self)
    {
        EditablePanel_Init_14049E5B0(self, nullptr, nullptr);
        self->methods = &g_Methods_141483838;
        if (!g_MessagesRegistered_1696E99D0)
        {
            g_MessagesRegistered_1696E99D0 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
        }

        if (!g_AnimationsRegistered_1696E98CD)
        {
            g_AnimationsRegistered_1696E98CD = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
        }

        if (!g_VariablesRegistered_1696E9B82)
        {
            g_VariablesRegistered_1696E9B82 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
        }

        Enable_1404CDFD0(self, true);
        self->button = nullptr;
        self->menu = nullptr;
        self->item = nullptr;
        self->name[0] = 0;
        self->options |= 8;
        self->listener = nullptr;
        self->enabled = true;
        self->selected = false;
        return self;
    }
    return nullptr;
}
} // namespace src_u15

// --- Merged from ce6_precache_weapon_info_assets.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: PrecacheWeaponInfoAssets.
// ---------------------------------------------------------------------------

namespace {
struct WeaponInfo;
struct AssetEntry {
    byte pad00[0x11];
    byte flags;
    byte pad12[2];
    uint16 offset;
    byte pad16[0xa];
};
struct ModSlot {
    byte bytes[8];
};
struct PackedModSlot {
    ModSlot data;
    bool present;
    byte pad009;
};
struct WeaponInfo {
    byte pad000[4];
    bool precached;
    byte pad005[0x6e4 - 5];
    char names[0xc04];
    byte fields[0x2438 - 0x12e8];
    ModSlot mods[(0x4538 - 0x2438) / 8];
    uint32 modCount;
    byte pad453c[4];
    PackedModSlot specialMods[3];
};
struct ModelInfo;
struct ResourceSystem;
struct ModelMethods {
    void* pad00[2];
    int (*Precache)(ModelInfo*, const char*);
};
struct ResourceMethods {
    void* pad00[8];
    void (*Precache)(ResourceSystem*, void*, const char*, int, void*);
};
struct ModelInfo { ModelMethods* methods; };
struct ResourceSystem { ResourceMethods* methods; };
extern "C" const byte g_WeaponAssets_164C68DA0[];
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" ResourceSystem* g_ResourceSystem_14D414768;
extern "C" void PrecacheOther_1405B9410(const char*);
extern "C" void PrecacheWeaponMod_1408EA030(WeaponInfo*, ModSlot*);
extern "C" void LinkWeaponMod_1408E9F90(WeaponInfo*, ModSlot*);

static FORCEINLINE const AssetEntry& AssetAt(const byte* table, uintp offset) {
    return *reinterpret_cast<const AssetEntry*>(table + offset);
}
}

// @decomp va=0x1408ea130 symbol=PrecacheWeaponInfoAssets status=cleaned name=PrecacheWeaponInfoAssets subsys=client_entities
extern "C" void PrecacheWeaponInfoAssets(WeaponInfo* weapon) {
    if (weapon->precached)
        return;
    const byte* table = g_WeaponAssets_164C68DA0;
    const int64 zero = 0;
    uintp offset = 0x74c0;
    do {
        const AssetEntry& asset = AssetAt(table, offset);
        const char* name = *reinterpret_cast<const char* const*>(weapon->fields + asset.offset);
        if (*name == zero) {
            offset += sizeof(AssetEntry);
            continue;
        }
        const byte flags = asset.flags;
        if (flags & 4) {
            PrecacheOther_1405B9410(name);
        } else if (flags & 8) {
            g_ResourceSystem_14D414768->methods->Precache(g_ResourceSystem_14D414768, nullptr, name, -1, nullptr);
        } else if (flags & 16) {
            g_ModelInfo_14D413E20->methods->Precache(g_ModelInfo_14D413E20, name);
        }
        offset += sizeof(AssetEntry);
    } while (offset < 0x7b00);

    if (weapon->specialMods[0].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[0].data);
    if (weapon->specialMods[1].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[1].data);
    if (weapon->specialMods[2].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[2].data);
    for (uint32 index = zero; index < weapon->modCount; ++index)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->mods[index]);

    for (uintp modelOffset = 0x7460; modelOffset <= 0x74a0; modelOffset += sizeof(AssetEntry)) {
        const AssetEntry& asset = AssetAt(table, modelOffset);
        const uint16 nameOffset = *reinterpret_cast<const uint16*>(weapon->fields + asset.offset);
        if (nameOffset)
            g_ModelInfo_14D413E20->methods->Precache(g_ModelInfo_14D413E20, weapon->names + nameOffset);
    }

    if (weapon->specialMods[0].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[0].data);
    if (weapon->specialMods[1].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[1].data);
    if (weapon->specialMods[2].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[2].data);
    for (uint32 index = zero; index < weapon->modCount; ++index)
        LinkWeaponMod_1408E9F90(weapon, &weapon->mods[index]);
    weapon->precached = true;
}
} // namespace src_u16

// --- Merged from ce6_rui_field_values.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RuiField_SetString, RuiField_SetFloat, RuiField_SetInt, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct RuiState
{
    u32 handle;
};

struct RuiInstance;
struct RuiSlot
{
    RuiInstance* instance;
    byte reserved[0x20];
};

struct RuiLookup
{
    RuiInstance* instance;
    u64 flags;
};

extern "C" bool EnsureRui_140937EF0(RuiState*, void*);
extern "C" RuiSlot g_RuiSlots_1646E4688[];
extern "C" void* (*g_RuiFindField_14D4109F0)(RuiLookup*, const char*, void*, byte);
extern "C" void SetString_14071C3C0(void*, const char*);

template<class Value, byte Type>
static FORCEINLINE Value* FindField(RuiState* state, void* panel, const char* name)
{
    if (!EnsureRui_140937EF0(state, panel))
        return nullptr;
    const u32 handle = state->handle;
    if (handle == 0xffffffff)
        return nullptr;
    RuiInstance* instance = g_RuiSlots_1646E4688[handle & 0xfff].instance;
    if (!instance)
        return nullptr;

    RuiLookup lookup = {instance};
    return static_cast<Value*>(g_RuiFindField_14D4109F0(&lookup, name, nullptr, Type));
}
}

// @decomp va=0x1409386a0 symbol=RuiField_SetString status=cleaned name=RuiField_SetString subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetString(RuiState* state, void* panel, const char* name, const char* value)
{
    if (void* field = FindField<void, 1>(state, panel, name))
        SetString_14071C3C0(field, value);
}

// @decomp va=0x140938730 symbol=RuiField_SetFloat status=cleaned name=RuiField_SetFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetFloat(RuiState* state, void* panel, const char* name, float value)
{
    if (float* field = FindField<float, 5>(state, panel, name))
        *field = value;
}

// @decomp va=0x1409387b0 symbol=RuiField_SetInt status=cleaned name=RuiField_SetInt subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetInt(RuiState* state, void* panel, const char* name, int value)
{
    if (int* field = FindField<int, 4>(state, panel, name))
        *field = value;
}

// @decomp va=0x140938830 symbol=RuiField_SetBool status=cleaned name=RuiField_SetBool subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetBool(RuiState* state, void* panel, const char* name, bool value)
{
    if (bool* field = FindField<bool, 3>(state, panel, name))
        *field = value;
}
} // namespace src_u17

// --- Merged from ce6_rui_panel_scheme.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RuiPanel::vfunc_94 (RuiPanel_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[57];
        void (*SetCursorPriority)(PanelSurface*, void*, int);
    }* methods;
};

struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResource)(Scheme*, const char*);
    }* methods;
};

extern "C" void Panel_ApplySchemeSettings_1404C98C0(Panel*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" PanelSurface* g_PanelSurface_14D40B358;
}

// @decomp va=0x140938b50 symbol=RuiPanel_ApplySchemeSettings status=cleaned name=RuiPanel::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiPanel_ApplySchemeSettings(Panel* panel, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(panel, scheme);
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    int priority = ParseInt_1411ADD80(scheme->methods->GetResource(scheme, "RuiPanel.CursorPriority"));
    methods->SetCursorPriority(surface, panel->methods->GetVPanel(panel), priority);
}
} // namespace src_u18

// --- Merged from ce6_rui_scrollbar_scheme.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: vgui::RuiScrollBar::vfunc_94 (RuiScrollBar_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct ScrollBar;
struct Scheme;
struct AxisControl
{
    struct Methods
    {
        void* reserved[241];
        bool (*IsVertical)(AxisControl*);
    }* methods;
};

struct ScrollBar
{
    struct Methods
    {
        void* (*GetVPanel)(ScrollBar*);
        void* reserved[25];
        int (*GetScheme)(ScrollBar*);
        bool (*IsProportional)(ScrollBar*);
    }* methods;
    byte pad[0x278];
    AxisControl* control;
};

struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResource)(Scheme*, const char*);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[11];
        void (*SetSize)(PanelSurface*, void*, int, int);
        void (*GetSize)(PanelSurface*, void*, int*, int*);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* reserved[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void Panel_ApplySchemeSettings_1404C98C0(ScrollBar*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int W13P_Panel_GetTall(ScrollBar*);
extern "C" void W13P_Panel_SetSize(ScrollBar*, int, int);
}

// @decomp va=0x140939560 symbol=RuiScrollBar_ApplySchemeSettings status=cleaned name=vgui::RuiScrollBar::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_ApplySchemeSettings(ScrollBar* bar, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(bar, scheme);
    const char* text = scheme->methods->GetResource(scheme, "ScrollBar.Wide");
    if (!text)
        return;
    int thickness = ParseInt_1411ADD80(text);
    if (bar->methods->IsProportional(bar))
    {
        SchemeManager* manager = g_SchemeManager_14D40B3A8;
        auto* methods = manager->methods;
        thickness = methods->Scale(manager, bar->methods->GetScheme(bar), thickness);
    }

    if (bar->control == nullptr || !bar->control->methods->IsVertical(bar->control))
    {
        int width, height;
        PanelSurface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetSize(surface, bar->methods->GetVPanel(bar), &width, &height);
        surface = g_PanelSurface_14D40B358;
        methods = surface->methods;
        const int updatedWidth = width;
        methods->SetSize(surface, bar->methods->GetVPanel(bar), updatedWidth, thickness);
    }
    else
        return W13P_Panel_SetSize(bar, thickness, W13P_Panel_GetTall(bar));
}
} // namespace src_u19

// --- Merged from ce6_script_proxy_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_RegisterClientFirstPersonProxyClassFuncs.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_ProxyDescriptor;
extern "C" Descriptor g_BaseEntityDescriptor;
extern "C" bool g_ProxyRegistered;
extern "C" void HideProxy_140A1D970();
extern "C" void ShowProxy_140A1D920();

static DECOMP_FORCEINLINE void InitializeEntry(Entry& initial)
{
    initial.storage = nullptr;
    initial.capacity = 0;
    initial.growSize = 0;
    initial.count = 0;
    initial.native = nullptr;
    initial.help = nullptr;
    initial.returnType = nullptr;
    initial.params = nullptr;
    initial.flags = 1;
    initial.optional = false;
    initial.type = 33;
    initial.signature = nullptr;
    initial.code = 0;
}

static DECOMP_FORCEINLINE s64 Append()
{
    Descriptor& desc = g_ProxyDescriptor;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            capacity = required - 1;
            capacity -= capacity % grow;
            _addcarry_u64(0, capacity, grow, &result);
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 1;
            if (capacity < required)
            {
                do { capacity *= 2; } while (capacity < required);
                _ReadWriteBarrier();
            }
        }

        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        desc.capacity = capacity;
        if (desc.entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Realloc(desc.entries, desc.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = desc.capacity * sizeof(Entry);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
        }
    }

    ++desc.count;
    InitializeEntry(desc.entries[index]);
    return index;
}

template<bool First>
static DECOMP_FORCEINLINE void RegisterMethod(const char* name, const char* native, Method method)
{
    s64 index = Append();
    Entry& entry = g_ProxyDescriptor.entries[index];
    entry.name = name;
    entry.native = native;
    if (First)
        entry.callback = reinterpret_cast<void*>(method);
    entry.help = "";
    entry.signature = nullptr;
    entry.code = 0;
    entry.type = 0;
    entry.optional = false;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    if (!First)
        entry.callback = reinterpret_cast<void*>(method);
}
}

// @decomp va=0x1409c8430 symbol=Script_RegisterClientFirstPersonProxyClassFuncs status=cleaned name=Script_RegisterClientFirstPersonProxyClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_RegisterClientFirstPersonProxyClassFuncs()
{
    if (g_ProxyRegistered)
        return;
    g_ProxyRegistered = true;
    g_ProxyDescriptor.name = "C_FirstPersonProxy";
    g_ProxyDescriptor.native = "C_FirstPersonProxy";
    g_ProxyDescriptor.parent = &g_BaseEntityDescriptor;
    g_ProxyDescriptor.description = "";
    g_ProxyDescriptor.next = nullptr;
    RegisterMethod<true>("HideFirstPersonProxy", "Hide", HideProxy_140A1D970);
    RegisterMethod<false>("ShowFirstPersonProxy", "Show", ShowProxy_140A1D920);
}
} // namespace src_u20

// --- Merged from ce6_script_weapon_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_RegisterClientWeaponClassFuncs.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptClasses;
using Method = void (*)();
struct MemberFunction
{
    Method method;
    int adjustment;
};

static FORCEINLINE MemberFunction MakeMethod(Method target)
{
    return {target, 0};
}

static FORCEINLINE MemberFunction CopyMethod(const MemberFunction& method)
{
    return method;
}

using Binder = void (*)(Entry*, void*, MemberFunction);

extern "C" int Append_140697E40(Entry** list);
extern "C" Descriptor g_Class_142342DD0;
extern "C" Descriptor g_Class_141F2E810;
extern "C" bool g_Registered_16A30014C;

extern "C" void Bind_140317360(Entry*, void*, MemberFunction);
extern "C" void Bind_1406981B0(Entry*, void*, MemberFunction);
extern "C" void Bind_140698290(Entry*, void*, MemberFunction);
extern "C" void Bind_140698D50(Entry*, void*, MemberFunction);
extern "C" void Bind_140698E30(Entry*, void*, MemberFunction);
extern "C" void Bind_140698EA0(Entry*, void*, MemberFunction);
extern "C" void Bind_140698F10(Entry*, void*, MemberFunction);
extern "C" void Bind_1406993D0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406995A0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406997E0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699C20(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A050(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B980(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BF00(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C2C0(Entry*, void*, MemberFunction);
extern "C" void Bind_1407A3AD0(Entry*, void*, MemberFunction);
extern "C" void Bind_1407A6960(Entry*, void*, MemberFunction);
extern "C" void Bind_1408F3A60(Entry*, void*, MemberFunction);
extern "C" void Bind_140A61830(Entry*, void*, MemberFunction);
extern "C" void Bind_140A619A0(Entry*, void*, MemberFunction);
extern "C" void Bind_140A61C80(Entry*, void*, MemberFunction);
extern "C" void Bind_140A61D20(Entry*, void*, MemberFunction);
extern "C" void Bind_140A61DC0(Entry*, void*, MemberFunction);
extern "C" void Bind_140A621D0(Entry*, void*, MemberFunction);
extern "C" void Bind_140A62270(Entry*, void*, MemberFunction);

extern "C" void Method_1401B3280();
extern "C" void Method_1405F9ED0();
extern "C" void Method_14069F220();
extern "C" void Method_14069F620();
extern "C" void Method_1406A5FB0();
extern "C" void Method_1406AD250();
extern "C" void Method_1406B0840();
extern "C" void Method_1406B23F0();
extern "C" void Method_1409E4E20();
extern "C" void Method_140A1CBD0();
extern "C" void Method_140A1CF90();
extern "C" void Method_140A39DB0();
extern "C" void Method_140A39F60();
extern "C" void Method_140A3A140();
extern "C" void Method_140A3C220();
extern "C" void Method_140A3C4B0();
extern "C" void Method_140A3C580();
extern "C" void Method_140A3CF80();
extern "C" void Method_140A3D560();
extern "C" void Method_140A3D580();
extern "C" void Method_140A3E560();
extern "C" void Method_140A41170();
extern "C" void Method_140A436C0();
extern "C" void Method_140A4D740();
extern "C" void Method_140A4D750();
extern "C" void Method_140A4DE90();
extern "C" void Method_140A4E4E0();
extern "C" void Method_140A4E630();
extern "C" void Method_140A4EA30();
extern "C" void Method_140A4EAB0();
extern "C" void Method_140A4EB30();
extern "C" void Method_140A4F6A0();
extern "C" void Method_140A50080();
extern "C" void Method_140A500F0();
extern "C" void Method_140A50480();
extern "C" void Method_140A50490();
extern "C" void Method_140A504A0();
extern "C" void Method_140A504F0();
extern "C" void Method_140A50540();
extern "C" void Method_140A50600();
extern "C" void Method_140A50B00();
extern "C" void Method_140A50BB0();
extern "C" void Method_140A50C10();
extern "C" void Method_140A50C30();
extern "C" void Method_140A50D20();
extern "C" void Method_140A50D70();
extern "C" void Method_140A54FA0();
extern "C" void Method_140A55430();
extern "C" void Method_140A55790();
extern "C" void Method_140A55800();
extern "C" void Method_140A55820();
extern "C" void Method_140A55950();
extern "C" void Method_140A55980();
extern "C" void Method_140A587F0();
extern "C" void Method_140A58850();
extern "C" void Method_140A58960();
extern "C" void Method_140A58A70();
extern "C" void Method_140A58EF0();
extern "C" void Method_140A5A9F0();
extern "C" void Method_140A5AA90();
extern "C" void Method_140A5AB20();
extern "C" void Method_140A5B020();
extern "C" void Method_140A5B150();
extern "C" void Method_140A5C4C0();
extern "C" void Method_140A5C770();
extern "C" void Method_140A5C7E0();
extern "C" void Method_140A5C830();
extern "C" void Method_140A5C870();
extern "C" void Method_140A61780();
extern "C" void Method_140A617D0();
extern "C" void Method_140A61900();
extern "C" void Method_140A61950();
extern "C" void Method_140A61AA0();
extern "C" void Method_140A61AF0();
extern "C" void Method_140A61B40();
extern "C" void Method_140A61B90();
extern "C" void Method_140A61BE0();
extern "C" void Method_140A61C30();
extern "C" void Method_140A61E60();
extern "C" void Method_140A61EB0();
extern "C" void Method_140A61F00();
extern "C" void Method_140A61F50();
extern "C" void Method_140A61FA0();
extern "C" void Method_140A61FF0();
extern "C" void Method_140A62040();
extern "C" void Method_140A62090();
extern "C" void Method_140A620E0();
extern "C" void Method_140A62130();
extern "C" void Method_140A62180();
extern "C" void Method_140A62370();
extern "C" void Method_140A623C0();
extern "C" void Method_140A62470();
extern "C" void Method_140A624E0();
extern "C" void Method_140A62550();
extern "C" void Method_140A625C0();
extern "C" void Method_140A62650();
extern "C" void Method_140A626B0();
extern "C" void Method_140A62770();
extern "C" void Method_140A62830();
extern "C" void Method_140A62880();
extern "C" void Method_140A628E0();
extern "C" void Method_140A62960();
extern "C" void Method_140A629D0();
extern "C" void Method_140A62A20();
extern "C" void Method_140A62A70();
extern "C" void Method_140A62AD0();
extern "C" void Method_140A62B80();
extern "C" void Method_140A62BF0();
extern "C" void Method_140A62CA0();
extern "C" void Method_140A62D10();
extern "C" void Method_140A62DC0();
extern "C" void Method_140A62E30();
extern "C" void Method_140A62EA0();
extern "C" void Method_140A62F00();
extern "C" void Method_140A62F70();
extern "C" void Method_140A63020();
extern "C" void Method_140A630D0();
extern "C" void Method_140A63180();
extern "C" void Method_140A63230();
extern "C" void Method_140A63290();
extern "C" void Method_140A632F0();
extern "C" void Method_140A633A0();
extern "C" void Method_140A63450();
extern "C" void Method_140A634C0();
extern "C" void Method_140A63570();
extern "C" void Method_140A63620();
extern "C" void Method_140A636D0();
extern "C" void Method_140A63720();
extern "C" void Method_140A63770();
extern "C" void Method_140A63820();
extern "C" void Method_140A638D0();
extern "C" void Method_140A63980();
extern "C" void Method_140A639E0();
extern "C" void Method_140A63AD0();
extern "C" void Method_140A63BC0();
extern "C" void Method_140A63C20();
extern "C" void Method_140A63CD0();
extern "C" void Method_140A63D80();
extern "C" void Method_140A63E10();
extern "C" void Method_140A63EA0();
extern "C" void Method_140A63F30();
extern "C" void Method_140A63FE0();
extern "C" void Method_140A64090();
extern "C" void Method_140A64150();
extern "C" void Method_140A641B0();
extern "C" void Method_140A64210();
extern "C" void Method_140A642C0();
extern "C" void Method_140A64370();
extern "C" void Method_140A643D0();
extern "C" void Method_140A64480();
extern "C" void Method_140A64530();
extern "C" void Method_140A64590();
extern "C" void Method_140A645F0();
extern "C" void Method_140A64680();
extern "C" void Method_140A64730();
extern "C" void Method_140A647A0();
extern "C" void Method_140A64850();
extern "C" void Method_140A64900();
extern "C" void Method_140A64950();
extern "C" void Method_140A649C0();
extern "C" void Method_140A64A70();
extern "C" void Method_140A64B20();
extern "C" void Method_140A64B80();
extern "C" void Method_140A64BD0();
extern "C" void Method_140A64CB0();
extern "C" void Method_140A64D10();
extern "C" void Method_140A64D70();
extern "C" void Method_140A64DD0();
extern "C" void Method_140A64E80();
extern "C" void Method_140A64EF0();
extern "C" void Method_140A64F50();
extern "C" void Method_140A64FB0();
extern "C" void Method_140A65020();
extern "C" void Method_140A65080();
extern "C" void Method_140A650D0();
extern "C" void Method_140A65180();
extern "C" void Method_140A65230();
extern "C" void Method_140A652C0();
extern "C" void Method_140A65370();
extern "C" void Method_140A65420();
extern "C" void Method_140A65480();
extern "C" void Method_140A654E0();
extern "C" void Method_140A655B0();
extern "C" void Method_140A65630();
extern "C" void Method_140A65700();
extern "C" void Method_140A65780();
extern "C" void Method_140A65810();
extern "C" void Method_140A65920();
extern "C" void Method_140A65990();
extern "C" void Method_140A65A60();
extern "C" void Method_140A65AB0();
extern "C" void Method_140A65B40();
extern "C" void Method_140A65C10();
extern "C" void Method_140A65CC0();
extern "C" void Method_140A65D70();
extern "C" void Method_140A65DC0();
extern "C" void Method_140A65E20();
extern "C" void Method_140A65E80();
extern "C" void Method_140A65EE0();
extern "C" void Method_140A65F40();
extern "C" void Method_140A65FA0();
extern "C" void Method_140A66000();
extern "C" void Method_140A660B0();
extern "C" void Method_140A66130();
extern "C" void Method_140A661D0();
extern "C" void Method_140A662A0();
extern "C" void Method_140A66310();
extern "C" void Method_140A66360();
extern "C" void Method_140A66420();
extern "C" void Method_140A664D0();
extern "C" void Method_140A66580();
extern "C" void Method_140A66630();
extern "C" void Method_140A66690();
extern "C" void Method_140A66740();
extern "C" void Method_140A667F0();
extern "C" void Method_140A668A0();
extern "C" void Method_140A66910();
extern "C" void Method_140A66980();
extern "C" void Method_140A66A30();
extern "C" void Method_140A66AE0();
extern "C" void Method_140A66B90();
extern "C" void Method_140A66BF0();
extern "C" void Method_140A66C50();
extern "C" void Method_140A66D00();
extern "C" void Method_140A66D60();
extern "C" void Method_140A66DC0();
extern "C" void Method_140A66E20();
extern "C" void Method_140A66E80();
extern "C" void Method_140A66EF0();
extern "C" void Method_140A66FA0();
extern "C" void Method_140A67010();
extern "C" void Method_140A670C0();
extern "C" void Method_140A67110();
extern "C" void Method_140A67180();
extern "C" void Method_140A671D0();
extern "C" void Method_140A67230();
extern "C" void Method_140A672B0();
extern "C" void Method_140A67370();
extern "C" void Method_140A67430();
extern "C" void Method_140A674E0();
extern "C" void Method_140A67590();
extern "C" void Method_140A675F0();
extern "C" void Method_140A676A0();
extern "C" void Method_140A67700();
extern "C" void Method_140A67770();
extern "C" void Method_140A677E0();
extern "C" void Method_140A67850();
extern "C" void Method_140A67900();
extern "C" void Method_140A67990();
extern "C" void Method_140A67A40();
extern "C" void Method_140A67AF0();
extern "C" void Method_140A67B40();
extern "C" void Method_140A67BD0();
extern "C" void Method_140A67C40();
extern "C" void Method_140A67CF0();
extern "C" void Method_140A67D60();
extern "C" void Method_140A67DD0();
extern "C" void Method_140A67E50();
extern "C" void Method_140A67F20();
extern "C" void Method_140A67F80();
extern "C" void Method_140A68010();
extern "C" void Method_140A68070();
extern "C" void Method_140A680D0();
extern "C" void Method_140A68140();
extern "C" void Method_140A681A0();
extern "C" void Method_140A68200();
extern "C" void Method_140A682D0();
extern "C" void Method_140A683A0();
extern "C" void Method_140A68400();
extern "C" void Method_140A684C0();
extern "C" void Method_140A68580();
extern "C" void Method_140A685E0();
extern "C" void Method_140A68670();

static DECOMP_FORCEINLINE void AddMethod(Entry*& list, const char* name, const char* native,
                                          const char* help, Method callback, int type,
                                          Binder bind = nullptr, Method target = nullptr,
                                          const char* result = nullptr, const char* params = nullptr,
                                          const char* signature = nullptr, int count = 0)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.signature = const_cast<char*>(signature);
    e.code = 0;
    e.optional = 0;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.paramCount = count;
    if (bind)
        bind(&e, nullptr, CopyMethod(CopyMethod(CopyMethod(MakeMethod(target)))));
    else
        e.type = type;
    e.callback = reinterpret_cast<void*>(callback);
}

static DECOMP_FORCEINLINE void AddTypedMethod(Entry*& list, const char* name, const char* native,
                                               const char* help, Method callback,
                                               const char* result, const char* params)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.flags = 0;
    e.paramCount = 0;
    e.callback = reinterpret_cast<void*>(callback);
}
}

// @decomp va=0x140a2ed50 symbol=Script_RegisterClientWeaponClassFuncs status=cleaned name=Script_RegisterClientWeaponClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientWeaponClassFuncs()
{
    if (g_Registered_16A30014C)
        return;
    g_Registered_16A30014C = true;
    Descriptor& desc = g_Class_142342DD0;
    desc.description = "CWeaponX client class";
    desc.name = "C_WeaponX";
    desc.native = "C_WeaponX";
    desc.parent = &g_Class_141F2E810;
    desc.next = nullptr;

    Entry*& methods = desc.entries;
    Entry*& extended = *reinterpret_cast<Entry**>(reinterpret_cast<u8*>(&desc) + 0x40);

    AddMethod(methods, "GetWeaponPrintName", "GetPrintName", "Returns the display name of the weapon", Method_140A68670, 42);
    AddMethod(methods, "GetWeaponDescription", "GetWeaponDescription", "Returns the description of the weapon", Method_140A685E0, 42);
    AddMethod(methods, "SetDroppedModel", "Script_SetDroppedModel", "", Method_140A68580, 0, Bind_140698E30, Method_140A39DB0, "void", "asset");
    AddMethod(methods, "LookupWorldModelAttachment", "ScriptLookupWorldModelAttachment", "Returns index for the given attachment on the weapon's world model.", Method_140A684C0, 0, Bind_1406981B0, Method_140A3A140);
    AddMethod(methods, "LookupViewModelAttachment", "ScriptLookupViewModelAttachment", "Returns index for the given attachment on the weapon's view model.", Method_140A68400, 0, Bind_1406981B0, Method_140A39F60);
    AddMethod(methods, "GetWeaponOwner", "GetWeaponOwner_Script", "Returns entity using the weapon", Method_140A683A0, 13);
    AddMethod(methods, "GetAttackPosition", "GetAttackPosition_Script", "Returns the position to fire from", Method_140A682D0, 3);
    AddMethod(methods, "GetAttackDirection", "GetAttackDirection_Script", "Returns the direction to fire from", Method_140A68200, 3);
    AddMethod(methods, "AllowUse", "AllowUse", "Sets whether a weapon can be used or not", Method_140A681A0, 0, Bind_140698EA0, Method_140A3C580);
    AddMethod(methods, "HasSilencer", "HasSilencer", "Returns if weapon has a silencer", Method_140A68140, 6);
    AddMethod(methods, "EmitWeaponSound_1p3p", "Script_EmitWeaponSound_1p3p", "Plays appropriate 1p and 3p sounds", Method_140A680D0, 0, Bind_14069C2C0, Method_140A4D740, "void", "string soundName1p, string soundName3p");
    AddMethod(methods, "EmitWeaponSound", "EmitWeaponSound_Script", "Plays the sound on the weapon", Method_140A68070, 0, Bind_140698E30, Method_140A4D750);
    AddMethod(methods, "StopWeaponSound", "StopWeaponSound_Script", "Stops the sound on the weapon", Method_140A68010, 0, Bind_140698E30, Method_140A4DE90);
    AddMethod(methods, "EmitWeaponNpcSound", "EmitWeaponNpcSound", "Notifies NPCs of weapon sound", Method_140A67F80, 0, Bind_1406995A0, Method_1401B3280);
    AddMethod(methods, "EmitWeaponNpcSound_DontUpdateLastFiredTime", "EmitWeaponNpcSound_DontUpdateLastFiredTime", "Notifies NPCs of weapon sound", Method_140A67F80, 0, Bind_1406995A0, Method_1401B3280);
    AddMethod(methods, "IsNetOptimized", "IsNetOptimized", "Returns true if this weapon is net optimized *and* net weapon optimizations are enabled ('net_optimize_weapons 1')", Method_140A67F20, 6);
    AddMethod(methods, "PlayWeaponEffectReturnViewEffectHandle", "PlayWeaponEffectAndReturnViewEffectHandle_Script", "Plays the effect on the weapon and return an effect handle to view model effect", Method_140A67E50, 0, Bind_140A61830, Method_140A4E4E0, "int", "asset, asset, string");
    AddMethod(methods, "PlayWeaponEffectOnOwner", "PlayWeaponEffectOnOwner_Script", "Plays the effect on the weapons owner, use this when the weapon does NOT have a world model.", Method_140A67DD0, 0, Bind_1407A6960, Method_140A4E630, "void", "asset, int");
    AddMethod(methods, "StopWeaponEffect", "StopWeaponEffect_Script", "Stops the effect on the weapon", Method_140A67D60, 0, Bind_14069C2C0, Method_140A4EA30, "void", "asset, asset");
    AddTypedMethod(extended, "PlayWeaponEffectNoCull", "PlayWeaponEffectNoCull_Script", "Plays the effect on the weapon, always spawn even if out of view", Method_140A61900, "void", "asset, asset, string, bool persistent = false");
    AddTypedMethod(extended, "PlayWeaponEffect", "PlayWeaponEffect_Script", "Plays the effect on the weapon", Method_140A61950, "void", "asset, asset, string, bool persistent = false");
    AddMethod(methods, "SetWeaponBurstFireCount", "SetWeaponBurstFireCount_Script", "Set the burst fire count", Method_140A67CF0, 0, Bind_140698290, Method_140A4EAB0);
    AddMethod(methods, "GetWeaponBurstFireCount", "GetWeaponBurstFireCount_Script", "Get the burst fire count", Method_140A67C40, 5);
    AddMethod(methods, "SetWeaponSkin", "SetWeaponSkin", "Sets the skin index on the weapon", Method_140A67BD0, 0, Bind_140698290, Method_140A4EB30);
    AddMethod(methods, "SetWeaponCamo", "SetWeaponCamo", "Sets the camo index on the weapon", Method_1406B0840, 0, Bind_140698290, Method_1405F9ED0);
    AddMethod(methods, "FireWeaponBullet", "FireWeaponBullet_Script", "Fires a bullet", Method_140A67B40, 0, Bind_140A619A0, Method_140A4F6A0);
    AddTypedMethod(extended, "FireWeaponBullet_Special", "FireWeaponBulletSpecial_Script", "Fires a bullet, can set to skip lag compensation, have zero spread, dryfire, or only cause a whizby sound.", Method_140A61AA0, "void", "WeaponFireBulletSpecialParams");
    AddTypedMethod(extended, "FireWeaponBolt", "FireWeaponBolt_Script", "Fires a bolt projectile", Method_140A61AF0, "void", "WeaponFireBoltParams");
    AddTypedMethod(extended, "FireWeaponBoltAndReturnEntity", "FireWeaponBoltAndReturnEntity_Script", "Fires a bolt projectile and returns the entity to script", Method_140A61B40, "entity", "WeaponFireBoltParams");
    AddTypedMethod(extended, "FireWeapon_Default", "FireWeapon_Default_Script", "Fires the weapon once as per weaponsettings, in a scaled blast pattern (if one is specified).", Method_140A61B90, "void", "vector pos, vector dir, float speed, float patternScale, bool ignoreSpread");
    AddTypedMethod(extended, "FireWeaponGrenade", "FireWeaponGrenade_Script", "Fires a grenade projectile", Method_140A61BE0, "entity", "WeaponFireGrenadeParams");
    AddTypedMethod(extended, "FireWeaponMissile", "FireWeaponMissile_Script", "Fires a missile projectile", Method_140A61C30, "entity", "WeaponFireMissileParams");
    AddMethod(methods, "DoDryfire", "DoDryfire", "", Method_140A67AF0, 0);
    AddMethod(methods, "GetProjectilesPerShot", "GetProjectilesPerShot_Script", "Gets the number of projectiles per shot", Method_140A67A40, 5);
    AddMethod(methods, "GetAmmoPerShot", "GetAmmoPerShot_Script", "Gets the ammo consumed per shot", Method_140A67990, 5);
    AddMethod(methods, "GetAmmoDisplay", "GetAmmoDisplay_Script", "Gets the display type of the ammo", Method_140A67900, 34);
    AddMethod(methods, "GetWeaponPrimaryClipCountMax", "GetWeaponPrimaryClipCountMax_Script", "Returns the max amount of primary ammo that can be in the clip.", Method_140A67850, 5);
    AddMethod(methods, "SetWeaponPrimaryClipCount", "SetWeaponPrimaryClipCount_Script", "Set the amount of primary ammo in the clip", Method_140A677E0, 0, Bind_140698290, Method_140A50480);
    AddMethod(methods, "SetWeaponPrimaryClipCountAbsolute", "SetWeaponPrimaryClipCountAbsolute_Script", "Set the amount of primary ammo in the clip", Method_140A67770, 0, Bind_140698290, Method_140A50490);
    AddMethod(methods, "SetWeaponPrimaryClipCountNoRegenReset", "SetWeaponPrimaryClipCountNoRegenReset_Script", "Sets primary ammo count, doesn't reset regen", Method_140A67700, 0, Bind_140698290, Method_140A504A0);
    AddMethod(methods, "IsWeaponRegenDraining", "IsWeaponRegenDraining_Script", "gets whether or not the regen ammo on this weapon is draining or not", Method_140A676A0, 6);
    AddMethod(methods, "GetWeaponPrimaryClipCount", "GetWeaponPrimaryClipCount_Script", "Returns the amount of primary ammo in the clip.", Method_140A675F0, 5);
    AddMethod(methods, "UsesClipsForAmmo", "UsesClipsForAmmo", "True if the weapon uses clips for ammo", Method_140A67590, 6);
    AddMethod(methods, "GetActiveAmmoSource", "Script_GetActiveAmmoSource", "Get the ammo source this weapon is using: AMMOSOURCE_STOCKPILE, AMMOSOURCE_POOL", Method_140A674E0, 5);
    AddMethod(methods, "GetWeaponAmmoPoolType", "Script_GetAmmoPoolType", "Gets the ammo pool type this weapon uses.", Method_140A67430, 5);
    AddMethod(methods, "GetWeaponPrimaryAmmoCountMax", "Script_GetWeaponPrimaryAmmoCountMax", "Get the max ammo that can be available for this weapon to use", Method_140A67370, 0, Bind_140698D50, Method_140A5A9F0);
    AddMethod(methods, "GetWeaponPrimaryAmmoCount", "Script_GetWeaponPrimaryAmmoCount", "Get the amount of ammo available for this weapon to use", Method_140A672B0, 0, Bind_140698D50, Method_140A5AA90);
    AddMethod(methods, "SetWeaponPrimaryAmmoCount", "Script_SetWeaponPrimaryAmmoCount", "Set the amount of primary ammo", Method_140A67230, 0, Bind_140698F10, Method_140A5AB20);
    AddMethod(methods, "ShouldAutoCycleWhenOutOfAmmo", "ShouldAutoCycleWhenOutOfAmmo", "", Method_140A671D0, 6, nullptr, nullptr, "bool", "");
    AddMethod(methods, "RegenerateAmmoReset", "Script_RegenerateAmmoReset", "", Method_140A67180, 0, nullptr, nullptr, "void", "");
    AddMethod(methods, "GetWeaponShieldScale", "Script_GetWeaponShieldScale", "", Method_14069F220, 1, nullptr, nullptr, "float", "");
    AddMethod(methods, "GetLifetimeShotsRemaining", "Script_GetLifetimeShotsRemaining", "", Method_140A1CF90, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "SetLifetimeShotsRemaining", "Script_SetLifetimeShotsRemaining", "", Method_140A67110, 0, Bind_140698290, Method_140A504F0, "void", "int newCount");
    AddMethod(methods, "SetLifetimeShotsRemainingInfinite", "Script_SetLifetimeShotsRemainingInfinite", "", Method_140A670C0, 0, nullptr, nullptr, "void", "");
    AddMethod(methods, "GetRechamberMilestone", "Script_GetRechamberMilestone", "", Method_140A67010, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "ForceRechamberMilestone", "Script_ForceRechamberMilestone", "", Method_140A66FA0, 0, Bind_140698290, Method_140A50540, "void", "int newMilestone");
    AddMethod(methods, "GetCooldownMilestone", "Script_GetCooldownMilestone", "", Method_140A66EF0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "ForceCooldownMilestone", "Script_ForceCooldownMilestone", "", Method_140A66E80, 0, Bind_140698290, Method_140A50600, "void", "int newMilestone");
    AddMethod(methods, "GetWeaponUtilityEntity", "GetWeaponUtilityEntity", "Get the weapon's utility entity", Method_140A66E20, 13);
    AddMethod(methods, "IsReloading", "IsReloading", "Returns true if the weapon is reloading", Method_140A66DC0, 6);
    AddMethod(methods, "IsWeaponInAds", "IsWeaponInAds", "Returns true if the weapon is in ADS", Method_140A66D60, 6);
    AddMethod(methods, "IsWeaponAdsButtonPressed", "IsWeaponAdsButtonPressed", "Returns true if the ADS button is pressed, even if the weapon doesn't allow zooming", Method_140A66D00, 6);
    AddMethod(methods, "GetWeaponType", "GetWeaponType", "Return weapon type: WT_DEFAULT, WT_SIDEARM, WT_ANTI_TITAN, WT_SHOULDER", Method_140A66C50, 5);
    AddMethod(methods, "IsChargeWeapon", "IsChargeWeapon", "Returns true if the weapon has a charge ability.", Method_140A66BF0, 6);
    AddMethod(methods, "IsWeaponCharging", "IsWeaponCharging_Script", "Returns true if the weapon is currently charging", Method_140A66B90, 6);
    AddMethod(methods, "GetWeaponChargeTime", "GetWeaponChargeTime_Script", "Returns how long the weapon has been charging", Method_140A66AE0, 1);
    AddMethod(methods, "GetWeaponChargeTimeRemaining", "GetWeaponChargeTimeRemaining_Script", "Returns how long the weapon has left to charge", Method_140A66A30, 1);
    AddMethod(methods, "GetWeaponChargeFraction", "GetWeaponChargeFractionClamped", "Returns fraction [0,1] where the charge level is.", Method_140A66980, 1);
    AddMethod(methods, "SetWeaponChargeFraction", "Script_SetWeaponChargeFraction", "Sets charge of the weapon as a fraction [0,1].", Method_140A66910, 0, Bind_1406993D0, Method_140A50B00);
    AddMethod(methods, "SetWeaponChargeFractionForced", "Script_SetWeaponChargeFractionForced", "", Method_140A668A0, 0, Bind_1406993D0, Method_140A50BB0);
    AddMethod(methods, "GetWeaponChargeLevel", "GetWeaponChargeLevel_Script", "", Method_140A667F0, 5);
    AddMethod(methods, "GetWeaponChargeLevelMax", "GetWeaponChargeLevelMax_Script", "", Method_140A66740, 5);
    AddMethod(methods, "GetChargeDuration", "GetChargeDuration", "Gets the total charge duration of the weapon.", Method_140A66690, 1);
    AddMethod(methods, "IsOverheated", "IsOverheated", "Returns true if the weapon needs to complete an overheat cooldown.", Method_140A66630, 6);
    AddMethod(methods, "GetWeaponReadyToFireProgress", "GetWeaponReadyToFireProgress", "", Method_140A66580, 1);
    AddMethod(methods, "GetAttackSpreadAngle", "GetSpread", "Returns the weapon's attack spread in degrees from one side of the cone to the other.", Method_140A664D0, 1);
    AddMethod(methods, "GetWeaponChargeEnergyCost", "Script_GetWeaponChargeEnergyCost", "", Method_140A66420, 5);
    AddMethod(methods, "GetWeaponDefaultEnergyCost", "Script_GetWeaponDefaultEnergyCost", "", Method_140A66360, 0, Bind_140698D50, Method_140A50C10);
    AddMethod(methods, "ResetWeaponToDefaultEnergyCost", "Script_ResetWeaponToDefaultEnergyCost", "", Method_140A66310, 0);
    AddMethod(methods, "GetWeaponCurrentEnergyCost", "Script_GetWeaponCurrentEnergyCost", "", Method_1406AD250, 5);
    AddMethod(methods, "SetWeaponEnergyCost", "Script_SetWeaponEnergyCost", "", Method_140A662A0, 0, Bind_140698290, Method_140A50C30);
    AddMethod(methods, "GetWeaponInfoFileKeyField", "GetWeaponInfoFileKeyField", "Resolves a string key to its value in this weapons info file.", Method_140A661D0, 0, Bind_1408F3A60, Method_140A50D20);
    AddMethod(methods, "GetWeaponInfoFileKeyFieldAsset", "GetWeaponInfoFileKeyFieldAsset", "Resolves a string key to its value in this weapons info file.", Method_140A66130, 0, Bind_14069BF00, Method_140A50D70, "asset", "string key");
    AddMethod(methods, "CheckWeaponIsDisabled", "IsWeaponDisabled_Script", "takes in a player and checks to see if the weapon is disabled", Method_140A660B0, 0, Bind_140699C20, Method_140A3E560);
    AddMethod(methods, "GetWeaponActivity", "GetWeaponActivity_Script", "Gets the activity that the weapon is in.", Method_140A66000, 5);
    AddMethod(methods, "Deploy", "Script_DeployWeapon", "Triggers weapon deploy", Method_140A65FA0, 6);
    AddMethod(methods, "DeployInstant", "Script_DeployWeaponInstant", "Triggers weapon deploy", Method_140A65F40, 6);
    AddMethod(methods, "Raise", "Raise", "Triggers weapon raise (or equip)", Method_140A65EE0, 6);
    AddMethod(methods, "IsDiscarding", "IsDiscarding", "True if the weapon is being discarded and will be removed from the owner's inventory.", Method_140A65E80, 6);
    AddMethod(methods, "ShouldPredictProjectiles", "ShouldPredictProjectiles", "Returns true if it is appropriate to fire predicted projectiles on the client", Method_140A65E20, 6);
    AddMethod(methods, "SmartAmmo_IsEnabled", "SmartAmmo_IsEnabled_Script", "Returns true if smart ammo tracking is enabled", Method_140A65DC0, 6);
    AddMethod(methods, "SmartAmmo_SetNewTargetTime", "SmartAmmo_SetNewTargetTime", "Let script inform code it started locking on a new target in this tick", Method_140A65D70, 0);
    AddMethod(methods, "SmartAmmo_GetNewTargetTime", "SmartAmmo_GetNewTargetTime", "Returns the last time a new target was acquired", Method_140A65CC0, 1);
    AddMethod(methods, "SmartAmmo_GetSearchAngle", "SmartAmmo_GetSearchAngle", "Returns the angle used by the smart ammo cone search", Method_140A65C10, 1);
    AddMethod(methods, "SmartAmmo_GetTargets", "SmartAmmo_Script_GetTargets", "Returns a list of targets currently being tracked by the smart ammo system and their current and previous lock fractions", Method_140A65B40, 36, nullptr, nullptr, "array< SmartAmmoTarget >", "");
    AddMethod(methods, "SmartAmmo_SetTarget", "SmartAmmo_Script_SetTarget", "Appends new smart ammo target if not already in the list", Method_140A65AB0, 0, Bind_140A61C80, Method_140A54FA0);
    AddMethod(methods, "SmartAmmo_StoreTargets", "SmartAmmo_Script_StoreTargets", "Stores the current list of smart ammo targets for later retrieval", Method_140A65A60, 0);
    AddMethod(methods, "SmartAmmo_GetStoredTargets", "SmartAmmo_Script_GetStoredTargets", "Returns the list of targets that was last stored", Method_140A65990, 36, nullptr, nullptr, "array< entity >", "");
    AddMethod(methods, "SmartAmmo_Clear", "SmartAmmo_Clear", "Clears all current smart ammo targets. Pass in true for the first argument to clear stored targets too. Pass in true for the second argument to clear trackers too.", Method_140A65920, 0, Bind_140A61D20, Method_140A55430);
    AddMethod(methods, "SmartAmmo_GetFirePosition", "SmartAmmo_Script_GetFirePosition", "Returns the position to fire at for this target", Method_140A65810, 0, Bind_140A61DC0, Method_140A55790);
    AddMethod(methods, "SmartAmmo_TrackEntity", "SmartAmmo_Script_TrackEntity", "Marks an entity as trackable by the smart ammo system", Method_140A65780, 0, Bind_140A61C80, Method_140A55800);
    AddMethod(methods, "SmartAmmo_UntrackEntity", "SmartAmmo_Script_UntrackEntity", "Clears an entity as trackable by the smart ammo system", Method_140A65700, 0, Bind_1406997E0, Method_140A55820);
    AddMethod(methods, "SmartAmmo_GetNumTrackersOnEntity", "SmartAmmo_Script_GetNumTrackersOnEntity", "Returns number of trackers currently on entity", Method_140A65630, 0, Bind_1407A3AD0, Method_140A55950);
    AddMethod(methods, "SmartAmmo_IsVisibleTarget", "SmartAmmo_IsVisibleTarget", "Returns true if the given target is visible to the weapon", Method_140A655B0, 0, Bind_140699C20, Method_140A55980);
    AddMethod(methods, "SmartAmmo_GetTrackedEntities", "SmartAmmo_Script_GetTrackedEntities", "Returns array of all entities currently tracked by this weapon", Method_140A654E0, 36, nullptr, nullptr, "array< entity >", "");
    AddMethod(methods, "IsReadyToFire", "IsReadyToFire", "Returns true if weapon is ready to fire (based on next allowed attack time)", Method_140A65480, 6);
    AddMethod(methods, "IsBurstFireInProgress", "IsBurstFireInProgress", "Returns true if a burst fire is in progress", Method_140A65420, 6);
    AddMethod(methods, "GetBurstFireShotsPending", "GetBurstFireShotsPending", "", Method_140A65370, 5);
    AddMethod(methods, "TimeUntilReadyToFire", "TimeUntilReadyToFire", "Returns time remaining until ready to fire", Method_140A652C0, 1);
    AddMethod(methods, "GetWeaponClassName", "GetWeaponName", "Returns the class name of the weapon", Method_140A65230, 34);
    AddMethod(methods, "GetDamageSourceID", "GetDamageSourceID", "Gets the damage source ID for this weapon", Method_140A65180, 5);
    AddMethod(methods, "GetMaxDamageFarDist", "GetMaxDamageFarDist", "Gets the largest damage far dist for current owner", Method_140A650D0, 1);
    AddMethod(methods, "ForceRelease", "ForceRelease", "Forces the offhand weapon to release", Method_140A65080, 0);
    AddMethod(methods, "IsForceRelease", "IsForceRelease", "Returns true if the offhand weapon was forced to release", Method_140A65020, 6);
    AddMethod(methods, "HasMod", "HasMod_Script", "Given (string), returns true if mod is active on this weapon.", Method_140A64FB0, 0, Bind_140317360, Method_140A587F0);
    AddMethod(methods, "AddMod", "AddMod_Script", "Given (string), add the mod from this weapon.", Method_140A64F50, 0, Bind_140698E30, Method_140A58850);
    AddMethod(methods, "RemoveMod", "RemoveMod_Script", "Given (string), remove the mod from this weapon.", Method_140A64EF0, 0, Bind_140698E30, Method_140A58960);
    AddMethod(methods, "SetModBitField", "SetModBitfield_Script", "Sets mods bit field", Method_140A64E80, 0, Bind_140698290, Method_140A58A70);
    AddMethod(methods, "GetModBitField", "GetModBitfield_Script", "Gets mods bit field", Method_140A64DD0, 5);
    AddTypedMethod(extended, "GetMods", "GetMods_Script", "Get an array of mods active on this weapon.", Method_140A61E60, "array< string >", "");
    AddTypedMethod(extended, "GetMods_WithQueued", "GetMods_WithQueued_Script", "Get an array of mods active or queued on this weapon.", Method_140A61EB0, "array< string >", "");
    AddTypedMethod(extended, "SetMods", "SetMods_Script", "Reset and apply active mods on a weapon.", Method_140A61F00, "void", "array< string > mods");
    AddTypedMethod(extended, "RealtimeMod_GetPendingCommands", "Script_RealtimeMod_GetPendingCommands", "Get all pending realtime mod commands. +mod_name/-mod_name for add/remove.", Method_140A61F50, "array< string >", "");
    AddTypedMethod(extended, "GetWeaponSettingInt", "Script_GetWeaponSettingInt", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A61FA0, "int", "int eWeaponVar");
    AddTypedMethod(extended, "GetWeaponSettingEnum", "Script_GetWeaponSettingEnum", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A61FF0, "int", "int eWeaponVar, table enumType");
    AddTypedMethod(extended, "GetWeaponSettingFloat", "Script_GetWeaponSettingFloat", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A62040, "float", "int eWeaponVar");
    AddTypedMethod(extended, "GetWeaponSettingBool", "Script_GetWeaponSettingBool", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A62090, "bool", "int eWeaponVar");
    AddTypedMethod(extended, "GetWeaponSettingVector", "Script_GetWeaponSettingVector", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A620E0, "vector", "int eWeaponVar");
    AddTypedMethod(extended, "GetWeaponSettingString", "Script_GetWeaponSettingString", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A62130, "string", "int eWeaponVar");
    AddTypedMethod(extended, "GetWeaponSettingAsset", "Script_GetWeaponSettingAsset", "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.", Method_140A62180, "asset", "int eWeaponVar");
    AddMethod(methods, "IsWeaponOffhand", "IsOffhandWeapon", "Returns true if the weapon is offhand", Method_140A64D70, 6);
    AddMethod(methods, "IsWeaponMelee", "IsOffhandMeleeWeapon", "Returns true if this is a melee weapon", Method_140A64D10, 6);
    AddMethod(methods, "IsTossWeapon", "IsTossWeapon", "Returns true if this is a toss weapon", Method_140A64CB0, 6);
    AddMethod(methods, "GetWeaponViewmodel", "GetWeaponViewmodel_Script", "Gets the viewmodel for the weapon. Viewmodels are only valid for active player weapons.", reinterpret_cast<Method>(SQ_WeaponGetViewmodel_140A64C50), 13);
    AddMethod(methods, "StartCustomActivity", "StartCustomActivity_Script", "Given (activityName, WeaponActivityFlags), Plays the given activity on the weapon viewmodel", Method_140A64BD0, 0, Bind_140A621D0, Method_140A3C220);
    AddMethod(methods, "StopCustomActivity", "StopCustomActivity_Script", "Stops any custom activities currently playing on the weapon viewmodel", Method_140A64B80, 0);
    AddMethod(methods, "IsInCustomActivity", "IsInCustomActivity", "Queries whether the weapon viewmodel is currently playing a custom activity", Method_140A64B20, 6);
    AddMethod(methods, "GetCustomActivityFraction", "GetCustomActivityFraction_Script", "Returns the fraction of the current custom weapon activity that is complete.", Method_140A64A70, 1);
    AddMethod(methods, "GetCustomActivityDuration", "GetCustomActivityDuration_Script", "Returns the duration of the current custom weapon activity.", Method_140A649C0, 1);
    AddMethod(methods, "CustomActivityAttachModel", "CustomActivityAttachModel_Script", "Specifies a model to be attached to the viewmodel during the current custom activity, as well as an attachment index.", Method_140A64950, 0, Bind_14069C2C0, Method_140A3C4B0);
    AddMethod(methods, "CustomActivityClearAttachedModel", "CustomActivityClearAttachedModel_Script", "Clears the attached custom activity model.", Method_140A64900, 0);
    AddMethod(methods, "GetNextAttackAllowedTime", "GetNextAttackAllowedTime_Script", "Get this weapon's internal when-can-I-shoot-next time.", Method_140A64850, 1);
    AddMethod(methods, "GetNextAttackAllowedTimeRaw", "GetNextAttackAllowedTimeRaw_Script", "Get this weapon's internal when-can-I-shoot-next time, ignoring the \"ready\" timer", Method_140A647A0, 1);
    AddMethod(methods, "SetNextAttackAllowedTime", "SetNextAttackAllowedTime_Script", "Set this weapon's internal when-can-I-shoot-next time.", Method_140A1CBD0, 0, Bind_1406993D0, Method_1409E4E20);
    AddMethod(methods, "OverrideNextAttackTime", "OverrideNextAttackTime_Script", "", Method_140A64730, 0, Bind_1406993D0, Method_140A58EF0);
    AddMethod(methods, "GetRodeoDamage", "GetRodeoDamage_Script", "Get the damage amount this weapon should do to a titan that the player is rodeoing.", Method_14069F620, 5);
    AddMethod(methods, "GetShotCount", "GetShotCount_Script", "", Method_140A64680, 5);
    AddMethod(methods, "GetWeaponClass", "GetWeaponClass", "Gets the string specified in the weapon's .txt file for 'weaponClass'.", Method_140A645F0, 34);
    AddMethod(methods, "IsInCooldown", "IsInCooldown", "Returns true if weapon is in a cooldown state.", Method_140A64590, 6);
    AddMethod(methods, "IsCooldownPending", "IsCooldownPending", "Returns true if weapon is has a cooldown state pending.", Method_140A64530, 6);
    AddMethod(methods, "GetWeaponTypeFlags", "GetWeaponTypeFlags", "Get Weapon Type Flags", Method_1406A5FB0, 5);
    AddMethod(methods, "GetWeaponDamageFlags", "GetWeaponDamageFlags", "", Method_1406B23F0, 5);
    AddMethod(methods, "GetWeaponExplosionDamageFlags", "GetWeaponExplosionDamageFlags", "", Method_140A64480, 5);
    AddMethod(methods, "GetImpactTableIndex", "Script_GetImpactTableIndex", "", Method_140A643D0, 5);
    AddMethod(methods, "GetNPCMissFastPlayer", "Script_GetNPCMissFastPlayer", "", Method_140A64370, 6);
    AddMethod(methods, "GetMeleeLungeTargetRange", "Script_GetMeleeLungeTargetRange", "", Method_140A642C0, 1);
    AddMethod(methods, "GetMeleeLungeTargetAngle", "Script_GetMeleeLungeTargetAngle", "", Method_140A64210, 1);
    AddMethod(methods, "GetMeleeCanHitHumanSized", "Script_GetMeleeCanHitHumanSized", "", Method_140A641B0, 6);
    AddMethod(methods, "GetMeleeCanHitTitans", "Script_GetMeleeCanHitTitans", "", Method_140A64150, 6);
    AddMethod(methods, "GetDamageAmountForArmorType", "Script_GetDamageAmountForArmorType", "", Method_140A64090, 0, Bind_140698D50, Method_140A5B020);
    AddMethod(methods, "GetMeleeAttackRange", "Script_GetMeleeAttackRange", "", Method_140A63FE0, 1);
    AddMethod(methods, "GetMeleeAttackAngle", "Script_GetMeleeAttackAngle", "", Method_140A63F30, 1);
    AddMethod(methods, "GetMeleeAnim3p", "Script_GetMeleeAnim3p", "", Method_140A63EA0, 34);
    AddMethod(methods, "GetWeaponReadyMsg", "Script_GetWeaponReadyMsg", "", Method_140A63E10, 34);
    AddMethod(methods, "GetWeaponReadyHint", "Script_GetWeaponReadyHint", "", Method_140A63D80, 34);
    AddMethod(methods, "GetGrenadeFuseTime", "Script_GetGrenadeFuseTime", "", Method_140A63CD0, 1, nullptr, nullptr, "float", "");
    AddMethod(methods, "GetGrenadeIgnitionTime", "Script_GetGrenadeIgnitionTime", "", Method_140A63C20, 1, nullptr, nullptr, "float", "");
    AddMethod(methods, "ZiplineGrenadeHasValidSpot", "ZiplineGrenadeHasValidSpot", "", Method_140A63BC0, 6);
    AddMethod(methods, "GetBeginStationOriginForZiplineGrenade", "Script_GetBeginStationOriginForZiplineGrenade", "Returns the exact origin the begin station should be placed at for the zipline grenade/gun", Method_140A63AD0, 0, Bind_14069B980, Method_140A50080);
    AddMethod(methods, "GetBeginStationAnglesForZiplineGrenade", "Script_GetBeginStationAnglesForZiplineGrenade", "Returns the exact angle the begin station should be placed at for the zipline grenade/gun", Method_140A639E0, 0, Bind_14069B980, Method_140A500F0);
    AddMethod(methods, "GetAllowHeadShots", "Script_GetAllowHeadShots", "Does this weapon allow for headshot damage", Method_140A63980, 6);
    AddMethod(methods, "GetCurrentAltFireIndex", "Script_GetCurrentAltFireIndex", "Gets the index for the next shot to be fired", Method_140A638D0, 5);
    AddMethod(methods, "GetWeaponZoomFOV", "Script_GetWeaponZoomFOV", "Gets the current zoom FOV of the weapon", Method_140A63820, 1);
    AddMethod(methods, "GetReloadMilestoneIndex", "Script_GetReloadMilestoneIndex", "", Method_140A63770, 5);
    AddMethod(methods, "SetForcedADS", "Script_SetForcedADS", "Forces the player to ads", Method_140A63720, 0);
    AddMethod(methods, "ClearForcedADS", "Script_ClearForcedADS", "Lets the player choose whether or not to ads", Method_140A636D0, 0);
    AddMethod(methods, "GetForcedADS", "Script_GetForcedADS", "Gets whether or not the player is forced into ads", Method_140A63620, 5);
    AddMethod(methods, "GetInventoryIndex", "Script_GetInventoryIndex", "", Method_140A63570, 5);
    AddMethod(methods, "GetChargeAnimIndex", "Script_GetChargeAnimIndex", "", Method_140A634C0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "SetChargeAnimIndex", "Script_SetChargeAnimIndex", "", Method_140A63450, 0, Bind_140698290, Method_140A5B150, "void", "int");
    AddMethod(methods, "GetWeaponDamageForce", "GetWeaponDamageForce", "", Method_140A633A0, 1);
    AddMethod(methods, "GetCoreDuration", "GetCoreDuration", "Gets the core duration", Method_140A632F0, 1);
    AddMethod(methods, "IsSustainedDischargeWeapon", "IsSustainedDischargeWeapon", "Indicates if this is a sustained discharge weapon.", Method_140A63290, 6);
    AddMethod(methods, "IsDischarging", "IsDischarging", "Indicates if the weapon is currently performing a sustained discharge", Method_140A63230, 6);
    AddMethod(methods, "GetSustainedDischargeDuration", "GetSustainedDischargeDuration", "Gets the total duration of a sustained discharge.", Method_140A63180, 1);
    AddMethod(methods, "GetSustainedDischargeRemainder", "GetSustainedDischargeRemainder", "Gets the time remaining for the current sustained discharge between.", Method_140A630D0, 1);
    AddMethod(methods, "GetSustainedDischargeFraction", "GetSustainedDischargeFraction", "Gets the fraction of completion for the current sustained discharge between [0, 1].", Method_140A63020, 1);
    AddMethod(methods, "GetSustainedDischargePulseFrequency", "GetSustainedDischargePulseFrequency", "Gets the frequency at which pulse callbacks are dispatched if enabled. Also controls frequency of sustained laser damage.", Method_140A62F70, 1);
    AddMethod(methods, "SetSustainedDischargeFractionForced", "SetSustainedDischargeFractionForced", "Forces the discharge to be at a certain fraction", Method_140A62F00, 0, Bind_1406993D0, Method_140A436C0);
    AddMethod(methods, "IsSustainedLaserWeapon", "IsSustainedLaserWeapon", "Indicates if this is a sustained laser weapon.", Method_140A62EA0, 6);
    AddMethod(methods, "DoMeleeHitConfirmation", "Script_DoMeleeHitConfirmation", "", Method_140A62E30, 0, Bind_1406993D0, Method_140A5C770, "void", "float");
    AddMethod(methods, "SetScriptTime0", "Script_SetScriptTime0", "", Method_140A62DC0, 0, Bind_1406993D0, Method_140A5C7E0, "void", "float");
    AddMethod(methods, "GetScriptTime0", "Script_GetScriptTime0", "", Method_140A62D10, 1, nullptr, nullptr, "float", "");
    AddMethod(methods, "SetScriptFlags0", "Script_SetScriptFlags0", "", Method_140A62CA0, 0, Bind_140698290, Method_140A5C830, "void", "int");
    AddMethod(methods, "GetScriptFlags0", "Script_GetScriptFlags0", "", Method_140A62BF0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "SetScriptInt0", "Script_SetScriptInt0", "", Method_140A62B80, 0, Bind_140698290, Method_140A5C870, "void", "int");
    AddMethod(methods, "GetScriptInt0", "Script_GetScriptInt0", "", Method_140A62AD0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "IsLoadoutPickup", "IsLoadoutPickup", "", Method_140A62A70, 6, nullptr, nullptr, "bool", "");
    AddMethod(methods, "HideWeapon", "HideWeapon", "Hide the weapon", Method_140A62A20, 0);
    AddMethod(methods, "ShowWeapon", "ShowWeapon", "Show the weapon", Method_140A629D0, 0);
    AddMethod(methods, "SetViewmodelAmmoModelIndex", "SetViewmodelAmmoModelIndex_Script", "Set the index for bodygroup \"ammo\", if it exists.", Method_140A62960, 0, Bind_140698290, Method_140A5C4C0);
    AddMethod(methods, "Weapon_CreateClientOnlyModel", "Weapon_CreateClientOnlyModel", "", Method_140A628E0, 0, Bind_140A62270, Method_140A41170);
    AddMethod(methods, "Weapon_GetClientOnlyModel", "Weapon_GetClientOnlyModel", "", Method_140A62880, 13);
    AddMethod(methods, "Weapon_DestroyClientOnlyModel", "Weapon_DestroyClientOnlyModel", "", Method_140A62830, 0);
    AddMethod(methods, "GetProScreenIntValForIndex", "Script_GetProScreenIntValForIndex", "", Method_140A62770, 0, Bind_140698D50, Method_140A61780, "int", "int index");
    AddMethod(methods, "GetProScreenFloatValForIndex", "Script_GetProScreenFloatValForIndex", "", Method_140A626B0, 0, Bind_14069A050, Method_140A617D0, "float", "int index");
    AddMethod(methods, "GetCurrentWeaponCharm", "Script_GetCurrentWeaponCharm", "Get weapon charm for the weapon.", Method_140A62650, 13, nullptr, nullptr, "entity", "");
    AddMethod(methods, "GetCharmModelName", "Script_GetCharmModelName", "Get weapon charm model name for the weapon.", Method_140A625C0, 34, nullptr, nullptr, "string", "");
    AddMethod(methods, "SetLegendaryModelIndex", "Script_SetLegendaryModelIndex", "Set the legendary weapon model index for this instance of the weapon. The weapon will use the default model from weapon info if a negative index is set.", Method_140A62550, 0, Bind_140698290, Method_140A3CF80, "void", "int legendaryIndex");
    AddMethod(methods, "SetWeaponCharm", "Script_SetWeaponCharm", "Set weapon charm for the model. This spawns an entity with the provided model and attach it to the CHARM attachment on the weapon.", Method_140A624E0, 0, Bind_14069C2C0, Method_140A3D580, "void", "asset weaponCharmModel, string attachmentName");
    AddMethod(methods, "SetWeaponCharmIndex", "Script_SetWeaponCharmIndex", "Set script index for weapon charm.", Method_140A62470, 0, Bind_140698290, Method_140A3D560, "void", "int charmScriptIndex");
    AddMethod(methods, "GetWeaponCharmIndex", "Script_GetWeaponCharmIndex", "Get script index for the weapon charm.", Method_140A623C0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "ClearWeaponCharm", "ClearWeaponCharm", "Clear the weapon charm entity for the current weapon.", Method_140A62370, 0, nullptr, nullptr, "void", "");
}
} // namespace src_u21

// --- Merged from ce6_ui_confirmation.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CGameUI::IsGenericConfirmationScreenShowing.
// ---------------------------------------------------------------------------

namespace
{
struct Panel;

struct PanelRegistry
{
    struct Methods
    {
        void* reserved[19];
        void* (*ResolveHandle)(PanelRegistry*, s64);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[78];
        Panel* (*FindPanel)(Surface*, void*, const char*);
    }* methods;
};

struct BasePanel
{
    byte pad[0x310];
    s64 confirmation;
};

extern "C" PanelRegistry* g_PanelRegistry;
extern "C" Surface* g_Surface;
extern "C" BasePanel* g_BasePanel;
extern "C" const char g_ClientModule[];
}

// @decomp va=0x140925020 symbol=GameUI_IsGenericConfirmationScreenShowing status=cleaned name=CGameUI::IsGenericConfirmationScreenShowing subsys=client_entities
extern "C" DECOMP_NOINLINE bool GameUI_IsGenericConfirmationScreenShowing()
{
    if (g_BasePanel)
    {
        s64 handle = g_BasePanel->confirmation;
        if (handle != -1)
        {
            void* resolved = g_PanelRegistry->methods->ResolveHandle(g_PanelRegistry, handle);
            if (resolved)
            {
                Panel* panel = g_Surface->methods->FindPanel(g_Surface, resolved, g_ClientModule);
                if (panel)
                {
                    _ReadWriteBarrier();
                    return true;
                }
            }
        }
    }
    return false;
}
} // namespace src_u22

// --- Merged from ce6_ui_hidden.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CGameUI::OnGameUIHidden.
// ---------------------------------------------------------------------------

namespace {
struct Shape;
struct GameUI;
struct Registry;
struct PanelSurface;
struct KeyValues;
struct KeyValuesSystem;
struct Registration;
struct ClientState {
    byte pad000[0x10];
    uint8 state;
};
struct GameUIMethods {
    void* pad000[0x130 / 8];
    void (*SetVisible)(GameUI*, bool);
    void* pad138[(0x158 - 0x138) / 8];
    void (*Post)(GameUI*, Shape*, KeyValues*, float);
};
struct GameUI {
    GameUIMethods* methods;
    byte pad008[0x2dc - 8];
    uint16 registration;
    byte pad2de[0x2fc - 0x2de];
    bool activated;
    byte pad2fd[0x320 - 0x2fd];
    int64 handle;
    byte pad328[0x358 - 0x328];
    float lastChanged;
    int activeCount;
    bool showOnResume;
    byte pad361[0x3d8 - 0x361];
    int pendingCount;
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Shape* (*Resolve)(PanelSurface*, void*, const char*);
};
struct KeyValuesMethods {
    void* pad00;
    KeyValues* (*Allocate)(KeyValuesSystem*, uint32);
    void* pad10[(0x50 - 0x10) / 8];
    int (*FindSymbol)(KeyValuesSystem*, int*, const char*, bool);
};
struct RegistrationMethods {
    void* pad00[0x48 / 8];
    void (*Remove)(Registration*, uint16);
};
struct Registry { RegistryMethods* methods; };
struct PanelSurface { SurfaceMethods* methods; };
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct Registration { RegistrationMethods* methods; };
struct KeyValues {
    uint32 nameAndFlags;
    uint64 text;
    uint64 wideText;
    uint64 data;
    uint64 pad20;
    uint16 type;
    uint16 attributes;
    uint64 peer;
    uint64 child;
    uint64 chain;
    uint64 pad48;
};

extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" Registration* g_Registrations_14D40B2F0;
extern "C" volatile int g_GameUIState_14D4DCF8C;

static FORCEINLINE Shape* FindPanel(int64 handle) {
    if (handle == -1)
        return nullptr;
    void* found = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!found)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->Resolve(g_PanelSurface_14D40B358, found, g_ClientModule_167F4FAF0);
}

static FORCEINLINE KeyValues* CreateMessage(const char* name, uint64 empty) {
    KeyValues* message = g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, sizeof(KeyValues));
    if (message) {
        message->nameAndFlags &= 0xff000000u;
        reinterpret_cast<byte*>(&message->nameAndFlags)[3] = static_cast<byte>(empty);
        message->type = static_cast<uint16>(empty);
        message->attributes = static_cast<uint16>(empty);
        message->child = empty;
        message->peer = empty;
        message->chain = empty;
        message->text = empty;
        message->wideText = empty;
        message->data = empty;
        int symbol = -1;
        const int attributes = g_KeyValues_141F105C0.methods->FindSymbol(&g_KeyValues_141F105C0, &symbol, name, true);
        message->nameAndFlags &= 0xff000000u;
        message->nameAndFlags |= static_cast<uint32>(symbol) & 0xffffffu;
        reinterpret_cast<byte*>(&message->nameAndFlags)[3] = static_cast<byte>(attributes);
        message->attributes = static_cast<uint16>(attributes >> 8);
        return message;
    }
    return nullptr;
}
}

// @decomp va=0x140923e70 symbol=GameUI_OnGameUIHidden status=cleaned name=CGameUI::OnGameUIHidden subsys=client_entities
extern "C" void GameUI_OnGameUIHidden(ClientState* client) {
    GameUI* ui = g_pGameUI_14D4DCFE8;
    const uint8 previous = client->state;
    client->state = previous & ~2u;
    ui->methods->SetVisible(ui, false);
    const uint64 empty = 0;
    if (Shape* panel = FindPanel(ui->handle)) {
        KeyValues* message = CreateMessage("GameUIHidden", empty);
        ui->methods->Post(ui, panel, message, 0.0f);
    }
    const uint16 registration = ui->registration;
    if (registration != 0xffff) {
        Registration* table = g_Registrations_14D40B2F0;
        ui->registration = 0xffff;
        table->methods->Remove(table, registration);
    }
    ui->activated = false;
    ui->lastChanged = -1.0f;
    ui->activeCount = 0;
    ui->showOnResume = false;
    ui->pendingCount = 0;
    if (previous & 2) {
        g_GameUIState_14D4DCF8C = 0;
    }
}
} // namespace src_u23
