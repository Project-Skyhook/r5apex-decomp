// Source Engine game/shared: BaseViewport_Destroy implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Table
    {
        void* pad[86];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};
struct Allocator
{
    struct Table
    {
        void* pad[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[36];
        void (*Remove)(Manager*, void*, u16);
    }* methods;
};
extern "C" Manager* g_Manager_14D40B3C0;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct Memory
{
    void* data;
    s64 capacity;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};
struct Tree
{
    void* compare;
    Memory memory;
    byte pad[24];
};
struct Viewport
{
    void* methods;
    byte pad[0x60];
    void* panel;
    byte pad1[0x2d0 - 0x70];
    void* viewportMethods;
    byte pad2[0x10];
    Panel* background;
    Tree tree;
    Memory panels;
    int count;
    byte pad3[4];
    bool external, initialized;
    byte pad4[0x378 - 0x34a];
    u16 token;
};
extern "C" void* g_Methods_1414BC6E0[];
extern "C" void* g_ViewportMethods_1414BBCF8[];
extern "C" void RemovePanels_140A6C9E0(Viewport*);
extern "C" void TreeFreeValues_140A6D5C0(Tree*);
extern "C" void PurgeTree_140A6D7F0(Tree*);
extern "C" void DestroyBase_14049E930(Viewport*);
}

// @decomp va=0x140a6cc10 symbol=BaseViewport_Destroy_140A6CC10 status=cleaned name=BaseViewport_Destroy subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BaseViewport_Destroy_140A6CC10(Viewport* self)
{
    self->methods = g_Methods_1414BC6E0;
    self->viewportMethods = g_ViewportMethods_1414BBCF8;
    g_Manager_14D40B3C0->methods->Remove(g_Manager_14D40B3C0, self->panel, self->token);
    self->initialized = false;
    if (!self->external && self->background)
        self->background->methods->MarkForDeletion(self->background);
    self->background = nullptr;
    RemovePanels_140A6C9E0(self);
    self->count = 0;
    self->panels.Purge();
    self->panels.Purge();
    u64 address;
    _addcarry_u64(0, uintptr_t(self), offsetof(Viewport, tree), &address);
    Tree* tree = reinterpret_cast<Tree*>(address);
    TreeFreeValues_140A6D5C0(tree);
    PurgeTree_140A6D7F0(tree);
    PurgeTree_140A6D7F0(tree);
    tree->memory.Purge();
    DestroyBase_14049E930(self);
}
