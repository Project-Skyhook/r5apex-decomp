// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <stdlib.h>
#include <intrin.h>

// --- Merged from ui1_gameui_panel_actions.cpp ---
namespace src_u0 {
// Source Engine gameui: CPlayerList::vfunc_270 (PlayerList_SelectPanel), FindFirstVisiblePlayer, FindLastVisiblePlayer, and 3 more helpers.

namespace
{
struct PlayerList;
struct PlayerRow
{
    struct Methods
    {
        void* (*Handle)(PlayerRow*);
        void* slots[37];
        void (*SetVisible)(PlayerRow*, bool);
        void* slots2[10];
        void (*SetParent)(PlayerRow*, PlayerRow*);
        void* slots3[4];
        void (*AddActionSignalTarget)(PlayerRow*, PlayerList*);
        void* slots4[17];
        void (*InvalidateLayout)(PlayerRow*, bool, bool);
        void* slots5[69];
        void (*OnAddedToList)(PlayerRow*, bool);
    }* methods;
    byte reserved[0x1fc];
    float alpha;
    byte reserved2[0x30];
    void* navigationContext;
};
struct PlayerList
{
    struct Methods
    {
        void* slotsA[24];
        const char* (*GetName)(PlayerList*);
        void* slots0[47];
        void (*InvalidateLayout)(PlayerList*, bool, bool);
        void* slots1[196];
        bool (*SelectRow)(PlayerList*, u16, int, bool, bool, bool);
    }* methods;
    byte reserved[0x230];
    void* navigationContext;
    byte reservedContext[0xa8];
    PlayerRow** rows;
    byte reserved2[0x10];
    int count;
    byte reserved3[0x84];
    PlayerRow* viewport;
    byte reserved4[0x2c];
    byte visibilityFlags;
    byte reserved5[3];
    u16 selectedIndex;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[3];
        void (*GetPosition)(PanelManager*, void*, int*, int*);
        void* slots2[8];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void UpdatePlayerList_1409442B0(PlayerList*);
extern "C" int UtlVecAddU64_1401e97e0(void*, const void*);
extern "C" void* SetString_140472DC0(void*, const char*, const char*, const char*);
extern "C" void PostPlayerListMessage_1404C4FB0(PlayerList*, void*);
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;
static FORCEINLINE void GetPosition(PlayerRow* panel, int& x, int& y)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetPosition(manager, panel->methods->Handle(panel), &x, &y);
}

static FORCEINLINE void GetSize(PlayerRow* panel, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
}

static FORCEINLINE bool IsVisible(PlayerList* list, PlayerRow* row, bool requireFullyVisible)
{
    int viewportHeight, viewportX, viewportWidth, rowX, rowWidth;
    int rowY, viewportY, rowHeight;
    GetPosition(list->viewport, viewportX, viewportY);
    GetSize(list->viewport, viewportWidth, viewportHeight);
    int height = viewportHeight;
    GetPosition(row, rowX, rowY);
    GetSize(row, rowWidth, rowHeight);
    if (requireFullyVisible)
        return rowY >= viewportY && rowY + rowHeight <= viewportY + height;
    if (rowY >= viewportY && rowY < viewportY + height)
        return true;
    int rowBottom = rowY + rowHeight;
    return rowBottom > viewportY && rowBottom <= viewportY + height;
}
}

// @decomp va=0x140942110 symbol=PlayerList_SelectPanel_140942110 status=cleaned name=CPlayerList::vfunc_270 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool PlayerList_SelectPanel_140942110(PlayerList* list, void* panel)
{
    for (int i = 0; i < list->count; ++i)
    {
        if (panel == list->rows[i])
            return list->methods->SelectRow(list, static_cast<u16>(i), 1, true, true, false);
    }
    return false;
}


// @decomp va=0x140943590 symbol=FindFirstVisiblePlayer_140943590 status=cleaned name=FindFirstVisiblePlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int FindFirstVisiblePlayer_140943590(PlayerList* list, bool requireFullyVisible)
{
    for (int i = 0; i < list->count; ++i)
    {
        auto row = list->rows[i];
        if (row && IsVisible(list, row, requireFullyVisible))
            return i;
    }
    return 0;
}

// @decomp va=0x140943710 symbol=FindLastVisiblePlayer_140943710 status=cleaned name=FindLastVisiblePlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int FindLastVisiblePlayer_140943710(PlayerList* list, bool requireFullyVisible)
{
    for (int i = list->count; i > 0; )
    {
        --i;
        auto row = list->rows[i];
        if (row && IsVisible(list, row, requireFullyVisible))
            return i;
    }
    return 0;
}

// @decomp va=0x140943470 symbol=PlayerList_UpdateVisibleRows_140943470 status=cleaned name=CPlayerList::vfunc_283 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PlayerList_UpdateVisibleRows_140943470(PlayerList* list)
{
    int first = FindFirstVisiblePlayer_140943590(list, false);
    int last = FindLastVisiblePlayer_140943710(list, false);
    int y = 0, x;
    auto firstRow = static_cast<u16>(first) < list->count ? list->rows[static_cast<u16>(first)] : nullptr;
    if (firstRow)
    {
        auto manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        methods->GetPosition(manager, firstRow->methods->Handle(firstRow), &x, &y);
    }
    for (int i = 0; i < static_cast<u16>(list->count); ++i)
    {
        if (static_cast<u16>(i) >= list->count)
            continue;
        auto row = list->rows[static_cast<u16>(i)];
        if (!row)
            continue;
        if (i >= first && i <= last)
        {
            row->methods->SetVisible(row, true);
            if (list->visibilityFlags & 4)
                row->alpha = 255.0f;
        }
        else
        {
            row->methods->SetVisible(row, false);
            if (list->visibilityFlags & 4)
                row->alpha = 0.0f;
        }
    }
}


// @decomp va=0x140943e60 symbol=PlayerList_SortRows_140943E60 status=cleaned name=CPlayerList::vfunc_272 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PlayerList_SortRows_140943E60(PlayerList* list, bool (*less)(PlayerRow*, PlayerRow*))
{
    for (int pass = 0; pass < list->count - 1; ++pass)
    {
        for (int i = 0; i < list->count - pass - 1; ++i)
        {
            if (less(list->rows[i + 1], list->rows[i]))
            {
                auto row = list->rows[i];
                list->rows[i] = list->rows[i + 1];
                list->rows[i + 1] = row;
            }
        }
    }
    UpdatePlayerList_1409442B0(list);
    list->methods->InvalidateLayout(list, false, false);
}


// @decomp va=0x1409423e0 symbol=PlayerList_AddRow_1409423E0 status=cleaned name=CPlayerList::vfunc_264 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 PlayerList_AddRow_1409423E0(PlayerList* list, PlayerRow* row, bool immediate)
{
    auto item = row;
    list->selectedIndex = static_cast<u16>(UtlVecAddU64_1401e97e0(&list->rows, &row));
    item->navigationContext = list->navigationContext;
    item->methods->SetParent(item, list->viewport);
    item->methods->InvalidateLayout(item, false, immediate);
    UpdatePlayerList_1409442B0(list);
    list->methods->InvalidateLayout(list, false, false);
    auto message = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    PostPlayerListMessage_1404C4FB0(list, message ? SetString_140472DC0(message, "OnItemAdded", "panelName", list->methods->GetName(list)) : nullptr);
    item->methods->AddActionSignalTarget(item, list);
    item->methods->OnAddedToList(item, true);
    return list->selectedIndex;
}
} // namespace src_u0

