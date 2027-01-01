#include "tier0/pointer_bits.h"
// @decomp-ltcg
// ModelFX_BeginData opens a model effect definition, creating the
// named effect group and its per-model data on first use.
#include "tier0/platform.h"
#include <cassert>
#include "tier0/memalloc.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "tier0/index_bits.h"

namespace
{

struct TreeEntry
{
    const char* key;
    void* value;
};

struct TreeNode
{
    int left, right, parent, color;
    TreeEntry entry;
};

typedef bool (*TreeLess)(const char* const*, const char* const*);

struct StringTree
{
    TreeLess less;
    TreeNode* nodes;
    long long capacity;
    long long grow;
    int root;
    int count;
    int firstFree;
    int lastAlloc;
    TreeNode* elements;
};

struct ModelFxGroup
{
    bool dirty;
    byte reserved0;
    byte reserved1;
    StringTree models;
    void* context;
};

struct ModelFxData
{
    bool clientOnly;
    byte reserved0;
    byte reserved1;
    int visibility;
    StringTree effects;
};
}

extern "C" StringTree g_Groups_1422C8CF0;
extern "C" ModelFxGroup* g_CurrentGroup_14D415058;
extern "C" ModelFxData* g_CurrentData_14D415130;
extern "C" char g_CurrentGroupName_14D415088[32];
extern "C" bool StringLessThan_1401B3420(const char* const*, const char* const*);
extern "C" const char* Duplicate_1401B3310(const char*);
extern "C" int NewTreeNode_140711FE0();
extern "C" TreeNode* TreeLinks_140711F50(StringTree*, int);
extern "C" int NewTreeNode_1402262F0(StringTree*);
extern "C" void InsertRebalance_1407132F0(StringTree*, int);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void Error_1408DDB70(const char*, ...);

namespace
{
static FORCEINLINE TreeNode MakeNil()
{
    _ReadWriteBarrier();
    return {-1, -1, -1, 1, {nullptr, nullptr}};
}

// The group tree is a single global, so its link helpers ignore the tree argument.
static DECOMP_NOINLINE TreeNode* Links_1407121A0(StringTree*, int index)
{
    static TreeNode invalid = MakeNil();
    if (index == -1)
        return &invalid;
    return &g_Groups_1422C8CF0.nodes[index];
}

static DECOMP_NOINLINE void RotateLeft_140714E40(StringTree*, int x)
{
    StringTree* self = &g_Groups_1422C8CF0;
    int y = Links_1407121A0(self, x)->right;
    TreeNode*& nodes = g_Groups_1422C8CF0.nodes;
    nodes[x].right = Links_1407121A0(self, y)->left;
    if (Links_1407121A0(self, y)->left != -1)
        nodes[Links_1407121A0(self, y)->left].parent = x;
    if (y != -1)
        nodes[y].parent = Links_1407121A0(self, x)->parent;
    if (g_Groups_1422C8CF0.root == x)
        g_Groups_1422C8CF0.root = y;
    else if (Links_1407121A0(self, Links_1407121A0(self, x)->parent)->left == x)
        nodes[Links_1407121A0(self, x)->parent].left = y;
    else
        nodes[Links_1407121A0(self, x)->parent].right = y;
    nodes[y].left = x;
    if (x != -1)
        nodes[x].parent = y;
}

static DECOMP_NOINLINE void RotateRight_140714F60(StringTree*, int x)
{
    StringTree* self = &g_Groups_1422C8CF0;
    int y = Links_1407121A0(self, x)->left;
    TreeNode*& nodes = g_Groups_1422C8CF0.nodes;
    nodes[x].left = Links_1407121A0(self, y)->right;
    if (Links_1407121A0(self, y)->right != -1)
        nodes[Links_1407121A0(self, y)->right].parent = x;
    if (y != -1)
        nodes[y].parent = Links_1407121A0(self, x)->parent;
    if (g_Groups_1422C8CF0.root == x)
        g_Groups_1422C8CF0.root = y;
    else if (Links_1407121A0(self, Links_1407121A0(self, x)->parent)->right == x)
        nodes[Links_1407121A0(self, x)->parent].right = y;
    else
        nodes[Links_1407121A0(self, x)->parent].left = y;
    nodes[y].right = x;
    if (x != -1)
        nodes[x].parent = y;
}

static DECOMP_NOINLINE void BalanceTree_140713510(void*, int elem)
{
    StringTree* self = &g_Groups_1422C8CF0;
    TreeNode*& nodes = g_Groups_1422C8CF0.nodes;
    while (elem != g_Groups_1422C8CF0.root && Links_1407121A0(self, Links_1407121A0(self, elem)->parent)->color == 0)
    {
        int parent = Links_1407121A0(self, elem)->parent;
        int grandparent = Links_1407121A0(self, parent)->parent;
        int grandparentLeft = Links_1407121A0(self, Links_1407121A0(self, parent)->parent)->left;
        if (grandparentLeft == parent)
        {
            int uncle = Links_1407121A0(self, grandparent)->right;
            if (Links_1407121A0(self, uncle)->color == 0)
            {
                nodes[parent].color = 1;
                nodes[uncle].color = 1;
                nodes[grandparent].color = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1407121A0(self, Links_1407121A0(self, elem)->parent)->right == elem)
                {
                    elem = parent;
                    RotateLeft_140714E40(self, elem);
                    parent = Links_1407121A0(self, elem)->parent;
                    grandparent = Links_1407121A0(self, parent)->parent;
                }
                nodes[parent].color = 1;
                nodes[grandparent].color = 0;
                RotateRight_140714F60(self, grandparent);
            }
        }
        else
        {
            int uncle = Links_1407121A0(self, grandparent)->left;
            if (Links_1407121A0(self, uncle)->color == 0)
            {
                nodes[parent].color = 1;
                nodes[uncle].color = 1;
                nodes[grandparent].color = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1407121A0(self, Links_1407121A0(self, elem)->parent)->left == elem)
                {
                    elem = parent;
                    RotateRight_140714F60(self, elem);
                    parent = Links_1407121A0(self, elem)->parent;
                    grandparent = Links_1407121A0(self, parent)->parent;
                }
                nodes[parent].color = 1;
                nodes[grandparent].color = 0;
                RotateLeft_140714E40(self, grandparent);
            }
        }
    }
    nodes[g_Groups_1422C8CF0.root].color = 1;
}
}

