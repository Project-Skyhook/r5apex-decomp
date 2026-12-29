#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_VGuiScreen::vfunc_1 (DeleteVGuiScreen).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Material*);
    }* methods;
};

struct MaterialRef
{
    Material* material;
    bool borrowed;
};

struct Screen
{
    void* methods;
    void* reserved0;
    void* renderMethods;
    void* networkMethods;
    void* thinkMethods;
    void* alphaMethods;
    byte reserved1[0xa48 - 0x30];
    MaterialRef overlay;
    MaterialRef background;
    byte reserved2[0xab0 - 0xa68];
    void* panel;
};

struct PanelFactory
{
    struct Methods
    {
        void* reserved[3];
        void (*DestroyPanel)(PanelFactory*, void*);
    }* methods;
};

struct IMemAlloc
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(IMemAlloc*, void*);
    }* methods;
};

extern "C" byte g_ScreenMethods_1413EBBF0;
extern "C" byte g_ScreenRenderMethods_1413FA938;
extern "C" byte g_ScreenNetworkMethods_1413FA338;
extern "C" byte g_ScreenThinkMethods_1413F2BE0;
extern "C" byte g_ScreenAlphaMethods_141401258;
extern "C" void DestroyPanel_1406E2FD0(Screen*);
extern "C" PanelFactory* GetFactory_14072B670();
extern "C" void* g_pMatSys_14D40B378;
extern "C" void DestroyBaseEntity_140616890(Screen*);
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void FreeSized_1401B3280(void*, size_t);

static DECOMP_FORCEINLINE void ReleaseMaterial(MaterialRef& ref)
{
    if (ref.material && g_pMatSys_14D40B378)
    {
        if (!ref.borrowed)
            ref.material->methods->Release(ref.material);
        ref.material = nullptr;
    }
}
}

// @decomp va=0x1406e2740 symbol=DeleteVGuiScreen status=cleaned name=C_VGuiScreen::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE Screen* DeleteVGuiScreen(Screen* screen, unsigned flags)
{
    screen->methods = &g_ScreenMethods_1413EBBF0;
    screen->renderMethods = &g_ScreenRenderMethods_1413FA938;
    screen->networkMethods = &g_ScreenNetworkMethods_1413FA338;
    screen->thinkMethods = &g_ScreenThinkMethods_1413F2BE0;
    screen->alphaMethods = &g_ScreenAlphaMethods_141401258;
    DestroyPanel_1406E2FD0(screen);
    if (screen->panel)
    {
        auto* factory = GetFactory_14072B670();
        factory->methods->DestroyPanel(factory, screen->panel);
        screen->panel = nullptr;
    }
    ReleaseMaterial(screen->background);
    ReleaseMaterial(screen->overlay);
    DestroyBaseEntity_140616890(screen);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            auto* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateMemAlloc_140462930();
            allocator->methods->Free(allocator, screen);
        }
        else
            FreeSized_1401B3280(screen, 0xb00);
    }
    return screen;
}