// --- Merged from ui1_hud_cleanup.cpp ---
namespace src_u1 {
// Source Engine gameui: HudAutoText_LocalizedCountdown::ScalarDeletingDestructor, ClearLoadingProgress, BaseModUI::LoadingProgress::vfunc_37 (DeleteLoadingProgress), and 3 more helpers.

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
} // namespace src_u1

// --- Merged from ui1_hud_create_child_large.cpp ---
namespace src_u2 {
// Source Engine gameui: CClientScriptHud::CreateHudElementWithinPanelByName implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[18];
        void (*PostMessage)(Panel*, Panel*, void*, float);
    }* methods;
    byte pad[0x148];
    void* elements[4];
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

namespace
{
struct ScriptHud
{
    Panel* root;
    byte reserved[0xfa20];
    int index;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
    void* script;
};
struct HudRoot
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" HudRoot* g_Root_1693C2A98;
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* CreateHudElement_14098DBA0(ScriptHud*, Panel*);
}

// @decomp va=0x14098dc90 symbol=CreateChild_14098DC90 status=cleaned name=CClientScriptHud::CreateHudElementWithinPanelByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE HudElement* CreateChild_14098DC90(ScriptHud* hud, Panel* panel, const char* name)
{
    if (auto item = Find(panel, name))
        return CreateHudElement_14098DBA0(hud, item);
    Report_1408DDB70("HudElement \"%s\" could not be found on panel \"%s\".", name, panel->methods->Name(panel));
    return nullptr;
}
} // namespace src_u2

// --- Merged from ui1_hud_distance_large.cpp ---
namespace src_u3 {
// Source Engine gameui: SetAutoTextVector and SetAutoTextEntity implementations.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[193];
        bool (*IsLabel)(Panel*);
    }* methods;
};

struct AutoText
{
    virtual ~AutoText() = default;
    void* reserved;
    AutoText* next;
    AutoText* previous;
};

struct Element
{
    byte reserved[0x28];
    Panel* panel;
    byte pad[0x128];
    AutoText* text;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte g_HudType_142337A70;
extern "C" Element* GetNative_141056980(void*, void*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" AutoText* g_First_14D4E6D00;
extern "C" AutoText* InitVector_140972F70(void*, Panel*, const void*, const char*, bool);
extern "C" AutoText* InitEntity_140973290(void*, Panel*, const void*, const char*, bool);

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE AutoText* Create(Panel* panel, const void* target, const char* format, bool precise)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto memory = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, size);
    return memory ? init(memory, panel, target, format, precise) : nullptr;
}

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE void Update(Element* item, const void* target, int type, const char* format, const char* error)
{
    if (item->text)
    {
        delete item->text;
        item->text = nullptr;
    }
    auto panel = item->panel;
    if (panel && panel->methods->IsLabel(panel))
    {
        switch (type)
        {
        case 43:
            item->text = Create<size, init>(panel, target, format, false);
            break;
        case 44:
            item->text = Create<size, init>(panel, target, format, true);
            break;
        default:
            Report_1408DDB70(error);
            break;
        }
    }
    auto text = item->text;
    if (text && !text->next && !text->previous && g_First_14D4E6D00 != text)
    {
        if (g_First_14D4E6D00)
            g_First_14D4E6D00->previous = text;
        text->next = g_First_14D4E6D00;
        g_First_14D4E6D00 = text;
    }
}
}

