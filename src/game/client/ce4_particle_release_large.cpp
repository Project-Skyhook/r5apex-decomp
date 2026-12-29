#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ParticleManager_ReleaseMaterials.
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Material*);
    }* methods;
};
struct MaterialEntry
{
    byte pad[0x20];
    Material* material;
};
struct Node
{
    u16 left, right, parent, tag;
    void* key;
    MaterialEntry* entry;
};
struct Tree
{
    void* less;
    Node* nodes;
    size_t capacity, grow;
    u16 root;
};
struct Binding
{
    void* effect;
    u16 prev, next;
};
struct Manager
{
    byte pad[0x70];
    Binding* bindings;
    byte reserved[16];
    u16 head;
    byte reserved2[0x9e];
    Material*** materials;
    size_t capacity, grow;
    int count;
    Tree tree;
};
static_assert(offsetof(Manager, tree) == 0x148, "Particle material tree");
extern "C" void Reset_1407303A0(Manager*);
extern "C" void RemoveEffect_14072F3B0(Manager*, void*);
extern "C" void Update_14072F5F0(Manager*, int);
extern "C" Node* Links_1407B6720(Tree*, u16);

static FORCEINLINE u16 First(Tree* tree)
{
    u16 cur = tree->root;
    while (Links_1407B6720(tree, cur)->left != 0xffff)
        cur = Links_1407B6720(tree, cur)->left;
    return cur;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (Links_1407B6720(tree, index)->right != 0xffff)
    {
        u16 cur = Links_1407B6720(tree, index)->right;
        while (Links_1407B6720(tree, cur)->left != 0xffff)
            cur = Links_1407B6720(tree, cur)->left;
        return cur;
    }
    u16 parent = Links_1407B6720(tree, index)->parent;
    while (Links_1407B6720(tree, Links_1407B6720(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = Links_1407B6720(tree, parent)->parent;
    }
    return parent;
}
}

// @decomp va=0x14072f880 symbol=ParticleManager_ReleaseMaterials_14072F880 status=cleaned name=ParticleManager_ReleaseMaterials subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleManager_ReleaseMaterials_14072F880(Manager* self)
{
    Reset_1407303A0(self);
    for (int i = self->head; i != 0xffff;)
    {
        int next = self->bindings[unsigned(i)].next;
        RemoveEffect_14072F3B0(self, self->bindings[unsigned(i)].effect);
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(next));
    }
    Update_14072F5F0(self, 0);
    for (int i = First(&self->tree); i != 0xffff; i = Next(&self->tree, i))
    {
        Material* mat = self->tree.nodes[u16(i)].entry->material;
        if (mat)
            mat->methods->Release(mat);
        self->tree.nodes[u16(i)].entry->material = nullptr;
    }
    for (int i = self->count - 1; i >= 0; --i)
    {
        Material* mat = *self->materials[i];
        if (mat)
            mat->methods->Release(mat);
        *self->materials[i] = nullptr;
    }
}
