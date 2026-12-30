#include "vscript/script_variant.h"

namespace
{
struct PanelManager
{
    struct Methods { void* slots[78]; void* (*GetPanel)(PanelManager*, void*, const char*); }* methods;
};
struct PanelReference { byte pad[0x30]; void* instance; };
using ScriptCallback::Variant;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void* g_Panels_14D423B18;
extern "C" void* g_UIVM_14D4151F0;
extern "C" PanelReference* FindPanelReference_14098E380(void*, void*);
extern "C" bool g_UIReady_14D415267;
extern "C" void* g_PanelCallback_1417203C8;
using ScriptCallback::ScriptCall_141055BF0;

}

// @decomp va=0x1407a0050 symbol=NotifyPanelPair_1407A0050 status=cleaned name=NotifyPanelPair subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyPanelPair_1407A0050(void* first, void* second)
{
    void* callback = g_PanelCallback_1417203C8;
    if (!callback || !g_UIReady_14D415267)
        return;
    void* a = nullptr;
    void* b = nullptr;
    if (first)
    {
        auto* manager = g_PanelManager_14D40B358;
        void* panel = manager->methods->GetPanel(manager, first, "ClientDLL");
        if (panel)
        {
            auto* ref = FindPanelReference_14098E380(g_Panels_14D423B18, panel);
            a = ref ? ref->instance : nullptr;
        }
    }
    if (second)
    {
        auto* manager = g_PanelManager_14D40B358;
        void* panel = manager->methods->GetPanel(manager, second, "ClientDLL");
        if (panel)
        {
            auto* ref = FindPanelReference_14098E380(g_Panels_14D423B18, panel);
            b = ref ? ref->instance : nullptr;
        }
    }
    Variant args[2];
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].flags = 0;
    args[1].kind = 35;
    args[0].object = a;
    args[1].object = b;
    ScriptCall_141055BF0(g_UIVM_14D4151F0, callback, args, 2, nullptr, nullptr);
}
