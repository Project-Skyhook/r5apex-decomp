#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <string.h>
#include <intrin.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 88>;
using Node = UtlTree::RBNode<int, 88>;
struct ImageEntry
{
    int id;
    void* bitmap;
    void* mask;
    void* resources[2];
    int width;
    int height;
    u64 reserved[2];
    const char* path;
};
static_assert(sizeof(ImageEntry) == sizeof(Node::m_pad), "Image record size");
struct Surface
{
    byte reserved[0x170];
    ImageEntry* current;
    Tree images;
};
extern "C" Node* GetTreeLinks_14052E050(Tree*, int);
extern "C" int NewTreeNode_14052DEA0(Tree*);
extern "C" void UtlTree_InsertRebalance_14052F510(Tree*, int);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" const char* V_stristr_14047C870(const char*, const char*);
extern "C" bool ReadImage_140516620(Surface*, ImageEntry*, const char*);
extern "C" __declspec(dllimport) int DeleteObject(void*);
}

// @decomp va=0x140513550 symbol=Win32Surface_FindImageEntry status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_FindImageEntry(Surface* self, int id)
{
    ImageEntry key = { id };

    Tree& tree = self->images;
    int index = tree.m_Root;

    while (index != -1)
    {
        if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
            index = GetTreeLinks_14052E050(&tree, index)->m_Left;
        else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &key))
            index = GetTreeLinks_14052E050(&tree, index)->m_Right;
        else
            break;
    }
    if (u32(index) < u32(tree.m_nNumAllocated) && index <= tree.m_LastAlloc &&
        GetTreeLinks_14052E050(&tree, index)->m_Left != index)
        return self->images.m_pElements[index].m_pad;
    return nullptr;
}

// @decomp va=0x140513650 symbol=Win32Surface_InsertImageEntry status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_InsertImageEntry(Surface* self, int id)
{
    ImageEntry key = { id };

    Tree& tree = self->images;
    int index = tree.m_Root;
    int parent = -1;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
        {
            index = GetTreeLinks_14052E050(&tree, index)->m_Left;
            left = true;
        }
        else
        {
            index = GetTreeLinks_14052E050(&tree, index)->m_Right;
            left = false;
        }
    }

    int added = NewTreeNode_14052DEA0(&tree);

    Node& node = tree.m_pElements[added];
    node.m_Parent = parent;
    node.m_Left = -1;
    node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        if (left)
            tree.m_pElements[parent].m_Left = added;
        else
            tree.m_pElements[parent].m_Right = added;
    }
    else
    {
        tree.m_Root = added;
    }
    UtlTree_InsertRebalance_14052F510(&tree, added);
    ++tree.m_NumElements;
    memcpy(tree.m_pElements[added].m_pad, &key, sizeof(key));
    return self->images.m_pElements[added].m_pad;
}

// @decomp va=0x140516020 symbol=Win32Surface_SetTextureFile status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_SetTextureFile(Surface* selfInput, int id, const char* name, int, bool forceReload)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    Surface* self = reinterpret_cast<Surface*>(selfBits);
    auto entry = static_cast<ImageEntry*>(Win32Surface_FindImageEntry(self, id));
    if (entry)
    {
        if (Compare_140466D30(name, entry->path) == 0 && !forceReload)
            goto setCurrent;
        goto clearImages;
    }
    else
    {
        entry = static_cast<ImageEntry*>(Win32Surface_InsertImageEntry(self, id));
        memset(entry, 0, offsetof(ImageEntry, bitmap));
        entry->bitmap = nullptr;
        entry->mask = nullptr;
        entry->resources[0] = nullptr;
        entry->resources[1] = nullptr;
        entry->height = entry->width = 0;
        entry->reserved[0] = 0;
        entry->reserved[1] = 0;
        entry->path = nullptr;
    }

    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(uintptr_t(entry))))
    {
clearImages:
        if (entry->bitmap)
            DeleteObject(entry->bitmap);
        if (entry->mask)
            DeleteObject(entry->mask);
    }
    entry->id = id;
    entry->path = name;
    if (ReadImage_140516620(self, entry, name) ||
        (V_stristr_14047C870(name, "vgui/") && ReadImage_140516620(self, entry, name + 5)))
    {
setCurrent:
        self->current = entry;
    }
}
