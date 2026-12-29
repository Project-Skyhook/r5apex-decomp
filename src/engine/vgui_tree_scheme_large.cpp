// Source Engine: Applies scheme settings to a CVGuiTree panel (vfunc_94).
#include "tier0/platform.h"

struct Scheme
{
    struct VTable
    {
        void *pad[2];
        void *(*GetBorder)(Scheme *, const char *);
        unsigned (*GetFont)(Scheme *, const char *, bool);
    } *vtable;
};

struct TreePanel
{
    struct VTable
    {
        void *pad[27];
        bool (*IsProportional)(TreePanel *);
        void *pad2[38];
        void (*SetBgColor)(TreePanel *, unsigned);
        void *pad3[7];
        void (*SetBorder)(TreePanel *, void *);
        void *pad4[2];
        void (*SetPaintBackground)(TreePanel *, bool);
        void *pad5[14];
        unsigned *(*GetColor)(TreePanel *, unsigned *, const char *, unsigned, Scheme *);
        unsigned *(*GetDefaultColor)(TreePanel *, unsigned *, const char *, Scheme *);
        void *pad6[155];
        void (*SetFont)(TreePanel *, unsigned);
    } *vtable;
    byte pad[0xdc];
    unsigned background;
    byte pad2[0x228];
    TreePanel *child;
};

extern "C" void ApplyScheme_1404C98C0(TreePanel *, Scheme *);

// @decomp va=0x140286ab0 symbol=CVGuiTree_ApplySchemeSettings_140286AB0 status=cleaned name=CVGuiTree::vfunc_94 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVGuiTree_ApplySchemeSettings_140286AB0(TreePanel *tree, Scheme *scheme)
{
    ApplyScheme_1404C98C0(tree, scheme);
    tree->vtable->SetBorder(tree, scheme->vtable->GetBorder(scheme, "ButtonDepressedBorder"));

    {
        unsigned fallback, color;
        auto *table = tree->vtable;
        table->SetBgColor(tree, *table->GetColor(tree, &color, "TreeView.BgColor",
            *table->GetDefaultColor(tree, &fallback, "WindowDisabledBgColor", scheme), scheme));

    }
    auto *table = tree->vtable;
    table->SetFont(tree, scheme->vtable->GetFont(scheme, "Default", table->IsProportional(tree)));
    tree->child->vtable->SetBgColor(tree->child, tree->background);
    tree->vtable->SetFont(tree, scheme->vtable->GetFont(scheme, "ConsoleText", false));
    tree->vtable->SetPaintBackground(tree, false);
}
