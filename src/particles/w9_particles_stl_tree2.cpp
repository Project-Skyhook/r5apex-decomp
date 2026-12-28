// Wave 9 - Side A particles: MSVC 14.13 std::map _Tree::_Insert_at instantiations.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct XTreeNodeW9
{
    XTreeNodeW9* m_Left;   // +0x00
    XTreeNodeW9* m_Parent; // +0x08
    XTreeNodeW9* m_Right;  // +0x10
    u8 m_Color;            // +0x18 (0 = red, 1 = black)
    u8 m_Isnil;            // +0x19
};

struct XTreeBaseW9
{
    XTreeNodeW9* m_Myhead; // +0x00
    size_t m_Mysize;       // +0x08
};

struct XTreeIterW9
{
    XTreeNodeW9* m_Ptr;
    XTreeIterW9() {}
    XTreeIterW9(XTreeNodeW9* p) : m_Ptr(p) {}
};

extern "C" {
XTreeNodeW9* StdTree_BuyNode48W9(XTreeBaseW9* pTree, const void* pVal);
XTreeNodeW9* StdTree_BuyNode104W9(XTreeBaseW9* pTree, const void* pVal);
XTreeNodeW9* StdTree_BuyNode120W9(XTreeBaseW9* pTree, const void* pVal);
XTreeNodeW9* StdTree_BuyNode96W9(XTreeBaseW9* pTree, const void* pVal);
void __declspec(noreturn) StdXlengthErrorW9(const char* pMsg);
extern const char g_szMapSetTooLongW9[];
}

static __declspec(noinline) void StdTree_LrotateLocalW9(XTreeBaseW9* pTree, XTreeNodeW9* pWhere)
{
    XTreeNodeW9* pNode = pWhere->m_Right;
    pWhere->m_Right = pNode->m_Left;
    if (!pNode->m_Left->m_Isnil)
        pNode->m_Left->m_Parent = pWhere;
    pNode->m_Parent = pWhere->m_Parent;
    if (pWhere == pTree->m_Myhead->m_Parent)
        pTree->m_Myhead->m_Parent = pNode;
    else if (pWhere == pWhere->m_Parent->m_Left)
        pWhere->m_Parent->m_Left = pNode;
    else
        pWhere->m_Parent->m_Right = pNode;
    pNode->m_Left = pWhere;
    pWhere->m_Parent = pNode;
}

static __forceinline void XTreeRrotateW9(XTreeBaseW9* pTree, XTreeNodeW9* pWhere)
{
    XTreeNodeW9* pNode = pWhere->m_Left;
    pWhere->m_Left = pNode->m_Right;
    if (!pNode->m_Right->m_Isnil)
        pNode->m_Right->m_Parent = pWhere;
    pNode->m_Parent = pWhere->m_Parent;
    if (pWhere == pTree->m_Myhead->m_Parent)
        pTree->m_Myhead->m_Parent = pNode;
    else if (pWhere == pWhere->m_Parent->m_Right)
        pWhere->m_Parent->m_Right = pNode;
    else
        pWhere->m_Parent->m_Left = pNode;
    pNode->m_Right = pWhere;
    pWhere->m_Parent = pNode;
}

static __forceinline void XTreeLrotateInlineW9(XTreeBaseW9* pTree, XTreeNodeW9* pWhere)
{
    XTreeNodeW9* pNode = pWhere->m_Right;
    pWhere->m_Right = pNode->m_Left;
    if (!pNode->m_Left->m_Isnil)
        pNode->m_Left->m_Parent = pWhere;
    pNode->m_Parent = pWhere->m_Parent;
    if (pWhere == pTree->m_Myhead->m_Parent)
        pTree->m_Myhead->m_Parent = pNode;
    else if (pWhere == pWhere->m_Parent->m_Left)
        pWhere->m_Parent->m_Left = pNode;
    else
        pWhere->m_Parent->m_Right = pNode;
    pNode->m_Left = pWhere;
    pWhere->m_Parent = pNode;
}

