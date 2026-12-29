// Source Engine game/shared: FullscreenViewport::RemovePanels implementation.
#include "tier1/utl_tree_free_values.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<s32, 32>;
using TreeNode = UtlTree::RBNode<s32, 32>;

struct Panel
{
    struct Table
    {
        void* reserved00[11];
        void* (*GetHandle)(Panel*);
        void* reserved60[74];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};

struct Manager
{
    struct Table
    {
        void* reserved[51];
        void (*Remove)(Manager*, void*);
    }* methods;
};

struct Viewport
{
    u8 reserved00[0x2e8];
    Panel* background;
    Tree tree;
    u8 reserved320[8];

    Panel** panels;
    u8 reserved330[16];
    s32 count;
    u8 reserved344[12];
    void* focus;
    void* lastFocus;
};

extern "C" TreeNode* TreeLinks_140A6D860(Tree*, s32);
extern "C" void TreeRemoveAll_140A6D760(Tree*);
extern "C" Manager* g_Panels_14D40B358;
}

// @decomp va=0x140a6c9e0 symbol=RemovePanels_140A6C9E0 status=cleaned name=FullscreenViewport::RemovePanels subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemovePanels_140A6C9E0(Viewport* viewport)
{
    for (s32 index = 0; index < viewport->count; ++index)
    {
        auto* panel = viewport->panels[index];
        auto* handle = panel->methods->GetHandle(panel);
        g_Panels_14D40B358->methods->Remove(g_Panels_14D40B358, handle);
    }
    if (viewport->background)
    {
        viewport->background->methods->MarkForDeletion(viewport->background);
        viewport->background = nullptr;
    }

    TreeValueCleanup::FreeValues<s32, 32, TreeLinks_140A6D860, TreeRemoveAll_140A6D760>(&viewport->tree);
    viewport->count = 0;
    viewport->focus = nullptr;
    viewport->lastFocus = nullptr;
}

