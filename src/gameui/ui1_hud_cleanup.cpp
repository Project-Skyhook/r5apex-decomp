// Source Engine gameui: HudAutoText_LocalizedCountdown::ScalarDeletingDestructor, ClearLoadingProgress, BaseModUI::LoadingProgress::vfunc_37 (DeleteLoadingProgress), and 3 more helpers.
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
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[47];
        void (*SetParent)(Panel*, void*);
    } const* methods;
    byte reserved[0xfc];
    int scheme;
    byte reserved2[0x1e0];
};

struct ScriptElements
{
    const void* methods;
    byte enabled;
    byte reserved[3];
    int flags;
    int handle;
    const char* name;
    u16 state;
    void* data[3];
    int count;
    void* owner;
    Panel panel;
};
static_assert(offsetof(ScriptElements, panel) == 0x50, "Script panel offset");
static_assert(sizeof(ScriptElements) == 0x338, "Script elements size");

using Factory = void* (*)();
struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};
struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};
struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte reserved2[0x40];
    Factory factory;
};
struct AnimationVariable
{
    const char* name;
    const char* member;
    const char* type;
    const char* initialValue;
    bool isArray;
    void (*accessor)();
};

struct ClientMode
{
    struct Methods
    {
        void* slots[9];
        Panel* (*GetViewport)(ClientMode*);
    }* methods;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[14];
        int (*LoadScheme)(SchemeManager*, void*, const char*, const char*);
    }* methods;
};

extern "C" char g_HudElementMethods_1413FEDD0[];
extern "C" char g_ScriptElementsMethods_141493860[];
extern "C" char g_ScriptElementsPanelMethods_141491300[];
static ScriptElements* volatile g_ScriptElements_1693C2A98;
extern "C" ClientMode* g_ClientMode_167F508D8;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void EditablePanel_Init_14049E5B0(Panel*, void*, const char*);
extern "C" void* CreateScriptElements_14095BDF0();
extern "C" void GetDeltaLifetime_14095BE00();
extern "C" void* GetMessages_1404D4770();
extern "C" MessageMap* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" AnimationMap* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" VariableMap* FindVariables_1404D4540(void*, const char*);
extern "C" void AddAnimationVariable_1404A8040(AnimationMap*, const AnimationVariable&);
static bool messagesRegistered;
static bool animationsRegistered;
static bool variablesRegistered;
static bool lifetimeRegistered;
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

// @decomp va=0x140971fb0 symbol=DeleteLocalizedCountdown_140971FB0 status=cleaned name=HudAutoText_LocalizedCountdown::ScalarDeletingDestructor subsys=hud_and_rui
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

// @decomp va=0x14094afe0 symbol=ClearLoadingProgress_14094AFE0 status=cleaned name=ClearLoadingProgress subsys=hud_and_rui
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

// @decomp va=0x140949cb0 symbol=DeleteLoadingProgress_140949CB0 status=cleaned name=BaseModUI::LoadingProgress::vfunc_37 subsys=hud_and_rui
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

// @decomp va=0x14097a010 symbol=DeleteHudScriptElements_14097A010 status=cleaned name=CHudScriptElements::vfunc_0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptElements* DeleteHudScriptElements_14097A010(ScriptElements* element, unsigned flags)
{
    const void* methods = g_ScriptElementsMethods_141493860;
    g_ScriptElements_1693C2A98 = nullptr;
    element->methods = methods;
    element->panel.methods = reinterpret_cast<const Panel::Methods*>(g_ScriptElementsPanelMethods_141491300);
    DestroyEditablePanel_14049E930(&element->panel);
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






// @decomp va=0x140968160 symbol=DeleteCockpitMaterialProxy_140968160 status=cleaned name=CCockpitScreenMaterialProxy::vfunc_5 subsys=hud_and_rui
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

// @decomp va=0x140979de0 symbol=HudScriptElements_Init_140979DE0 status=cleaned name=CHudScriptElements::CHudScriptElements subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptElements* HudScriptElements_Init_140979DE0(ScriptElements* elements)
{
    const char* name = "CHudScriptElements";
    elements->methods = g_HudElementMethods_1413FEDD0;
    elements->data[0] = nullptr;
    elements->data[1] = nullptr;
    elements->data[2] = nullptr;
    elements->count = 0;
    elements->owner = nullptr;
    elements->enabled = false;
    elements->flags = 0;
    elements->name = name;
    elements->handle = -1;
    elements->state = 0;
    EditablePanel_Init_14049E5B0(&elements->panel, nullptr, name);
    elements->methods = g_ScriptElementsMethods_141493860;
    elements->panel.methods = reinterpret_cast<const Panel::Methods*>(g_ScriptElementsPanelMethods_141491300);
    if (!messagesRegistered)
    {
        messagesRegistered = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), name);
        entry->factory = CreateScriptElements_14095BDF0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "EditablePanel");
    }
    if (!animationsRegistered)
    {
        animationsRegistered = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), name);
        entry->factory = CreateScriptElements_14095BDF0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "EditablePanel");
    }
    if (!variablesRegistered)
    {
        variablesRegistered = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), name);
        entry->factory = CreateScriptElements_14095BDF0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "EditablePanel");
    }
    if (!lifetimeRegistered)
    {
        lifetimeRegistered = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), name);
        AnimationVariable lifetime = { "delta_lifetime", "m_flDeltaLifetime", "float", "2.0", false, GetDeltaLifetime_14095BE00 };
        AddAnimationVariable_1404A8040(entry, lifetime);
    }
    auto mode = g_ClientMode_167F508D8;
    auto viewport = mode->methods->GetViewport(mode);
    auto methods = elements->panel.methods;
    if (viewport)
        methods->SetParent(&elements->panel, viewport->methods->Handle(viewport));
    else
        methods->SetParent(&elements->panel, nullptr);
    auto manager = g_SchemeManager_14D40B3A8;
    elements->flags = 0;
    g_ScriptElements_1693C2A98 = elements;
    const int scheme = manager->methods->LoadScheme(manager, nullptr, "resource/HudScriptedScheme.res", "HudScriptedScheme");
    if (scheme != elements->panel.scheme)
        elements->panel.scheme = scheme;
    return elements;
}







