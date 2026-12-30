#include "tier0/platform.h"

namespace
{
struct Manager;
struct Material;
struct Context
{
    struct Methods
    {
        void* first;
        void (*Release)(Context*);
        void* pad[17];
        void (*Bind)(Context*, Material*, Manager*);
    }* methods;
};
struct Material
{
    struct Methods
    {
        void* pad[11];
        Material* (*GetBase)(Material*);
        void (*AddRef)(Material*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[103];
        Material* (*Find)(MaterialSystem*, const char*, int, int, bool, void*);
        void* pad2[22];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct ScopedContext
{
    Context* ctx;
    FORCEINLINE explicit ScopedContext(MaterialSystem* system)
        : ctx(system->methods->GetContext(system)) {}
    FORCEINLINE ~ScopedContext() { ctx->methods->Release(ctx); }
    FORCEINLINE void Bind(Material* material, Manager* owner) const { ctx->methods->Bind(ctx, material, owner); }
};

struct MaterialEntry
{
    byte pad[0x10];
    Material** base;
    byte pad2[8];
    Material* material;
};
struct Node
{
    u16 left, right, parent, tag;
    const char* key;
    MaterialEntry* entry;
};
struct Tree
{
    void* less;
    Node* nodes;
    size_t capacity, grow;
    u16 root;
};
struct Manager
{
    byte pad[0xe0];
    MaterialSystem* system;
    byte pad2[0x60];
    Tree tree;
};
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

// @decomp va=0x140732710 symbol=ParticleMaterial_Load_140732710 status=cleaned name=ParticleMaterial_Load subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleMaterial_Load_140732710(Manager* self, MaterialEntry* entry)
{
    if (entry->material)
        return;
    const char* name = nullptr;
    Tree* tree = &self->tree;
    for (int i = First(tree); i != 0xffff; i = Next(tree, i))
    {
        if (self->tree.nodes[u16(i)].entry == entry)
        {
            name = self->tree.nodes[u16(i)].key;
            break;
        }
    }
    Material* material = self->system->methods->Find(self->system, name, 0, 5, true, nullptr);
    entry->material = material;
    if (material)
    {
        material->methods->AddRef(material);
        ScopedContext context(self->system);
        context.Bind(material, self);
        Material* base = material->methods->GetBase(material);
        if (base != material)
        {
            if (!*entry->base)
            {
                *entry->base = base;
                base->methods->AddRef(base);
            }
        }
        else
            *entry->base = material;
    }
}
