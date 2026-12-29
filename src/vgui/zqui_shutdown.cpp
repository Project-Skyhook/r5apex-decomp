// Shuts down VGUI state by destroying fonts, clearing panel maps, and shutting down the font manager.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

using Tree = ContainerPurge::Tree<int>;
using SmallTree = ContainerPurge::Tree<u16>;
struct Node
{
    u16 left, right;
    byte data[16];
};
extern "C" Node* GetNode_14054C540(SmallTree*, u16);
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
extern "C" void ClearPanelMap_14052DE30(SmallTree*);
extern "C" void ResetRegistry_140224560(Tree*);
extern "C" void ClearRegistry_140224700(Tree*);
extern "C" void* g_Graphics_14D40B378;
extern "C" byte Table_14139AA18[], Table_14139A188[], Table_14139A288[], Base_141324A78[];

struct Texture
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Texture*);
        void* reserved;
        void (*Bind)(Texture*, int);
        void* extra[14];
        void (*Destroy)(Texture*);
    }* methods;
};

struct Resource
{
    Texture* texture;
    bool external;

    FORCEINLINE void Clear()
    {
        if (texture && g_Graphics_14D40B378)
        {
            if (!external)
                texture->methods->Release(texture);
            texture = nullptr;
        }
    }
};
struct VGuiState
{
    byte* tables[3];
    byte pad[0x38];
    Resource background;
    Texture* current;
    Resource primary, secondary;
    void* data;
    BufferCleanup::Buffer buffer;
    s64 size;
    byte gap[0x20];
    List events, pending;
    byte unused[0x14];
    int index;
    byte storage[0x10088];
    List queues[3];
    Tree registry;
    byte extra[16];
    SmallTree panels;
    byte other[0x20];
    SmallTree controls;
    void* nodes;
    struct
    {
        void** volatile handles;
        s64 capacity, grow;
        int count;
    } slots;
};

struct Font
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Font*, int);
    }* methods;
};
struct FontEntry
{
    u16 left, right, parent, color;
    void* name;
    Font* font;
};
struct FontManager
{
    struct Methods
    {
        void* slots[2];
        void (*Shutdown)(FontManager*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[31];
        void (*SetTarget)(Surface*, void*);
    }* methods;
};
struct Events
{
    struct Methods
    {
        void* slots[11];
        void (*Remove)(Events*, int);
    }* methods;
};
extern "C" FontEntry* Links_14052F460(SmallTree*, u16);
extern "C" FontManager g_FontManager_141F0B080;
extern "C" Surface* g_Surface_14D40B310;
extern "C" Events* g_Events_14D40B348;
extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_Handler_14171C19C;
extern "C" __declspec(dllimport) int RemoveFontMemResourceEx(void*);

static FORCEINLINE u16 First(SmallTree* tree, u16 i)
{
    while (Links_14052F460(tree, i)->left != 0xffff)
        i = Links_14052F460(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(SmallTree* tree, u16 i)
{
    if (Links_14052F460(tree, i)->right != 0xffff)
        return First(tree, Links_14052F460(tree, i)->right);
    u16 parent = Links_14052F460(tree, i)->parent;
    while (Links_14052F460(tree, Links_14052F460(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_14052F460(tree, i)->parent;
    }
    return parent;
}
}

// @decomp va=0x14053e1f0 symbol=VGuiState_Shutdown_14053E1F0 status=cleaned name=VGuiState_Shutdown subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiState_Shutdown_14053E1F0(VGuiState* self)
{
    auto tree = &self->panels;
    for (int i = First(tree, tree->root); i != 0xffff; i = Next(tree, u16(i)))
    {
        auto font = static_cast<FontEntry*>(self->panels.memory.data)[u16(i)].font;
        if (font)
            font->methods->Destroy(font, 1);
    }
    ResetPanelMap_14052CF00(tree);
    g_FontManager_141F0B080.methods->Shutdown(&g_FontManager_141F0B080);
    self->index = -1;
    self->background.Clear();
    self->primary.Clear();
    self->secondary.Clear();
    if (self->current && g_Graphics_14D40B378)
    {
        self->current->methods->Bind(self->current, -1);
        self->current->methods->Destroy(self->current);
        self->current = nullptr;
    }
    self->queues[0].count = 0;
    BufferCleanup::Purge(self->queues[0].storage);
    self->pending.count = 0;
    BufferCleanup::Purge(self->pending.storage);
    for (int i = 0; i < self->slots.count; ++i)
        RemoveFontMemResourceEx(self->slots.handles[i]);
    self->slots.count = 0;
    self->queues[1].count = 0;
    self->queues[2].count = 0;
    ResetRegistry_140224560(&self->registry);
    g_Surface_14D40B310->methods->SetTarget(g_Surface_14D40B310, nullptr);
    if (g_Events_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Events_14D40B348->methods->Remove(g_Events_14D40B348, g_Handler_14171C19C);
        g_Handler_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
}
