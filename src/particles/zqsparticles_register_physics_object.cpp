#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 40>;
using Node = UtlTree::RBNode<u16, 40>;
struct Vector { float x, y, z; };
struct Payload
{
    void* object;
    Vector first, second;
};
struct Handler
{
    byte pad[0xd0];
    Tree objects;
};
extern "C" Node* TreeLinks_140C8F4E0(Tree*, u16);
extern "C" u16 NewTreeNode_140C8F300(Tree*);
extern "C" void Tree_InsertRebalanceShort_140C90F00(Tree*, u16);
constexpr u16 Invalid = 0xffff;
}

// @decomp va=0x140bd5020 symbol=RegisterPhysicsObject_140BD5020 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void RegisterPhysicsObject_140BD5020(Handler* self, const Vector* first, const Vector* second, void* object)
{
    if (!object)
        return;
    Tree* tree = &self->objects;
    Payload key;
    key.object = object;
    u16 index = tree->m_Root;
    while (index != Invalid)
    {
        if (tree->m_LessFunc(&key, tree->m_pElements[index].m_pad))
            index = TreeLinks_140C8F4E0(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &key))
            index = TreeLinks_140C8F4E0(tree, index)->m_Right;
        else
            break;
    }
    if (index != Invalid)
        return;

    key.first.x = first->x;
    key.first.y = first->y;
    key.first.z = first->z;
    key.second.x = second->x;
    key.second.y = second->y;
    key.second.z = second->z;
    key.object = object;

    bool left = false;
    u16 parent = Invalid;
    index = tree->m_Root;
    while (index != Invalid)
    {
        parent = index;
        left = tree->m_LessFunc(&key, tree->m_pElements[index].m_pad);
        auto* links = TreeLinks_140C8F4E0(tree, index);
        if (left)
        {
            index = links->m_Left;
            left = true;
        }
        else
        {
            index = links->m_Right;
            left = false;
        }
    }
    index = NewTreeNode_140C8F300(tree);
    auto* node = &tree->m_pElements[index];
    node->m_Parent = parent;
    node->m_Left = Invalid;
    node->m_Right = Invalid;
    node->m_Tag = 0;
    if (parent != Invalid)
    {
        if (left)
            tree->m_pElements[parent].m_Left = index;
        else
            tree->m_pElements[parent].m_Right = index;
    }
    else
        tree->m_Root = index;
    Tree_InsertRebalanceShort_140C90F00(tree, index);
    auto* target = reinterpret_cast<Payload*>(tree->m_pElements[index].m_pad);
    ++tree->m_NumElements;
    target->object = key.object;
    _mm_storeu_ps(&target->first.x, _mm_loadu_ps(&key.first.x));
    _mm_store_sd(reinterpret_cast<double*>(&target->second.y), _mm_load_sd(reinterpret_cast<const double*>(&key.second.y)));
}