// @decomp va=0x14097e390 symbol=SetAutoTextVector_14097E390 status=cleaned name=SetAutoTextVector subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetAutoTextVector_14097E390(Element* item, const void* target, int type, const char* format)
{
    Update<0x58, InitVector_140972F70>(item, target, type, format,
        "SetAutoTextVector must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}

// @decomp va=0x14097e680 symbol=SetAutoTextEntity_14097E680 status=cleaned name=SetAutoTextEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetAutoTextEntity_14097E680(Element* item, const void* target, int type, const char* format)
{
    Update<0x50, InitEntity_140973290>(item, target, type, format,
        "SetAutoTextEntity must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}
} // namespace src_u3

// --- Merged from ui1_hud_distance_script_large.cpp ---
namespace src_u4 {
// Source Engine gameui: ScriptSetAutoTextVector and ScriptSetAutoTextEntity implementations.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[193];
        bool (*IsLabel)(Panel*);
    }* methods;
};

struct AutoText
{
    virtual ~AutoText() = default;
    void* reserved;
    AutoText* next;
    AutoText* previous;
};

struct Element
{
    byte reserved[0x28];
    Panel* panel;
    byte pad[0x128];
    AutoText* text;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte g_HudType_142337A70;
extern "C" Element* GetNative_141056980(void*, void*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" AutoText* g_First_14D4E6D00;
extern "C" AutoText* InitVector_140972F70(void*, Panel*, const void*, const char*, bool);
extern "C" AutoText* InitEntity_140973290(void*, Panel*, const void*, const char*, bool);

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE AutoText* Create(Panel* panel, const void* target, const char* format, bool precise)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto memory = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, size);
    return memory ? init(memory, panel, target, format, precise) : nullptr;
}

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE void Update(Element* item, const void* target, int type, const char* format, const char* error)
{
    if (item->text)
    {
        delete item->text;
        item->text = nullptr;
    }
    auto panel = item->panel;
    if (panel && panel->methods->IsLabel(panel))
    {
        switch (type)
        {
        case 43:
            item->text = Create<size, init>(panel, target, format, false);
            break;
        case 44:
            item->text = Create<size, init>(panel, target, format, true);
            break;
        default:
            Report_1408DDB70(error);
            break;
        }
    }
    auto text = item->text;
    if (text && !text->next && !text->previous && g_First_14D4E6D00 != text)
    {
        if (g_First_14D4E6D00)
            g_First_14D4E6D00->previous = text;
        text->next = g_First_14D4E6D00;
        g_First_14D4E6D00 = text;
    }
}
}

// @decomp va=0x14097e200 symbol=ScriptSetAutoTextVector_14097E200 status=cleaned name=ScriptSetAutoTextVector subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScriptSetAutoTextVector_14097E200(void* object, const void* target, int type, const char* format)
{
    auto item = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!item)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return;
    }
    Update<0x58, InitVector_140972F70>(item, target, type, format,
        "SetAutoTextVector must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}

// @decomp va=0x14097e4f0 symbol=ScriptSetAutoTextEntity_14097E4F0 status=cleaned name=ScriptSetAutoTextEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScriptSetAutoTextEntity_14097E4F0(void* object, const void* target, int type, const char* format)
{
    auto item = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!item)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return;
    }
    Update<0x50, InitEntity_140973290>(item, target, type, format,
        "SetAutoTextEntity must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}
} // namespace src_u4

// --- Merged from ui1_hud_element_tree.cpp ---
namespace src_u5 {
// Source Engine gameui: RemoveHudElement and RemoveAllHudElements implementations.

namespace
{
struct HudElement;
struct ScriptHud
{
    byte reserved[0x18];
    HudElement* elements[8000];
    int count;
    void* vm;
    int index;
};
struct HudElement
{
    virtual ~HudElement() = 0;
    byte reserved[0x18];
    int index;
    byte reserved2[0xc];
    s64 scriptHandle;
    ScriptHud* hud;
    HudElement* parent;
    HudElement* firstChild;
    HudElement* previous;
    HudElement* next;
};
extern "C" void ReleaseScriptInstance_1410567B0(void*, s64);
}

extern "C" void RemoveHudElement_14098E480(ScriptHud*, HudElement*);

namespace
{
static FORCEINLINE int DeleteElement(ScriptHud* hud, HudElement* element)
{
    while (element->firstChild)
        RemoveHudElement_14098E480(hud, element->firstChild);

    if (element->previous)
        element->previous->next = element->next;
    if (element->next)
        element->next->previous = element->previous;
    if (element->parent && element->parent->firstChild == element)
        element->parent->firstChild = element->next;

    s64 handle = element->scriptHandle;
    int index = element->index;
    element->index = -1;
    if (handle != -1)
        ReleaseScriptInstance_1410567B0(hud->vm, handle);
    element->scriptHandle = -1;
    delete element;
    return index;
}
}

// @decomp va=0x14098e480 symbol=RemoveHudElement_14098E480 status=cleaned name=RemoveHudElement subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RemoveHudElement_14098E480(ScriptHud* hud, HudElement* element)
{
    int index = DeleteElement(hud, element);
    if (index < --hud->count)
    {
        auto last = hud->elements[hud->count];
        hud->elements[index] = last;
        last->index = index;
    }
}

// @decomp va=0x14098e560 symbol=RemoveAllHudElements_14098E560 status=cleaned name=RemoveAllHudElements subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RemoveAllHudElements_14098E560(ScriptHud* hud)
{
    while (hud->count)
    {
        auto element = hud->elements[hud->count - 1];
        int index = DeleteElement(hud, element);
        --hud->count;
        if (index < hud->count)
        {
            auto last = hud->elements[hud->count];
            hud->elements[index] = last;
            last->index = index;
        }
    }
}
} // namespace src_u5

