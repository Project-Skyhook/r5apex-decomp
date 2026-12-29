#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyParticleManager.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

template<class T>
struct Storage
{
    T* data;
    size_t capacity;
    intptr_t grow;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Vector
{
    Storage<void*> storage;
    int count;
    FORCEINLINE void Destroy()
    {
        count = 0;
        storage.Purge();
        storage.Purge();
    }
};
struct Node
{
    u16 left, right, parent, tag;
    void* key;
    void* value;
};
struct Tree
{
    void* less;
    Storage<Node> storage;
    u16 root, count, firstFree, last;
};
struct Manager
{
    void* methods;
    byte reserved[0x68];
    Storage<void*> bindings;
    byte pad[0x38];
    Vector active;
    byte pad2[0x48];
    Vector materials;
    Tree materialTree;
    byte pad3[0x30];
    Tree effects;
};
static_assert(offsetof(Manager, effects) == 0x1a0, "Effect tree");
extern "C" void* g_ParticleMgrMethods_141429E80[];
extern "C" void Shutdown_14072EE70(Manager*);
extern "C" Node* Links_1407B4060(Tree*, u16);
extern "C" void ClearEntries_1407B3DE0(Tree*);
extern "C" void RemoveEntries_1407B29C0(Tree*);
extern "C" void RemoveBindings_1406B3190(Storage<void*>*);

static FORCEINLINE void DestroyMaterials(Tree* materials)
{
    ClearEntries_1407B3DE0(materials);
    RemoveEntries_1407B29C0(materials);
    RemoveEntries_1407B29C0(materials);
    materials->storage.Purge();
}

static FORCEINLINE void Clear(Tree* tree)
{
    if (tree->last != 0xffff)
    {
        for (u16 i = u16(0) >= u16(tree->storage.capacity) ? u16(0xffff) : u16(0); i != 0xffff;
            i = u16(i + 1) < u16(tree->storage.capacity) ? u16(i + 1) : u16(0xffff))
        {
            if (i < u16(tree->storage.capacity) && i <= tree->last && Links_1407B4060(tree, i)->left != i)
            {
                tree->storage.data[i].right = tree->firstFree;
                tree->storage.data[i].left = i;
                tree->firstFree = i;
            }
            if (i == tree->last)
                break;
        }
        tree->root = 0xffff;
        tree->count = 0;
    }
    tree->firstFree = 0xffff;
    tree->storage.Purge();
    tree->last = 0xffff;
    tree->storage.Purge();
}
}

// @decomp va=0x14072e490 symbol=DestroyParticleManager_14072E490 status=cleaned name=DestroyParticleManager subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyParticleManager_14072E490(Manager* self)
{
    self->methods = g_ParticleMgrMethods_141429E80;
    Shutdown_14072EE70(self);
    Clear(&self->effects);
    DestroyMaterials(&self->materialTree);
    self->materials.Destroy();
    self->active.Destroy();
    RemoveBindings_1406B3190(&self->bindings);
    self->bindings.Purge();
}