template <u64 MaxSize, XTreeNodeW9* (*BuyNodeFn)(XTreeBaseW9*, const void*)>
struct StdTreeInsertW9 : XTreeBaseW9
{
    __declspec(noinline) XTreeIterW9 InsertAt(bool bAddLeft, XTreeNodeW9* pWhere, const void* pVal, XTreeNodeW9* /*pHint*/)
    {
        if (MaxSize <= this->m_Mysize)
            StdXlengthErrorW9(g_szMapSetTooLongW9);

        XTreeNodeW9* pNew = BuyNodeFn(this, pVal);
        ++this->m_Mysize;
        pNew->m_Parent = pWhere;

        if (pWhere == this->m_Myhead)
        {
            this->m_Myhead->m_Parent = pNew;
            this->m_Myhead->m_Left = pNew;
            this->m_Myhead->m_Right = pNew;
        }
        else if (bAddLeft)
        {
            pWhere->m_Left = pNew;
            if (pWhere == this->m_Myhead->m_Left)
                this->m_Myhead->m_Left = pNew;
        }
        else
        {
            pWhere->m_Right = pNew;
            if (pWhere == this->m_Myhead->m_Right)
                this->m_Myhead->m_Right = pNew;
        }

        for (XTreeNodeW9* pCur = pNew; pCur->m_Parent->m_Color == 0; )
        {
            if (pCur->m_Parent == pCur->m_Parent->m_Parent->m_Left)
            {
                pWhere = pCur->m_Parent->m_Parent->m_Right;
                if (pWhere->m_Color == 0)
                {
                    pCur->m_Parent->m_Color = 1;
                    pWhere->m_Color = 1;
                    pCur->m_Parent->m_Parent->m_Color = 0;
                    pCur = pCur->m_Parent->m_Parent;
                }
                else
                {
                    if (pCur == pCur->m_Parent->m_Right)
                    {
                        pCur = pCur->m_Parent;
                        StdTree_LrotateLocalW9(this, pCur);
                    }
                    pCur->m_Parent->m_Color = 1;
                    pCur->m_Parent->m_Parent->m_Color = 0;
                    XTreeRrotateW9(this, pCur->m_Parent->m_Parent);
                }
            }
            else
            {
                pWhere = pCur->m_Parent->m_Parent->m_Left;
                if (pWhere->m_Color == 0)
                {
                    pCur->m_Parent->m_Color = 1;
                    pWhere->m_Color = 1;
                    pCur->m_Parent->m_Parent->m_Color = 0;
                    pCur = pCur->m_Parent->m_Parent;
                }
                else
                {
                    if (pCur == pCur->m_Parent->m_Left)
                    {
                        pCur = pCur->m_Parent;
                        XTreeRrotateW9(this, pCur);
                    }
                    pCur->m_Parent->m_Color = 1;
                    pCur->m_Parent->m_Parent->m_Color = 0;
                    XTreeLrotateInlineW9(this, pCur->m_Parent->m_Parent);
                }
            }
        }

        this->m_Myhead->m_Parent->m_Color = 1;
        return XTreeIterW9(pNew);
    }
};

using Tree48W9  = StdTreeInsertW9<0x0555555555555554ULL, StdTree_BuyNode48W9>;
using Tree104W9 = StdTreeInsertW9<0x0276276276276275ULL, StdTree_BuyNode104W9>;
using Tree120W9 = StdTreeInsertW9<0x0222222222222221ULL, StdTree_BuyNode120W9>;
using Tree96W9  = StdTreeInsertW9<0x02aaaaaaaaaaaaa9ULL, StdTree_BuyNode96W9>;

// @decomp va=0x140b2ac20 symbol=?InsertAt@?$StdTreeInsertW9@$0FFFFFFFFFFFFFFE@$1?StdTree_BuyNode48W9@@YAPEAUXTreeNodeW9@@PEAUXTreeBaseW9@@PEBX@Z@@QEAA?AUXTreeIterW9@@_NPEAUXTreeNodeW9@@PEBX1@Z status=cleaned name=std::_Tree<48>::_Insert_at subsys=particles
// @decomp va=0x140b2ae90 symbol=?InsertAt@?$StdTreeInsertW9@$0CHGCHGCHGCHGCHF@$1?StdTree_BuyNode104W9@@YAPEAUXTreeNodeW9@@PEAUXTreeBaseW9@@PEBX@Z@@QEAA?AUXTreeIterW9@@_NPEAUXTreeNodeW9@@PEBX1@Z status=cleaned name=std::_Tree<104>::_Insert_at subsys=particles
// @decomp va=0x140b2b100 symbol=?InsertAt@?$StdTreeInsertW9@$0CCCCCCCCCCCCCCB@$1?StdTree_BuyNode120W9@@YAPEAUXTreeNodeW9@@PEAUXTreeBaseW9@@PEBX@Z@@QEAA?AUXTreeIterW9@@_NPEAUXTreeNodeW9@@PEBX1@Z status=cleaned name=std::_Tree<120>::_Insert_at subsys=particles
// @decomp va=0x140b2b370 symbol=?InsertAt@?$StdTreeInsertW9@$0CKKKKKKKKKKKKKJ@$1?StdTree_BuyNode96W9@@YAPEAUXTreeNodeW9@@PEAUXTreeBaseW9@@PEBX@Z@@QEAA?AUXTreeIterW9@@_NPEAUXTreeNodeW9@@PEBX1@Z status=cleaned name=std::_Tree<96>::_Insert_at subsys=particles

extern "C" void* KeepInsertAtPtrsW9()
{
    auto p48  = &Tree48W9::InsertAt;
    auto p104 = &Tree104W9::InsertAt;
    auto p120 = &Tree120W9::InsertAt;
    auto p96  = &Tree96W9::InsertAt;
    return reinterpret_cast<void*>(
        (uintptr_t)(*(void**)&p48) ^
        (uintptr_t)(*(void**)&p104) ^
        (uintptr_t)(*(void**)&p120) ^
        (uintptr_t)(*(void**)&p96));
}