// --- Merged from ui1_hud_has_child_large.cpp ---
namespace src_u6 {
// Source Engine gameui: HasChild implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[18];
        void (*PostMessage)(Panel*, Panel*, void*, float);
    }* methods;
    byte pad[0x148];
    void* elements[4];
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

namespace
{
struct ScriptHud
{
    Panel* root;
    byte reserved[0xfa20];
    int index;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
    void* script;
};
struct HudRoot
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" HudRoot* g_Root_1693C2A98;
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* CreateHudElement_14098DBA0(ScriptHud*, Panel*);
}

// @decomp va=0x14098dfb0 symbol=HasChild_14098DFB0 status=cleaned name=HasChild subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HasChild_14098DFB0(HudElement* element, const char* name)
{
    return Find(element->panel, name) != nullptr;
}
} // namespace src_u6

// --- Merged from ui1_hud_list_item.cpp ---
namespace src_u7 {
// Source Engine gameui: CClientScriptHudElement::GetListItem implementation.

namespace
{
struct ListPanel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*GetName)(ListPanel*);
        void* slots1[174];
        bool (*IsList)(ListPanel*);
    }* methods;
    byte reserved[0x2e0];
    void** items;
    byte reserved2[0x10];
    int count;
};
struct HudElement
{
    byte reserved[0x28];
    ListPanel* panel;
    void* scriptObject;
    void* hud;
};
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* FindHudElement_14098E380(void*, void*);
}

// @decomp va=0x140984920 symbol=HudElement_GetListItem_140984920 status=cleaned name=CClientScriptHudElement::GetListItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudElement_GetListItem_140984920(HudElement* element, int index)
{
    bool isList = element->panel->methods->IsList(element->panel);
    auto list = element->panel;
    if (!isList)
    {
        Report_1408DDB70("Hud element is not a list. (%s)", list->methods->GetName(list));
        return nullptr;
    }
    if (index < 0 || index >= static_cast<u16>(list->count))
    {
        Report_1408DDB70("Index %i is invalid (max %i)", index, static_cast<u16>(list->count));
        return nullptr;
    }
    auto row = static_cast<u16>(index) < list->count ? list->items[static_cast<u16>(index)] : nullptr;
    auto child = FindHudElement_14098E380(element->hud, row);
    return child ? child->scriptObject : nullptr;
}
} // namespace src_u7

// --- Merged from ui1_hud_panel_events.cpp ---
namespace src_u8 {
// Source Engine gameui: CHudScriptElements::vfunc_5 (HudElements_ClearChildren) and GridButton::vfunc_295 (GridButton_Activate) implementations.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[14];
        void (*RequestFocus)(Panel*, int);
        void* slots1[54];
        bool (*HasFocus)(Panel*);
        bool (*ContainsFocus)(Panel*, Panel*);
        void* slots2[14];
        void (*DeletePanel)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots[4];
        void* (*GetFocus)(Input*);
    }* methods;
};
struct HudScriptElements
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" char g_Module_167F4FAF0[];
extern "C" void ActivateButton_140497E90(Panel*);
}

// @decomp va=0x14099ba90 symbol=HudElements_ClearChildren_14099BA90 status=cleaned name=CHudScriptElements::vfunc_5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElements_ClearChildren_14099BA90(HudScriptElements* elements)
{
    int index = 0;
    auto panel = &elements->panel;
    for (; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        child->methods->DeletePanel(child);
    }
}

// @decomp va=0x140948440 symbol=GridButton_Activate_140948440 status=cleaned name=GridButton::vfunc_295 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GridButton_Activate_140948440(Panel* button)
{
    if (!button->methods->HasFocus(button))
    {
        auto input = g_Input_14D40B3B8;
        auto manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto focus = methods->Resolve(manager, input->methods->GetFocus(input), "ClientDLL");
        if (!focus || focus->methods->ContainsFocus(focus, button))
            return;
        button->methods->RequestFocus(button, 0);
    }
    ActivateButton_140497E90(button);
}
} // namespace src_u8

