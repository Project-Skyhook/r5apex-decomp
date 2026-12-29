#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CPanelMetaClassMgrImp::InstallPanelType.
// ---------------------------------------------------------------------------

namespace
{
struct PanelType
{
    uintptr_t name;
    void* factory;
};

struct TreeLinks
{
    unsigned short left;
    unsigned short right;
    unsigned short parent;
    unsigned short color;
};

struct Node
{
    TreeLinks links;
    PanelType value;
};

struct PanelTypeTree
{
    bool (*Less)(const PanelType&, const PanelType&);
    Node* nodes;
    byte padding[16];
    unsigned short root;
    unsigned short count;
};

struct PanelMetaClassManager
{
    void* methods;
    PanelTypeTree types;
};

extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" int LowerChar_1411BC5AC(int);
extern "C" uintptr_t InternPanelName_1401B3310(const char*);
extern "C" TreeLinks* GetTreeLinks_1407B6AE0(PanelTypeTree*, unsigned short);
extern "C" unsigned short AllocatePanelTypeNode_1401B5280(PanelTypeTree*);
extern "C" void BalancePanelTypes_1407B8580(PanelTypeTree*, unsigned short);

FORCEINLINE void LowerName(char* text, size_t capacity)
{
    if (!text || !capacity)
        return;
    --capacity;
    while (capacity)
    {
        const char c = *text;
        if (!c)
            return;
        *text++ = static_cast<char>(LowerChar_1411BC5AC(c));
        --capacity;
    }
    *text = '\0';
}
}

// @decomp va=0x14072b930 symbol=InstallPanelType_14072B930 status=cleaned name=CPanelMetaClassMgrImp::InstallPanelType subsys=client_entities
extern "C" DECOMP_NOINLINE void InstallPanelType_14072B930(
    PanelMetaClassManager* manager, const char* name, void* factory)
{
    const int length = static_cast<int>(strlen(name));
    char* lowerName = static_cast<char*>(_alloca((static_cast<size_t>(length) + 16) & ~size_t(15)));
    const ptrdiff_t capacity = static_cast<ptrdiff_t>(length) + 1;
    CopyName_1411BD6D0(lowerName, name, capacity);
    if (capacity > 0)
        lowerName[capacity - 1] = '\0';
    LowerName(lowerName, capacity);

    const auto nameSymbol = InternPanelName_1401B3310(lowerName);
    PanelType type{nameSymbol, factory};
    auto& tree = manager->types;
    unsigned short current = tree.root;
    constexpr unsigned short invalid = 0xffff;
    unsigned short parent = invalid;
    bool left = false;
    while (current != invalid)
    {
        parent = current;
        const bool less = tree.Less(type, tree.nodes[current].value);
        auto* links = GetTreeLinks_1407B6AE0(&tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }

    const unsigned short index = AllocatePanelTypeNode_1401B5280(&tree);
    auto& links = tree.nodes[index].links;
    links.parent = parent;
    links.left = invalid;
    links.right = invalid;
    links.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree.nodes[parent].links.left = index;
        else
            tree.nodes[parent].links.right = index;
    }
    else
        tree.root = index;

    BalancePanelTypes_1407B8580(&tree, index);
    auto& storedType = static_cast<const volatile PanelTypeTree&>(tree).nodes[index].value;
    const volatile PanelType& source = type;
    const auto storedName = source.name;
    ++tree.count;
    storedType.name = storedName;
    storedType.factory = source.factory;
}
