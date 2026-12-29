#include "tier1/utl_buffer_purge.h"

namespace
{
struct ResourceVector
{
    BufferCleanup::Buffer memory;
    size_t count;
    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
    }
};
struct LocalizedCountdown
{
    byte base[0x30];
    ResourceVector values[3];
    byte reserved[0x18];
};
struct LoadingProgress
{
    const void* methods;
    byte reserved1[0x758];
    int resource;
    byte reserved2[0x1c];
    BufferCleanup::Buffer images;
    int imageCount;
    byte reserved3[5];
    bool imagesLoaded;
    byte reserved4[0x56];
};
struct ScriptElements
{
    const void* methods;
    byte reserved[0x48];
    const void* panelMethods;
    byte panel[0x2e0];
};
struct CockpitMaterial
{
    struct Methods
    {
        void* slots[15];
        void (*AdjustReferenceCount)(CockpitMaterial*, int);
        void (*ResetSource)(CockpitMaterial*, void*, bool);
    }* methods;
};
struct CockpitTexture
{
    struct Methods
    {
        void* slots[2];
        void (*Release)(CockpitTexture*);
    }* methods;
};
struct CockpitMaterialProxy
{
    const void* methods;
    void* baseMaterial;
    CockpitMaterial* material;
    CockpitTexture* texture;
};
extern "C" char g_CockpitProxyMethods_141492FC8[];
extern "C" char g_BaseProxyMethods_1413E7598[];
extern "C" char g_LoadingProgressMethods_14148A740[];
extern "C" char g_ScriptElementsMethods_141493860[];
extern "C" char g_ScriptElementsPanelMethods_141491300[];
static ScriptElements* volatile g_ScriptElements_1693C2A98;
struct Surface
{
    struct Methods
    {
        void* slots[175];
        void (*ReleaseTexture)(Surface*, int);
    }* methods;
};
struct LoadingImage
{
    int texture;
    bool owned;
    byte padding[3];
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void UnloadResource_1407212C0(int);
extern "C" void DestroyBaseFrame_140927660(LoadingProgress*);
extern "C" void DestroyEditablePanel_14049E930(void*);
extern "C" void DestroyHudElement_1406F0B70(void*);
extern "C" void DestroyAutoText_140973670(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Delete_1401B3280(void*, size_t);
}

// @decomp va=0x140971fb0 symbol=DeleteLocalizedCountdown_140971FB0 status=matched name=HudAutoText_LocalizedCountdown::ScalarDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE LocalizedCountdown* DeleteLocalizedCountdown_140971FB0(LocalizedCountdown* timer, unsigned flags)
{
    timer->values[2].Clear();
    timer->values[1].Clear();
    timer->values[0].Clear();
    DestroyAutoText_140973670(timer);
    if (flags & 1)
        Delete_14117FCF0(timer, sizeof(*timer));
    return timer;
}

// @decomp va=0x14094afe0 symbol=ClearLoadingProgress_14094AFE0 status=matched name=sub_14094afe0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearLoadingProgress_14094AFE0(LoadingProgress* panel)
{
    for (int i = 0; i < panel->imageCount; ++i)
    {
        const auto& image = static_cast<LoadingImage*>(panel->images.data)[i];
        if (image.owned)
            g_Surface_14D40B3B0->methods->ReleaseTexture(g_Surface_14D40B3B0, image.texture);
    }
    panel->imageCount = 0;
    BufferCleanup::Purge(panel->images);
    panel->imagesLoaded = false;
}

// @decomp va=0x140949cb0 symbol=DeleteLoadingProgress_140949CB0 status=matched name=BaseModUI::LoadingProgress::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE LoadingProgress* DeleteLoadingProgress_140949CB0(LoadingProgress* panel, unsigned flags)
{
    panel->methods = g_LoadingProgressMethods_14148A740;
    ClearLoadingProgress_14094AFE0(panel);
    if (panel->resource != -1)
    {
        UnloadResource_1407212C0(panel->resource);
        panel->resource = -1;
    }
    panel->imageCount = 0;
    BufferCleanup::Purge(panel->images);
    BufferCleanup::Purge(panel->images);
    DestroyBaseFrame_140927660(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}

// @decomp va=0x14097a010 symbol=DeleteHudScriptElements_14097A010 status=matched name=CHudScriptElements::vfunc_0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptElements* DeleteHudScriptElements_14097A010(ScriptElements* element, unsigned flags)
{
    const void* methods = g_ScriptElementsMethods_141493860;
    g_ScriptElements_1693C2A98 = nullptr;
    element->methods = methods;
    element->panelMethods = g_ScriptElementsPanelMethods_141491300;
    DestroyEditablePanel_14049E930(&element->panelMethods);
    DestroyHudElement_1406F0B70(element);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            using namespace BufferCleanup;
            auto allocator = g_pMemAlloc;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            allocator->Free(element);
        }
        else
            Delete_1401B3280(element, sizeof(*element));
    }
    return element;
}






// @decomp va=0x140968160 symbol=DeleteCockpitMaterialProxy_140968160 status=matched name=CCockpitScreenMaterialProxy::vfunc_5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CockpitMaterialProxy* DeleteCockpitMaterialProxy_140968160(CockpitMaterialProxy* proxy, unsigned flags)
{
    proxy->methods = g_CockpitProxyMethods_141492FC8;
    if (proxy->material)
    {
        proxy->material->methods->ResetSource(proxy->material, nullptr, true);
        proxy->material->methods->AdjustReferenceCount(proxy->material, -1);
    }
    proxy->material = nullptr;
    if (proxy->texture)
        proxy->texture->methods->Release(proxy->texture);
    proxy->texture = nullptr;
    proxy->methods = g_BaseProxyMethods_1413E7598;
    proxy->baseMaterial = nullptr;
    if (flags & 1)
        Delete_14117FCF0(proxy, sizeof(*proxy));
    return proxy;
}