// --- Merged from ui1_hud_progress_bar.cpp ---
namespace src_u9 {
// Source Engine gameui: vgui::CHudProgressBar::vfunc_134 (HudProgressBar_PaintBackground) implementation.

namespace
{
struct ProgressBar
{
    struct Methods
    {
        void* (*Handle)(ProgressBar*);
    }* methods;
    byte reserved1[0xdc];
    u32 color;
    byte reserved2[0x2d0];
    int textureIds[4];
    void* textureData[4];
    int textureSizes[4];
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots0[13];
        void (*SetColor)(Surface*, u32);
        void* slots1[2];
        void (*FilledRect)(Surface*, int, int, int, int);
        void* slots2[26];
        void (*BindTexture)(Surface*, int);
        void* slot;
        void (*TexturedRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelManager* g_PanelManager_14D40B358;
}

// @decomp va=0x140977730 symbol=HudProgressBar_PaintBackground_140977730 status=cleaned name=vgui::CHudProgressBar::vfunc_134 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudProgressBar_PaintBackground_140977730(ProgressBar* bar)
{
    int height, width;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, bar->methods->Handle(bar), &width, &height);
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bar->color);
    int texture = bar->textureIds[0];
    auto surface = g_Surface_14D40B3B0;
    if (texture == -1)
    {
        surface->methods->FilledRect(surface, 0, 0, width, height);
        return;
    }
    int alternateTexture = bar->textureIds[1];
    surface->methods->BindTexture(surface, alternateTexture == -1 ? texture : alternateTexture);
    g_Surface_14D40B3B0->methods->TexturedRect(g_Surface_14D40B3B0, 0, 0, width, height);
}
} // namespace src_u9

// --- Merged from ui1_hud_resource_cleanup.cpp ---
namespace src_u10 {
// Source Engine gameui: ClearHudResources implementation.

namespace
{
struct HudResourceArray
{
    BufferCleanup::Buffer memory;
    size_t count;
    byte additionalData[1];
};
extern "C" void ClearResourceData_1409A3D20(void*);
}

// @decomp va=0x1409b0730 symbol=ClearHudResources_1409B0730 status=cleaned name=ClearHudResources subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearHudResources_1409B0730(HudResourceArray* array)
{
    ClearResourceData_1409A3D20(array->additionalData);
    array->count = 0;
    BufferCleanup::Purge(array->memory);
}
} // namespace src_u10

// --- Merged from ui1_hud_script_child_large.cpp ---
namespace src_u11 {
// Source Engine gameui: ScriptHasChild implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[18];
        void (*PostMessage)(Panel*, Panel*, void*, float);
    }* methods;
    byte pad[0x148];
    void* elements[4];
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

namespace
{
struct ScriptHud
{
    Panel* root;
    byte reserved[0xfa20];
    int index;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
    void* script;
};
struct HudRoot
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" HudRoot* g_Root_1693C2A98;
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* CreateHudElement_14098DBA0(ScriptHud*, Panel*);
}

extern "C" byte g_HudType_142337A70;
extern "C" HudElement* GetNative_141056980(void*, void*, void*);

// @decomp va=0x14098dea0 symbol=ScriptHasChild_14098DEA0 status=cleaned name=ScriptHasChild subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ScriptHasChild_14098DEA0(void* object, const char* name)
{
    auto element = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!element)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return false;
    }
    return Find(element->panel, name) != nullptr;
}
} // namespace src_u11

// --- Merged from ui1_hud_set_position.cpp ---
namespace src_u12 {
// Source Engine gameui: CClientScriptHudElement::SetPos implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[24];
        const char* (*Name)(Panel*);
    }* methods;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
struct AnimationController
{
    byte reserved[0x2e8];
    u16 xPositionSymbol;
    u16 yPositionSymbol;
};
extern "C" void SetPosition_1404C37E0(Panel*, int, int);
extern "C" AnimationController* AnimationController_1404847A0();
extern "C" void StopAnimation_140487C80(AnimationController*, Panel*, u16, u16);
extern "C" void Report_1408DDB70(const char*, ...);
}

// @decomp va=0x140981580 symbol=HudElement_SetPos_140981580 status=cleaned name=CClientScriptHudElement::SetPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetPos_140981580(HudElement* element, int x, int y)
{
    const int limit = 32768;
    if (abs(x) > limit || abs(y) > limit)
    {
        auto panel = element->panel;
        Report_1408DDB70("Hud element %s position [%d, %d] is out of range [%d, %d]", panel->methods->Name(panel), x, y, limit, limit);
        return;
    }

    SetPosition_1404C37E0(element->panel, x, y);
    auto panel = element->panel;
    auto controller = AnimationController_1404847A0();
    StopAnimation_140487C80(controller, panel, controller->xPositionSymbol, 0xffff);
    panel = element->panel;
    controller = AnimationController_1404847A0();
    StopAnimation_140487C80(controller, panel, controller->yPositionSymbol, 0xffff);
}
} // namespace src_u12

// --- Merged from ui1_hud_size_scale.cpp ---
namespace src_u13 {
// Source Engine gameui: HudElement::GetWidthScaleRatio and HudElement::GetHeightScaleRatio implementations.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
    byte reserved[0x13c];
    int widthScale, heightScale;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE float Ratio(int size, int scale)
{
    return static_cast<float>(size) / static_cast<float>(scale);
}
}

// @decomp va=0x140985130 symbol=HudMethod_140985130 status=cleaned name=HudElement::GetWidthScaleRatio subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudMethod_140985130(HudElement* element)
{
    auto panel = element->panel;
    auto manager = g_PanelManager_14D40B358;
    auto panelMethods = manager->methods;
    int width, height;
    panelMethods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
    return Ratio(width, element->panel->widthScale);
}

// @decomp va=0x1409851e0 symbol=HudMethod_1409851E0 status=cleaned name=HudElement::GetHeightScaleRatio subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudMethod_1409851E0(HudElement* element)
{
    auto panel = element->panel;
    auto manager = g_PanelManager_14D40B358;
    auto panelMethods = manager->methods;
    int height, width;
    panelMethods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
    return Ratio(height, element->panel->heightScale);
}
} // namespace src_u13

