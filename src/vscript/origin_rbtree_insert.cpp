// @decomp-flags /EHsc /fp:precise
// Red-black tree node insertion specializations.

#include "tier0/platform.h"

// Red-black tree node insertion helpers


namespace RbTreeImpl
{
    struct Node
    {
        Node* _left;
        Node* _parent;
        Node* _right;
        char _color; // 0 = red, 1 = black
        char _isnil;
    };

    void FreeNode_B1200(void* tree, Node* n);
    void FreeNode_B1220(void* tree, Node* n);
    __declspec(noreturn) void ThrowLengthError(const char* msg);

    template<void (*FreeNodeFn)(void*, Node*)>
    struct Tree
    {
        Node* _head;
        u64 _size;

        FORCEINLINE void Lrotate(Node* where)
        {
            Node* pnode = where->_right;
            where->_right = pnode->_left;
            if (!pnode->_left->_isnil)
                pnode->_left->_parent = where;
            pnode->_parent = where->_parent;
            if (where == _head->_parent)
                _head->_parent = pnode;
            else if (where == where->_parent->_left)
                where->_parent->_left = pnode;
            else
                where->_parent->_right = pnode;
            pnode->_left = where;
            where->_parent = pnode;
        }

        FORCEINLINE void Rrotate(Node* where)
        {
            Node* pnode = where->_left;
            where->_left = pnode->_right;
            if (!pnode->_right->_isnil)
                pnode->_right->_parent = where;
            pnode->_parent = where->_parent;
            if (where == _head->_parent)
                _head->_parent = pnode;
            else if (where == where->_parent->_right)
                where->_parent->_right = pnode;
            else
                where->_parent->_left = pnode;
            pnode->_right = where;
            where->_parent = pnode;
        }

        struct Iter
        {
            Node* _ptr;
            Iter(const Iter& o) : _ptr(o._ptr) {}
            FORCEINLINE Iter(Node* p) : _ptr(p) {}
        };

        DECOMP_NOINLINE Iter InsertAt(bool addLeft, Node* where, const void* /*unused*/, Node* newNode)
        {
            const u64 maxSize = 0xFFFFFFFEu;
            if (_size >= maxSize)
            {
                FreeNodeFn(this, newNode);
                ThrowLengthError("map/set<T> too long");
            }
            ++_size;
            newNode->_parent = where;
            if (where == _head)
            {
                _head->_parent = newNode;
                _head->_left = newNode;
                _head->_right = newNode;
            }
            else if (addLeft)
            {
                where->_left = newNode;
                if (where == _head->_left)
                    _head->_left = newNode;
            }
            else
            {
                where->_right = newNode;
                if (where == _head->_right)
                    _head->_right = newNode;
            }

            for (Node* pnode = newNode; pnode->_parent->_color == 0; )
            {
                if (pnode->_parent == pnode->_parent->_parent->_left)
                {
                    Node* uncle = pnode->_parent->_parent->_right;
                    if (uncle->_color == 0)
                    {
                        pnode->_parent->_color = 1;
                        uncle->_color = 1;
                        pnode->_parent->_parent->_color = 0;
                        pnode = pnode->_parent->_parent;
                    }
                    else
                    {
                        if (pnode == pnode->_parent->_right)
                        {
                            pnode = pnode->_parent;
                            Lrotate(pnode);
                        }
                        pnode->_parent->_color = 1;
                        pnode->_parent->_parent->_color = 0;
                        Rrotate(pnode->_parent->_parent);
                    }
                }
                else
                {
                    Node* uncle = pnode->_parent->_parent->_left;
                    if (uncle->_color == 0)
                    {
                        pnode->_parent->_color = 1;
                        uncle->_color = 1;
                        pnode->_parent->_parent->_color = 0;
                        pnode = pnode->_parent->_parent;
                    }
                    else
                    {
                        if (pnode == pnode->_parent->_left)
                        {
                            pnode = pnode->_parent;
                            Rrotate(pnode);
                        }
                        pnode->_parent->_color = 1;
                        pnode->_parent->_parent->_color = 0;
                        Lrotate(pnode->_parent->_parent);
                    }
                }
            }

            _head->_parent->_color = 1;
            return Iter(newNode);
        }
    };
}

using namespace RbTreeImpl;

// @decomp va=0x1410a4440 symbol=?InsertAt@?$Tree@$1?FreeNode_B1200@RbTreeImpl@@YAXPEAXPEAUNode@2@@Z@RbTreeImpl@@QEAA?AUIter@12@_NPEAUNode@2@PEBX1@Z status=cleaned name=RbTree::InsertAt_B1200 subsys=squirrel_vm
template Tree<FreeNode_B1200>::Iter Tree<FreeNode_B1200>::InsertAt(bool, Node*, const void*, Node*);
// @decomp va=0x1410a46f0 symbol=?InsertAt@?$Tree@$1?FreeNode_B1220@RbTreeImpl@@YAXPEAXPEAUNode@2@@Z@RbTreeImpl@@QEAA?AUIter@12@_NPEAUNode@2@PEBX1@Z status=cleaned name=RbTree::InsertAt_B1220 subsys=squirrel_vm
template Tree<FreeNode_B1220>::Iter Tree<FreeNode_B1220>::InsertAt(bool, Node*, const void*, Node*);