static FORCEINLINE void ConstructTree(StringTree& tree)
{
    tree.less = nullptr;
    tree.nodes = nullptr;
    tree.capacity = 0;
    tree.grow = 0;
    tree.root = -1;
    tree.count = 0;
    tree.firstFree = -1;
    tree.lastAlloc = -1;
    _ReadWriteBarrier();
    tree.elements = tree.nodes;
    if (!tree.less)
        static_cast<TreeLess volatile&>(tree.less) = StringLessThan_1401B3420;
}

static FORCEINLINE int AddGroup(const char* groupName, TreeEntry& entry)
{
    int group;
    {
        ModelFxGroup* created = (ModelFxGroup*)MemAlloc_Get()->AllocImpl(sizeof(ModelFxGroup));
        if (created)
        {
            ::new (created) ModelFxGroup;
            ConstructTree(created->models);
            created->dirty = false;
            created->reserved0 = 0;
            created->reserved1 = 0;
            created->context = nullptr;
        }
        else
        {
            created = nullptr;
        }

        const char* copiedName = Duplicate_1401B3310(groupName);
        entry.value = created;
        int parent = -1;
        int cursor = g_Groups_1422C8CF0.root;
        bool wentLeft = false;
        entry.key = copiedName;
        while (cursor != -1)
        {
            parent = cursor;
            if (g_Groups_1422C8CF0.less(&entry.key, &g_Groups_1422C8CF0.nodes[cursor].entry.key))
            {
                wentLeft = true;
                cursor = Links_1407121A0(&g_Groups_1422C8CF0, cursor)->left;
            }
            else
            {
                wentLeft = false;
                cursor = Links_1407121A0(&g_Groups_1422C8CF0, cursor)->right;
            }
        }

        const ptrdiff_t slot = NewTreeNode_140711FE0();
        group = static_cast<int>(slot);
        TreeNode* nodes = g_Groups_1422C8CF0.nodes;
        TreeNode& node = nodes[slot];
        node.parent = parent;
        node.left = node.right = -1;
        node.color = 0;
        if (parent != -1)
        {
            if (wentLeft)
                g_Groups_1422C8CF0.nodes[parent].left = group;
            else
                g_Groups_1422C8CF0.nodes[parent].right = group;
        }
        else
        {
            g_Groups_1422C8CF0.root = group;
        }
        BalanceTree_140713510(&g_Groups_1422C8CF0, group);
        _ReadWriteBarrier();
        const char* savedKey = entry.key;
        nodes = g_Groups_1422C8CF0.nodes;
        TreeEntry& stored = nodes[slot].entry;
        ++g_Groups_1422C8CF0.count;
        stored.key = savedKey;
        stored.value = entry.value;
    }
    return group;
}