// --- Merged from ui1_hud_text_lookup.cpp ---
namespace src_u14 {
// Source Engine gameui: HudElement_GetTextBuffer implementation.

namespace
{
struct TextBuffer
{
    char* data;
    volatile s64 capacity;
    s64 growSize;
    s64 size;
};

struct HudPanel
{
    byte reserved[0x258];
    TextBuffer text;
};

struct HudElement
{
    byte reserved[0x28];
    HudPanel* panel;
};

extern "C" void UtlBuffer_Grow_1401C8320(TextBuffer*, s64);
}

// @decomp va=0x14097e0b0 symbol=HudElement_GetTextBuffer_14097E0B0 status=cleaned name=HudElement_GetTextBuffer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElement_GetTextBuffer_14097E0B0(HudElement* element)
{
    auto& text = element->panel->text;
    if (text.size == 0)
    {
        static_cast<volatile TextBuffer&>(text).size = 1;
        auto capacity = text.capacity;
        if (capacity < 1)
        {
            UtlBuffer_Grow_1401C8320(&text, 1 - capacity);
            capacity = text.capacity;
            if (capacity < 1)
                text.size = capacity;
        }
        text.data[0] = '\0';
    }
    return text.data;
}
} // namespace src_u14

// --- Merged from ui1_hybrid_button_large.cpp ---
namespace src_u15 {
// Source Engine gameui: BaseModHybridButton_Init implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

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

struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
extern "C" void OnSiblingOpened_140496C54();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
extern "C" void* Button_Init_140496FF0(void*, void*, const char*, const char*, void*, const char*);
extern "C" void Configure_140944B10(Panel*);
static bool g_SiblingRegistered_1696E9B08;

struct Item
{
    void* data;
    size_t capacity, growSize, count;
};

struct HybridButton : Panel
{
    byte reserved0[0x224];
    int id;
    byte reserved1[0x18];
    volatile unsigned color;
    unsigned colors[8];
    unsigned state;
    byte reserved2;
    byte flags2[4];
    byte reserved3[0x33];
    Item text;
    void* reserved4;
    void* entries;
    size_t capacity, growSize;
    int count;
    Item items[10];
};
extern "C" Panel::Methods g_BaseModHybridButtonMethods_141488110;
extern "C" void* CreateBaseModHybridButton_140926CE0();
static bool g_MessagesRegistered_1696E97FD;
static bool g_AnimationsRegistered_1696E9BC0;
static bool g_VariablesRegistered_1696E9B75;
}

// @decomp va=0x140944860 symbol=BaseModHybridButton_Init_140944860 status=cleaned name=BaseModHybridButton_Init subsys=hud_and_rui
extern "C" DECOMP_NOINLINE HybridButton* BaseModHybridButton_Init_140944860(HybridButton* self, Panel* parent, const char* name, const char* text)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_BaseModHybridButtonMethods_141488110;

    if (!g_MessagesRegistered_1696E97FD)
    {
        g_MessagesRegistered_1696E97FD = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Button");
    }

    if (!g_AnimationsRegistered_1696E9BC0)
    {
        g_AnimationsRegistered_1696E9BC0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Button");
    }

    if (!g_VariablesRegistered_1696E9B75)
    {
        g_VariablesRegistered_1696E9B75 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Button");
    }

    if (!g_SiblingRegistered_1696E9B08)
    {
        g_SiblingRegistered_1696E9B08 = true;
        Handler handler = { OnSiblingOpened_140496C54, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModHybridButton");
        alignas(16) Message msg;
        msg.name = "OnSiblingHybridButtonOpened";
        msg.handler = handler;
        msg.count = 0;
        msg.type = 0;
        msg.argument = nullptr;
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    self->id = -1;
    self->color = 0;
    self->colors[0] = 0;
    self->colors[1] = 0;
    self->colors[2] = 0;
    self->colors[3] = 0;
    self->colors[4] = 0;
    self->colors[5] = 0;
    self->colors[6] = 0;
    self->colors[7] = 0;
    self->state = 0;
    self->flags2[0] = false;
    self->flags2[1] = false;
    self->flags2[2] = false;
    self->flags2[3] = false;
    self->text.data = nullptr;
    self->text.capacity = 0;
    self->text.growSize = 0;
    self->text.count = 0;
    self->entries = nullptr;
    self->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    Item* item = self->items;
    size_t remaining = _mm_cvtsi128_si64(_mm_cvtsi64_si128(10));
    do
    {
        item->data = nullptr;
        item->capacity = 0;
        item->growSize = 0;
        item->count = 0;
        ++item;
    } while (--remaining);
    Configure_140944B10(self);
    return self;
}
} // namespace src_u15

// --- Merged from ui1_mouse_capture_large.cpp ---
namespace src_u16 {
// Source Engine gameui: CMouseMovementCapturePanel_Create implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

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
extern "C" Panel::Methods g_CMouseMovementCapturePanelMethods_14148FB18;
extern "C" void* CreateCMouseMovementCapturePanel_140979A90();
static bool g_MessagesRegistered_1696E9C79;
static bool g_AnimationsRegistered_1696E9C7A;
static bool g_VariablesRegistered_1696E9BC6;
}

