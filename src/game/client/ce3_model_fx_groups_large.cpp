#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ModelFX_EnableGroup, ModelFX_DisableGroup.
// ---------------------------------------------------------------------------

namespace
{
struct Links
{
    int left, right, parent, color;
};
struct Key
{
    const char* text;
    void* data;
};
struct Group
{
    Links links;
    Key name;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Group* entries;
    size_t capacity, grow;
    int root;
};
struct Groups
{
    byte reserved[8];
    Tree tree;
};
struct ModelFX
{
    byte reserved[40];
    Groups* groups;
};
struct Entity
{
    byte reserved[0x448];
    ModelFX* fx;
};
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const Links* GetLinks_140711F50(Tree*, int);
extern "C" void EnableGroup_1406EDFB0(Entity*, int);
extern "C" void DisableGroup_1406EE060(Entity*, int);

static FORCEINLINE int FindGroup(ModelFX* fx, const char* name)
{
    if (!name)
        return -1;
    Key key;
    key.text = name;
    Tree& tree = fx->groups->tree;
    int i = tree.root;
    while (i != -1)
    {
        if (tree.less(key, tree.entries[i].name))
            i = GetLinks_140711F50(&tree, i)->left;
        else if (tree.less(tree.entries[i].name, key))
            i = GetLinks_140711F50(&tree, i)->right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x1406ee2e0 symbol=ModelFX_EnableGroup_1406EE2E0 status=cleaned name=ModelFX_EnableGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_EnableGroup_1406EE2E0(Entity* entity, const char* name)
{
    if (!entity)
    {
        Error_1408DDB70("ModelFX_EnableGroup: null entity");
        return;
    }
    if (!entity->fx)
    {
        Error_1408DDB70("ModelFX_EnableGroup: entity has no model FX");
        return;
    }
    int index = FindGroup(entity->fx, name);
    if (index == -1)
    {
        Error_1408DDB70("ModelFX_EnableGroup: invalid model fx group %s", name);
        return;
    }
    EnableGroup_1406EDFB0(entity, index);
}

// @decomp va=0x1406ee400 symbol=ModelFX_DisableGroup_1406EE400 status=cleaned name=ModelFX_DisableGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_DisableGroup_1406EE400(Entity* entity, const char* name)
{
    if (!entity)
    {
        Error_1408DDB70("ModelFX_DisableGroup: null entity");
        return;
    }
    if (!entity->fx)
    {
        Error_1408DDB70("ModelFX_DisableGroup: entity has no model FX");
        return;
    }
    int index = FindGroup(entity->fx, name);
    if (index == -1)
    {
        Error_1408DDB70("ModelFX_DisableGroup: invalid model fx group %s", name);
        return;
    }
    DisableGroup_1406EE060(entity, index);
}
