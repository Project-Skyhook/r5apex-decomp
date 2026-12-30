#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[4];
        void (*Layout)(Panel*);
        void* pad[133];
        void (*Invalidate)(Panel*);
        void* pad460[133];
        int (*LineCount)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[2];
        void (*SetPosition)(PanelManager*, void*, int, int);
        void* slots1[8];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Panel* panel, int* width, int* height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), width, height);
}

static FORCEINLINE void SetSize(Panel* panel, int width, int height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetSize(manager, panel->methods->Handle(panel), width, height);
}

static FORCEINLINE void SetPosition(Panel* panel, int x, int y)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPosition(manager, panel->methods->Handle(panel), x, y);
}

struct Menu
{
    struct Methods
    {
        void* reserved[139];
        void (*Invalidate)(Menu*);
        void* gap[99];
        void (*Place)(Menu*, Panel*, int, int, bool);
        void* gap780[33];
        void (*SetWidth)(Menu*, int);
    }* methods;
    byte pad[0x348];
    byte flags;
};
struct ComboBox : Panel
{
    byte pad[0x768];
    Menu* menu;
    byte pad778[12];
    int x, y;
};
extern "C" void Menu_CalculateWidth(Menu*);
}

// @decomp va=0x14049be60 symbol=ComboBox_Open status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ComboBox_Open(ComboBox* self)
{
    auto menu = self->menu;
    menu->methods->Place(menu, self, self->x, self->y, false);
    {
        int w, h;
        GetSize(self, &w, &h);
        menu = self->menu;
        menu->methods->SetWidth(menu, w);
    }
    menu = self->menu;
    menu->flags |= 4;
    Menu_CalculateWidth(menu);
    menu->methods->Invalidate(menu);
}

namespace
{
struct RichText : Panel
{
    byte pad[0x30c];
    int font;
    byte pad318[0x6c];
    int spacing;
};
struct Surface
{
    struct Methods
    {
        void* reserved[88];
        int (*FontTall)(Surface*, int);
        void* pad[27];
        void (*GetWorkspaceBounds)(Surface*, int*, int*, int*, int*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404df690 symbol=RichText_SizeToContents status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_SizeToContents(RichText* self)
{
    self->methods->Invalidate(self);
    int w, h;
    GetSize(self, &w, &h);
    auto surface = g_Surface_14D40B3B0;
    int line = surface->methods->FontTall(surface, self->font) + self->spacing;
    h = line * self->methods->LineCount(self) + self->spacing + 2;
    SetSize(self, w, h);
    self->methods->Invalidate(self);
}

// @decomp va=0x1404a5260 symbol=Frame_CenterOnScreen_1404A5260 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_CenterOnScreen_1404A5260(Panel* frame)
{
    int workspaceY, workspaceX, workspaceHeight, workspaceWidth;
    auto surface = g_Surface_14D40B3B0;
    surface->methods->GetWorkspaceBounds(surface, &workspaceX, &workspaceY, &workspaceWidth, &workspaceHeight);
    int unusedWidth, height;
    GetSize(frame, &unusedWidth, &height);
    int frameHeight = height;
    int width, unusedHeight;
    GetSize(frame, &width, &unusedHeight);
    int top = (workspaceHeight - frameHeight) / 2;
    int left = (workspaceWidth - width) / 2;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPosition(manager, frame->methods->Handle(frame), left, top);
}