// @decomp va=0x140979c90 symbol=CMouseMovementCapturePanel_Create_140979C90 status=cleaned name=CMouseMovementCapturePanel_Create subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* CMouseMovementCapturePanel_Create_140979C90()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x288));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_CMouseMovementCapturePanelMethods_14148FB18;

        if (!g_MessagesRegistered_1696E9C79)
        {
            g_MessagesRegistered_1696E9C79 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696E9C7A)
        {
            g_AnimationsRegistered_1696E9C7A = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696E9BC6)
        {
            g_VariablesRegistered_1696E9BC6 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        reinterpret_cast<byte*>(self)[0x284] = 0;
        return self;
    }
    return nullptr;
}
} // namespace src_u16

// --- Merged from ui1_option_panel.cpp ---
namespace src_u17 {
// Source Engine gameui: OptionPanel_SetActiveOption implementation.

namespace
{
struct DragTarget
{
    struct Methods
    {
        void* reserved;
        void (*OnDragEvent)(DragTarget*, int);
    }* methods;
};

struct OptionPanel
{
    byte reserved[0x150];
    DragTarget* dragTargets[2];
    byte reserved2[0x348];
    int activeOption;
};
}

// @decomp va=0x140948b50 symbol=OptionPanel_SetActiveOption_140948B50 status=cleaned name=OptionPanel_SetActiveOption subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void OptionPanel_SetActiveOption_140948B50(OptionPanel* panel, int option)
{
    if (panel->activeOption == option)
        return;
    panel->activeOption = option;
    auto targets = panel->dragTargets;
    auto remaining = sizeof(panel->dragTargets) / sizeof(panel->dragTargets[0]);
    do
    {
        auto target = *targets;
        if (target)
            target->methods->OnDragEvent(target, 3);
        ++targets;
    } while (--remaining);
}
} // namespace src_u17

// --- Merged from ui1_panel_list_apply_settings.cpp ---
namespace src_u18 {
// Source Engine gameui: BaseModUI::GenericPanelList::vfunc_95 (GenericPanelList_ApplySettings) implementation.

namespace
{
struct Settings
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte padding[0xc];
    signed char type;
};

struct Panel
{
    struct Methods
    {
        void* reserved[6];
        void (*ApplySettings)(Panel*, Settings*);
    }* methods;
    byte pad[0x90];
    u32 flags;
};

struct GenericPanelList
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(GenericPanelList*);
        void* slots1[50];
        void (*SetPaintBackground)(GenericPanelList*, bool);
        void* slots2[198];
        void (*SetScrollPosition)(GenericPanelList*, int);
    }* methods;
    byte reserved[0x92];
    u8 proportionalFlags;
    byte reserved2[0x1e5];
    Panel* backdrop;
    byte reserved3[0x100];
    Panel* scrollPanel;
    byte reserved4[0x28];
    int panelBorder;
    byte reserved5[7];
    bool wrap;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void Panel_ApplySettings_1404CA510(GenericPanelList*, Settings*);
extern "C" Settings* FindSetting_1404744E0(Settings*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(Settings* value)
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

// @decomp va=0x140942ff0 symbol=GenericPanelList_ApplySettings_140942FF0 status=cleaned name=BaseModUI::GenericPanelList::vfunc_95 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GenericPanelList_ApplySettings_140942FF0(GenericPanelList* panel, Settings* settings)
{
    Panel_ApplySettings_1404CA510(panel, settings);
    auto backdrop = panel->backdrop;
    backdrop->methods->ApplySettings(backdrop, settings);
    auto noDraw = FindSetting_1404744E0(settings, "NoDrawPanel", false);
    if (noDraw && ReadInt(noDraw))
        panel->methods->SetPaintBackground(panel, false);

    auto manager = g_SchemeManager_14D40B3A8;
    auto borderSetting = FindSetting_1404744E0(settings, "panelBorder", false);
    int border;
    if (borderSetting)
        border = ReadInt(borderSetting);
    else
        border = 4;
    auto methods = manager->methods;
    panel->panelBorder = methods->Scale(manager, panel->methods->GetScheme(panel), border);
    panel->methods->SetScrollPosition(panel, 0);
    auto noWrap = FindSetting_1404744E0(settings, "NoWrap", false);
    int wrapSetting = 0;
    if (noWrap)
        wrapSetting = ReadInt(noWrap);
    panel->wrap = wrapSetting == 0;

    auto child = panel->scrollPanel;
    const u8 proportional = panel->proportionalFlags;
    const u32 proportionalFlag = 1 << 16;
    const u32 flags = child->flags;
    child->flags = (proportional & 1) ? flags | proportionalFlag : flags & ~proportionalFlag;
}
} // namespace src_u18

