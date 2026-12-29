// @decomp-ltcg
// Source Engine vgui: vgui::VPanel::SetVPanelVisible implementation.
namespace
{
struct VPanel;
struct VPanelMethods {
    void* reserved[6];
    bool (*HasPopup)(VPanel*);
};
struct VPanel {
    VPanelMethods* methods;
    char pad[0x20];
    VPanel* parent;
    char pad2[0x5c];
    short z;
    unsigned char visible : 1;
    char pad3[0x19];
    VPanel* previous;
    VPanel* next;
    VPanel* visibleChildren;
    VPanel* hiddenChildren;
    int visibleCount;
    bool inVisibleChildren;
    bool inHiddenChildren;
};
struct Surface;
struct SurfaceMethods {
    void* pad[58];
    void (*SetPanelVisible)(Surface*, VPanel*, bool);
    void* pad2[60];
    void (*NotifyPopupChanged)(Surface*);
};
struct Surface { SurfaceMethods* methods; };
extern "C" Surface* g_Surface_14D410958;
extern "C" __declspec(noinline) void UnlinkVisiblePanel_14052C230(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->visibleChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    --p->parent->visibleCount;
    p->inVisibleChildren = false;
}
extern "C" __declspec(noinline) void UnlinkHiddenPanel_14052C2A0(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->hiddenChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    p->inHiddenChildren = false;
}

}

// @decomp va=0x14052ac00 symbol=SetVPanelVisible_14052AC00 status=cleaned name=vgui::VPanel::SetVPanelVisible subsys=vgui_and_input
extern "C" void SetVPanelVisible_14052AC00(VPanel* panel, bool visible)
{
    if (panel->visible == visible)
        return;
    g_Surface_14D410958->methods->SetPanelVisible(g_Surface_14D410958, panel, visible);
    panel->visible = visible;
    if (panel->parent) {
        if (panel->visible) {
            UnlinkHiddenPanel_14052C2A0(panel);
            auto* parent = panel->parent;
            auto* head = parent->visibleChildren;
            VPanel* item;
            if (!head) {
                parent->visibleChildren = panel;
            } else {
                const short z = panel->z;
                item = head;
                while (z > item->z) {
                    auto* next = item->next;
                    if (!next)
                        goto append;
                    item = next;
                }
                while (z == item->z) {
                    auto* next = item->next;
                    if (!next)
                        goto append;
                    item = next;
                }
                if (auto* previous = item->previous) {
                    panel->next = item;
                    panel->previous = previous;
                    previous->next = panel;
                    panel->next->previous = panel;
                } else {
                    parent->visibleChildren = panel;
                    panel->next = head;
                    head->previous = panel;
                }
            }
            goto inserted;
        append:
            item->next = panel;
            panel->previous = item;
        inserted:
            ++panel->parent->visibleCount;
            panel->inVisibleChildren = true;
        } else {
            UnlinkVisiblePanel_14052C230(panel);
            auto* parent = panel->parent;
            auto* head = panel->parent->hiddenChildren;
            parent->hiddenChildren = panel;
            if (head) {
                panel->next = head;
                head->previous = panel;
            }
            panel->inHiddenChildren = true;
        }
    }
    if (panel->methods->HasPopup(panel))
        g_Surface_14D410958->methods->NotifyPopupChanged(g_Surface_14D410958);
}





