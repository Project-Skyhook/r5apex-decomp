#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CreateVideoOptionsPanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        void* reservedBeforeParent[0x170 / 8 - 1];
        Panel* (*GetParent)(Panel*);
        void* reservedBeforeVisibility[(0x248 - 0x178) / 8];
        void (*SetVisible)(Panel*, int);
        void* reservedBeforeLoad[(0x778 - 0x250) / 8];
        void (*LoadControlSettings)(Panel*, const char*, void*, void*, void*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* reserved[0x108 / 8];
        void (*SetContext)(Input*, void*);
    }* methods;
};

struct PanelReference
{
    byte reserved[0x30];
    void* scriptValue;
};
}

extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_ScriptMenuType_14288BCF0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Input* g_Input_14D40B3C0;
extern "C" void* g_Panels_14D423B18;
extern "C" Panel* GetPanel_1407861B0(void*);
extern "C" void ReportScriptError_1408DDB70(const char*);
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" Allocator* InitAllocator_140462930();
extern "C" Panel* ConstructVideoOptions_1409A9D30(void*, Panel*, const char*);
extern "C" void MakePopup_1404C3700(Panel*);
extern "C" PanelReference* FindPanelReference_14098E380(void*, Panel*);

static __forceinline Panel* AsScriptMenu(Panel* parent)
{
    return DynamicCast_14119FA5C(parent, 0, &g_PanelType_1428825B0, &g_ScriptMenuType_14288BCF0, 0);
}

// @decomp va=0x1407864a0 symbol=CreateVideoOptionsPanel_1407864A0 status=cleaned name=CreateVideoOptionsPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateVideoOptionsPanel_1407864A0(void* value, const char* name, const char* resource)
{
    Panel* panel = GetPanel_1407861B0(value);
    if (!panel)
    {
        ReportScriptError_1408DDB70("Argument is not a panel");
        return nullptr;
    }

    Panel* parent = panel->methods->GetParent(panel);
    while (parent && !AsScriptMenu(parent))
        parent = parent->methods->GetParent(parent);

    Panel* menu = AsScriptMenu(parent);
    if (!menu)
    {
        ReportScriptError_1408DDB70("VideoOptionsPanel must be a descendent of a ScriptMenu panel");
        return nullptr;
    }

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = InitAllocator_140462930();
    void* memory = allocator->methods->Alloc(allocator, 0x7b0);
    Panel* options = memory ? ConstructVideoOptions_1409A9D30(memory, panel, name) : nullptr;
    if (!options)
        return nullptr;

    Input* input = g_Input_14D40B3C0;
    input->methods->SetContext(input, menu->methods->GetHandle(menu));
    options->methods->LoadControlSettings(options, resource, nullptr, nullptr, nullptr);
    options->methods->SetVisible(options, true);
    MakePopup_1404C3700(options);
    input = g_Input_14D40B3C0;
    input->methods->SetContext(input, nullptr);

    PanelReference* reference = FindPanelReference_14098E380(g_Panels_14D423B18, options);
    return reference ? reference->scriptValue : nullptr;
}