// --- Merged from ui1_slider_destroy.cpp ---
namespace src_u19 {
// Source Engine gameui: BaseModUI::SliderControl::vfunc_37 (DeleteSliderControl) implementation.

namespace
{
struct SliderBinding
{
    byte data[0x10];
};
struct Slider
{
    const void* methods;
    byte reserved[0x328];
    SliderBinding* current;
    SliderBinding* pending;
    BufferCleanup::Buffer command;
    size_t commandLength;
    byte tail[8];
};
extern "C" char g_SliderMethods_14148D608[];
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void DestroyBase_14049E930(Slider*);
}

// @decomp va=0x14094dc20 symbol=DeleteSliderControl_14094DC20 status=cleaned name=BaseModUI::SliderControl::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Slider* DeleteSliderControl_14094DC20(Slider* slider, unsigned flags)
{
    slider->methods = g_SliderMethods_14148D608;
    if (slider->current)
        Delete_14117FCF0(slider->current, sizeof(SliderBinding));
    slider->current = nullptr;
    if (slider->pending)
        Delete_14117FCF0(slider->pending, sizeof(SliderBinding));
    slider->pending = nullptr;
    slider->commandLength = 0;
    BufferCleanup::Purge(slider->command);
    DestroyBase_14049E930(slider);
    if (flags & 1)
        Delete_14117FCF0(slider, sizeof(*slider));
    return slider;
}
} // namespace src_u19

// --- Merged from ui1_slider_drag.cpp ---
namespace src_u20 {
// Source Engine gameui: BaseModUI::SliderControl::vfunc_206 (SliderControl_UpdateDrag) implementation.

namespace
{
struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int*, int*);
        void* slots2[4];
        bool (*IsMouseDown)(Input*, int);
        void* slots3[4];
        bool (*IsKeyDown)(Input*, int);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*ToHandle)(VGui*, void*);
    }* methods;
};
struct SliderDrag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
    byte pad[4];
    int startX, startY, lastX, lastY;
};
struct Slider
{
    struct Methods
    {
        void* (*Handle)(Slider*);
        void* slots[206];
        void (*OnDragStarted)(Slider*);
    }* methods;
    byte reserved[0x28];
    SliderDrag* drag;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" void UpdateSlider_14094FA30(Slider*, bool);
}

// @decomp va=0x14094f600 symbol=SliderControl_UpdateDrag_14094F600 status=cleaned name=BaseModUI::SliderControl::vfunc_206 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_UpdateDrag_14094F600(Slider* slider)
{
    if ((g_Input_14D40B3B8->methods->IsMouseDown(g_Input_14D40B3B8, 0x6c) ||
         g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x73)) &&
        slider->drag->enabled && !slider->drag->dragging)
    {
        auto vgui = g_VGui_14D40B3C0;
        auto methods = vgui->methods;
        auto handle = methods->ToHandle(vgui, slider->methods->Handle(slider));
        auto input = g_Input_14D40B3B8;
        g_DraggingSlider_1417386C8 = handle;
        slider->drag->moved = false;
        slider->drag->dragging = true;
        auto drag = slider->drag;
        input->methods->GetCursorPosition(input, &drag->startX, &drag->startY);
        slider->drag->lastX = slider->drag->startX;
        slider->drag->lastY = slider->drag->startY;
        slider->methods->OnDragStarted(slider);
    }
    UpdateSlider_14094FA30(slider, true);
}
} // namespace src_u20

// --- Merged from ui1_titan_cockpit_destroy.cpp ---
namespace src_u21 {
// Source Engine gameui: C_Titan_Cockpit::vfunc_1 (DeleteTitanCockpit) implementation.

namespace
{
struct CockpitPanel
{
    struct Methods
    {
        void* slots[5];
        void (*Release)(CockpitPanel*, unsigned);
    }* methods;
};

struct TitanCockpit
{
    const void* primaryMethods;
    byte reserved1[8];
    const void* networkMethods;
    const void* renderMethods;
    const void* entityMethods;
    const void* thinkMethods;
    byte reserved2[0x1450];
    CockpitPanel* panel;
    void* resource;
    byte reserved3[0xb0];
};
static_assert(sizeof(TitanCockpit) == 0x1540, "TitanCockpit size");

extern "C" char g_TitanCockpitPrimary_141493030[];
extern "C" char g_TitanCockpitNetwork_141492698[];
extern "C" char g_TitanCockpitRender_141491C68[];
extern "C" char g_TitanCockpitEntity_141492658[];
extern "C" char g_TitanCockpitThink_141491BA8[];
extern "C" void ReleaseResource_1406207F0(void*);
extern "C" void DestroyBase_140692980(TitanCockpit*);
extern "C" void DeleteCockpit_1401B3280(void*, size_t);
}

// @decomp va=0x14096b640 symbol=DeleteTitanCockpit_14096B640 status=cleaned name=C_Titan_Cockpit::vfunc_1 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE TitanCockpit* DeleteTitanCockpit_14096B640(TitanCockpit* cockpit, unsigned flags)
{
    cockpit->primaryMethods = g_TitanCockpitPrimary_141493030;
    cockpit->networkMethods = g_TitanCockpitNetwork_141492698;
    cockpit->renderMethods = g_TitanCockpitRender_141491C68;
    cockpit->entityMethods = g_TitanCockpitEntity_141492658;
    cockpit->thinkMethods = g_TitanCockpitThink_141491BA8;
    if (cockpit->resource)
    {
        ReleaseResource_1406207F0(cockpit->resource);
        cockpit->resource = nullptr;
    }
    if (cockpit->panel)
        cockpit->panel->methods->Release(cockpit->panel, 1);
    cockpit->panel = nullptr;
    DestroyBase_140692980(cockpit);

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
            allocator->Free(cockpit);
        }
        else
            DeleteCockpit_1401B3280(cockpit, sizeof(*cockpit));
    }
    return cockpit;
}
} // namespace src_u21
