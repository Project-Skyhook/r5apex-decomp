#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModPanel_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Registry;
struct Surface;
struct VideoSystem;
struct Allocator;
struct DrawSurface;
struct GameUI;
struct PanelMethods {
    void* pad00[0x2b0 / 8];
    void (*MarkForDeletion)(Panel*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct VideoMethods {
    void* pad00[0x48 / 8];
    void (*Destroy)(VideoSystem*, uint16);
};
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct DrawMethods {
    void* pad00[0x578 / 8];
    void (*ReleaseTexture)(DrawSurface*, int);
};
struct Panel { PanelMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct VideoSystem { VideoMethods* methods; };
struct Allocator { AllocatorMethods* methods; };
struct DrawSurface { DrawMethods* methods; };
struct Buffer {
    void* data;
    uint64 capacity;
    int64 allocationFlags;
    uint64 size;
};
struct GameUI {
    const void* volatile vtable;
    byte pad008[0x2dc - 8];
    uint16 video;
    byte pad2de[0x2fc - 0x2de];
    bool videoUnavailable;
    byte pad2fd[0x328 - 0x2fd];
    volatile int64 window;
    byte pad330[0x364 - 0x330];
    int backgroundTexture;
    int logoTexture;
    byte pad36c[0x380 - 0x36c];
    Buffer labels;
    byte pad3a0[0x3b8 - 0x3a0];
    Buffer weights;
};

extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" VideoSystem* g_VideoSystem_14D40B2F0;
extern "C" DrawSurface* g_DrawSurface_14D40B3B0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_BaseModPanelMethods_1414878B8[];
extern "C" GameUI* g_GameUI_14D4DCFE8;
extern "C" void Panel_Destroy_14049E930(GameUI*);

static FORCEINLINE Panel* PanelForHandle(int64 handle) {
    if (handle == -1)
        return nullptr;
    void* panel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!panel)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panel, g_ClientModule_167F4FAF0);
}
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

// @decomp va=0x14092a870 symbol=BaseModPanel_Destroy status=cleaned name=BaseModPanel_Destroy subsys=client_entities
extern "C" void BaseModPanel_Destroy(GameUI* ui) {
    ui->vtable = g_BaseModPanelMethods_1414878B8;
    const uint64 empty = 0;
    if (PanelForHandle(ui->window)) {
        // Resolve the handle again after the registry and surface callbacks.
        Panel* panel;
        const int64 handle = ui->window;
        void* panelHandle;
        if (handle != -1 && (panelHandle = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle))) {
            panel = g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panelHandle, g_ClientModule_167F4FAF0);
        } else {
            panel = nullptr;
        }
        panel->methods->MarkForDeletion(panel);
        ui->window = -1;
    }
    const uint16 video = ui->video;
    g_GameUI_14D4DCFE8 = nullptr;
    if (video != 0xffff) {
        VideoSystem* system = g_VideoSystem_14D40B2F0;
        ui->video = 0xffff;
        system->methods->Destroy(system, video);
    }
    const int background = ui->backgroundTexture;
    ui->videoUnavailable = false;
    if (background != -1) {
        g_DrawSurface_14D40B3B0->methods->ReleaseTexture(g_DrawSurface_14D40B3B0, background);
        ui->backgroundTexture = -1;
    }
    const int logo = ui->logoTexture;
    if (logo != -1) {
        g_DrawSurface_14D40B3B0->methods->ReleaseTexture(g_DrawSurface_14D40B3B0, logo);
        ui->logoTexture = -1;
    }
    Clear(ui->weights, empty);
    Clear(ui->labels, empty);
    Panel_Destroy_14049E930(ui);
}
