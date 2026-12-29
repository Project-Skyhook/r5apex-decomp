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
