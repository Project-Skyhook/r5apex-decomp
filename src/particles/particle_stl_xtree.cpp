// STL red-black tree operations for particle geometry and containers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

// MSVC STL red-black tree operations and particle geometry/container helpers.


struct XTreeNode
{
    XTreeNode* m_Left;   // +0x00
    XTreeNode* m_Parent; // +0x08
    XTreeNode* m_Right;  // +0x10
    u8 m_Color;          // +0x18 (0 = red, 1 = black)
    u8 m_Isnil;          // +0x19
};

struct XTreeBase
{
    XTreeNode* m_Myhead; // +0x00
    size_t m_Mysize;     // +0x08
};

struct XTreeIter
{
    XTreeNode* m_Ptr;
};

struct UtlElem24
{
    u64 m_q0;   // +0x00
    u64 m_q8;   // +0x08
    s32 m_n10;  // +0x10
    s32 m_n14;  // +0x14
}; // size 0x18

struct UtlVector24
{
    UtlElem24* m_pMemory;    // +0x00
    s32 m_nAllocationCount;  // +0x08
    s32 m_nGrowSize;         // +0x0c
    u8 _pad10[0x08];
    s32 m_nSize;             // +0x18
};

struct Vec3F
{
    f32 x;
    f32 y;
    f32 z;
};

extern "C" {
XTreeNode* StdTree_BuyNode48_140b2b5e0(XTreeBase* pTree, const void* pVal);
XTreeNode* StdTree_BuyNode104_140b2b610(XTreeBase* pTree, const void* pVal);
XTreeNode* StdTree_BuyNode120_140b2b660(XTreeBase* pTree, const void* pVal);
XTreeNode* StdTree_BuyNode96_140b2b6b0(XTreeBase* pTree, const void* pVal);
void __declspec(noreturn) StdXlengthError_141158a70(const char* pMsg);
extern const char g_szMapSetTooLong_1413246c8[];
void UtlStrDtor_1401e12a0(void* pStr);
void OperatorDelete_14117fcf0(void* pPtr, size_t nSize);
void UtlVecGrow_1401ee550(UtlVector24* pVec, s32 nNum);
void* memmove_14119e100(void* pDst, const void* pSrc, size_t nBytes);
}

// StdTree_Lrotate (0x140b2a240) already exists in particle_shared_ops.cpp; keep local inline copy only.
static FORCEINLINE void XTreeLrotateHelper(XTreeBase* pTree, XTreeNode* pWhere)
{
    XTreeNode* pNode = pWhere->m_Right;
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

static FORCEINLINE void XTreeRrotate(XTreeBase* pTree, XTreeNode* pWhere)
{
    XTreeNode* pNode = pWhere->m_Left;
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

static FORCEINLINE void XTreeLrotateInline(XTreeBase* pTree, XTreeNode* pWhere)
{
    XTreeNode* pNode = pWhere->m_Right;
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

static FORCEINLINE XTreeNode* XTreeMin(XTreeNode* pNode)
{
    while (!pNode->m_Left->m_Isnil)
        pNode = pNode->m_Left;
    return pNode;
}

static FORCEINLINE XTreeNode* XTreeMax(XTreeNode* pNode)
{
    while (!pNode->m_Right->m_Isnil)
        pNode = pNode->m_Right;
    return pNode;
}


// @decomp va=0x140b2a1d0 symbol=StdTree_Erase104 status=cleaned name=sub_140b2a1d0 subsys=particles
extern "C" DECOMP_NOINLINE void StdTree_Erase104(XTreeBase* pTree, XTreeNode* pRoot)
{
    for (XTreeNode* pNode = pRoot; !pNode->m_Isnil; pRoot = pNode)
    {
        StdTree_Erase104(pTree, pNode->m_Right);
        pNode = pNode->m_Left;
        UtlStrDtor_1401e12a0(reinterpret_cast<u8*>(pRoot) + 0x48);
        UtlStrDtor_1401e12a0(reinterpret_cast<u8*>(pRoot) + 0x28);
        OperatorDelete_14117fcf0(pRoot, 0x68);
    }
}

template <u64 MaxSize, XTreeNode* (*BuyNodeFn)(XTreeBase*, const void*)>
static FORCEINLINE XTreeIter* XTreeInsertNodeImpl(
    XTreeBase* pTree, XTreeIter* pOut, bool bAddLeft, XTreeNode* pWhere, const void* pVal)
{
    if (pTree->m_Mysize >= MaxSize)
        StdXlengthError_141158a70(g_szMapSetTooLong_1413246c8);

    XTreeNode* pNew = BuyNodeFn(pTree, pVal);
    ++pTree->m_Mysize;
    pNew->m_Parent = pWhere;

    if (pWhere == pTree->m_Myhead)
    {
        pTree->m_Myhead->m_Parent = pNew;
        pTree->m_Myhead->m_Left = pNew;
        pTree->m_Myhead->m_Right = pNew;
    }
    else if (bAddLeft)
    {
        pWhere->m_Left = pNew;
        if (pWhere == pTree->m_Myhead->m_Left)
            pTree->m_Myhead->m_Left = pNew;
    }
    else
    {
        pWhere->m_Right = pNew;
        if (pWhere == pTree->m_Myhead->m_Right)
            pTree->m_Myhead->m_Right = pNew;
    }

    for (XTreeNode* pCur = pNew; pCur->m_Parent->m_Color == 0; )
    {
        if (pCur->m_Parent == pCur->m_Parent->m_Parent->m_Left)
        {
            XTreeNode* pUncle = pCur->m_Parent->m_Parent->m_Right;
            if (pUncle->m_Color == 0)
            {
                pCur->m_Parent->m_Color = 1;
                pUncle->m_Color = 1;
                pCur->m_Parent->m_Parent->m_Color = 0;
                pCur = pCur->m_Parent->m_Parent;
            }
            else
            {
                if (pCur == pCur->m_Parent->m_Right)
                {
                    pCur = pCur->m_Parent;
                    XTreeLrotateHelper(pTree, pCur);
                }
                pCur->m_Parent->m_Color = 1;
                pCur->m_Parent->m_Parent->m_Color = 0;
                XTreeRrotate(pTree, pCur->m_Parent->m_Parent);
            }
        }
        else
        {
            XTreeNode* pUncle = pCur->m_Parent->m_Parent->m_Left;
            if (pUncle->m_Color == 0)
            {
                pCur->m_Parent->m_Color = 1;
                pUncle->m_Color = 1;
                pCur->m_Parent->m_Parent->m_Color = 0;
                pCur = pCur->m_Parent->m_Parent;
            }
            else
            {
                if (pCur == pCur->m_Parent->m_Left)
                {
                    pCur = pCur->m_Parent;
                    XTreeRrotate(pTree, pCur);
                }
                pCur->m_Parent->m_Color = 1;
                pCur->m_Parent->m_Parent->m_Color = 0;
                XTreeLrotateInline(pTree, pCur->m_Parent->m_Parent);
            }
        }
    }

    pTree->m_Myhead->m_Parent->m_Color = 1;
    pOut->m_Ptr = pNew;
    return pOut;
}