static FORCEINLINE int FindOrAddGroup(const char* groupName, TreeEntry& entry)
{
    if (groupName)
    {
        TreeEntry key;
        key.key = groupName;
        int group = g_Groups_1422C8CF0.root;
        while (group != -1)
        {
            if (g_Groups_1422C8CF0.less(&key.key, &g_Groups_1422C8CF0.nodes[group].entry.key))
                group = Links_1407121A0(&g_Groups_1422C8CF0, group)->left;
            else if (g_Groups_1422C8CF0.less(&g_Groups_1422C8CF0.nodes[group].entry.key, &key.key))
                group = Links_1407121A0(&g_Groups_1422C8CF0, group)->right;
            else
                break;
        }
        group = IndexOps::ThroughSimd(group);
        if (group != -1)
            return group;
    }
    return AddGroup(groupName, entry);
}

static FORCEINLINE void BeginData(const char* modelName, const char* groupName, const char* visibility, bool clientOnly)
{
    TreeEntry entry;
    int group = FindOrAddGroup(groupName, entry);
    g_CurrentGroup_14D415058 = (ModelFxGroup*)g_Groups_1422C8CF0.nodes[group].entry.value;

    ModelFxData* data = (ModelFxData*)MemAlloc_Get()->AllocImpl(sizeof(ModelFxData));
    if (data)
    {
        ::new (data) ModelFxData;
        ConstructTree(data->effects);
    }
    else
    {
        data = nullptr;
    }
    // Group and model creation run before the allocator enters fatal error handling.
    assert(g_CurrentGroup_14D415058 && data);
    StringTree* models = &g_CurrentGroup_14D415058->models;
    data->clientOnly = clientOnly;
    data->reserved0 = 0;
    data->reserved1 = 0;

    const char* copiedName = Duplicate_1401B3310(modelName);
    int cursor = models->root;
    int parent = -1;
    bool wentLeft = false;
    entry.key = copiedName;
    entry.value = data;
    while (cursor != -1)
    {
        parent = cursor;
        bool left = models->less(&entry.key, &models->nodes[cursor].entry.key);
        TreeNode* links = TreeLinks_140711F50(models, cursor);
        if (left)
        {
            cursor = links->left;
            wentLeft = true;
        }
        else
        {
            cursor = links->right;
            wentLeft = false;
        }
    }

    int model = NewTreeNode_1402262F0(models);
    TreeNode& node = models->nodes[model];
    node.parent = parent;
    node.left = node.right = -1;
    node.color = 0;
    if (parent != -1)
    {
        if (wentLeft)
            models->nodes[parent].left = model;
        else
            models->nodes[parent].right = model;
    }
    else
    {
        models->root = model;
    }
    InsertRebalance_1407132F0(models, model);
    ++models->count;
    auto& stored = models->nodes[model].entry;
    stored.key = entry.key;
    stored.value = entry.value;

    g_CurrentData_14D415130 = (ModelFxData*)g_CurrentGroup_14D415058->models.nodes[model].entry.value;
    CopyName_1411BD6D0(g_CurrentGroupName_14D415088, groupName, sizeof(g_CurrentGroupName_14D415088));
    g_CurrentGroupName_14D415088[31] = 0;

    data->visibility = 0;
    if (!strcmp(visibility, "all"))
        return;
    if (!strcmp(visibility, "friend"))
        data->visibility = 1;
    else if (!strcmp(visibility, "foe"))
        data->visibility = 2;
    else
        Error_1408DDB70("ModelFX_BeginData: invalid visibility %s, should be 'all', 'friend', or 'foe'", visibility);
}

// @decomp va=0x1406eae10 symbol=ModelFX_BeginData_1406EAE10 status=cleaned name=ModelFX_BeginData subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_BeginData_1406EAE10(const char* modelName, const char* groupName, const char* visibility, bool clientOnly)
{
    if (g_CurrentGroup_14D415058)
    {
        Error_1408DDB70("ModelFX_BeginData: previous BeginData not have matching EndData");
        return;
    }
    BeginData(modelName, groupName, visibility, clientOnly);
}
