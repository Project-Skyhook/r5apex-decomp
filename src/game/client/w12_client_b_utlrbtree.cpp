// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace ClientRBTree
{

struct IMemAlloc
{
    virtual void V0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void V2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void V4() = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    IMemAlloc* CreateMemAlloc_140462930();
}

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct CUtlMemoryStatic
{
    T*  m_pMemory;     // +0x00
    s64 m_nAllocCount; // +0x08
    s64 m_nGrowSize;   // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
                g_pMemAlloc_14D40B538->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct Links_t
{
    u16 m_Left;   // +0x00
    u16 m_Right;  // +0x02
    u16 m_Parent; // +0x04
    u16 m_Tag;    // +0x06

    FORCEINLINE Links_t() : m_Left(0xFFFF), m_Right(0xFFFF), m_Parent(0xFFFF), m_Tag(1) {}
};

template <typename Data_t, int TagId>
struct CUtlRBTree
{
    static constexpr u16 INVALID = 0xFFFF;
    enum { RED = 0, BLACK = 1 };

    struct Node_t
    {
        Links_t m_Links;
        Data_t  m_Data;
    };

    void*                    m_LessFunc;      // +0x00
    CUtlMemoryStatic<Node_t> m_Elements;      // +0x08 (m_pMemory +0x08, m_nAllocCount +0x10, m_nGrowSize +0x18)
    u16                      m_Root;          // +0x20
    u16                      m_NumElements;   // +0x22
    u16                      m_FirstFree;     // +0x24
    u16                      m_LastAlloc;     // +0x26
    Node_t*                  m_pElements;     // +0x28

    DECOMP_NOINLINE Links_t& Links(u16 i)
    {
        static Links_t s_Sentinel;
        return (i != INVALID) ? m_Elements.m_pMemory[i].m_Links : s_Sentinel;
    }

    FORCEINLINE u16 LeftChild(u16 i) { return (i != INVALID) ? Links(i).m_Left : INVALID; }
    FORCEINLINE u16 RightChild(u16 i) { return (i != INVALID) ? Links(i).m_Right : INVALID; }
    FORCEINLINE u16 Parent(u16 i) { return (i != INVALID) ? Links(i).m_Parent : INVALID; }
    FORCEINLINE u16 NodeColor(u16 i) { return (i != INVALID) ? Links(i).m_Tag : BLACK; }
    FORCEINLINE bool IsRed(u16 i) { return NodeColor(i) == RED; }
    FORCEINLINE bool IsBlack(u16 i) { return NodeColor(i) == BLACK; }
    FORCEINLINE bool IsRoot(u16 i) { return i == m_Root; }
    FORCEINLINE bool IsValidIndex(u16 i)
    {
        return i < static_cast<u16>(m_Elements.m_nAllocCount) && i <= m_LastAlloc && Links(i).m_Left != i;
    }

    DECOMP_NOINLINE void RotateLeft(u16 elem)
    {
        u16 rightchild = Links(elem).m_Right;
        u16 rcLeft = Links(rightchild).m_Left;
        m_Elements.m_pMemory[elem].m_Links.m_Right = rcLeft;
        if (Links(rightchild).m_Left != INVALID)
            m_Elements.m_pMemory[Links(rightchild).m_Left].m_Links.m_Parent = elem;
        if (rightchild != INVALID)
        {
            u16 p = Links(elem).m_Parent;
            m_Elements.m_pMemory[rightchild].m_Links.m_Parent = p;
        }
        if (!IsRoot(elem))
        {
            if (Links(Links(elem).m_Parent).m_Left == elem)
                m_Elements.m_pMemory[Links(elem).m_Parent].m_Links.m_Left = rightchild;
            else
                m_Elements.m_pMemory[Links(elem).m_Parent].m_Links.m_Right = rightchild;
        }
        else
            m_Root = rightchild;
        m_Elements.m_pMemory[rightchild].m_Links.m_Left = elem;
        if (elem != INVALID)
            m_Elements.m_pMemory[elem].m_Links.m_Parent = rightchild;
    }

    DECOMP_NOINLINE void RotateRight(u16 elem)
    {
        u16 leftchild = Links(elem).m_Left;
        u16 lcRight = Links(leftchild).m_Right;
        m_Elements.m_pMemory[elem].m_Links.m_Left = lcRight;
        if (Links(leftchild).m_Right != INVALID)
        {
            u16 r = Links(leftchild).m_Right;
            m_Elements.m_pMemory[r].m_Links.m_Parent = elem;
        }
        if (leftchild != INVALID)
        {
            u16 p = Links(elem).m_Parent;
            m_Elements.m_pMemory[leftchild].m_Links.m_Parent = p;
        }
        if (!IsRoot(elem))
        {
            if (Links(Links(elem).m_Parent).m_Right == elem)
                m_Elements.m_pMemory[Links(elem).m_Parent].m_Links.m_Right = leftchild;
            else
                m_Elements.m_pMemory[Links(elem).m_Parent].m_Links.m_Left = leftchild;
        }
        else
            m_Root = leftchild;
        m_Elements.m_pMemory[leftchild].m_Links.m_Right = elem;
        if (elem != INVALID)
            m_Elements.m_pMemory[elem].m_Links.m_Parent = leftchild;
    }

    DECOMP_NOINLINE void InsertRebalance(u16 elem)
    {
        while (!IsRoot(elem) && Links(Links(elem).m_Parent).m_Tag == RED)
        {
            u16 parent = Links(elem).m_Parent;
            u16 grandparent = Links(parent).m_Parent;
            if (parent == Links(Links(parent).m_Parent).m_Left)
            {
                u16 uncle = Links(grandparent).m_Right;
                if (Links(uncle).m_Tag == RED)
                {
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[uncle].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[grandparent].m_Links.m_Tag = RED;
                    elem = grandparent;
                }
                else
                {
                    if (elem == Links(Links(elem).m_Parent).m_Right)
                    {
                        elem = parent;
                        RotateLeft(elem);
                    }
                    u16 p = Links(elem).m_Parent;
                    u16 gp = Links(p).m_Parent;
                    m_Elements.m_pMemory[p].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[gp].m_Links.m_Tag = RED;
                    RotateRight(gp);
                }
            }
            else
            {
                u16 uncle = Links(grandparent).m_Left;
                if (Links(uncle).m_Tag == RED)
                {
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[uncle].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[grandparent].m_Links.m_Tag = RED;
                    elem = grandparent;
                }
                else
                {
                    if (elem == Links(Links(elem).m_Parent).m_Left)
                    {
                        elem = parent;
                        RotateRight(elem);
                    }
                    u16 p = Links(elem).m_Parent;
                    u16 gp = Links(p).m_Parent;
                    m_Elements.m_pMemory[p].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[gp].m_Links.m_Tag = RED;
                    RotateLeft(gp);
                }
            }
        }
        m_Elements.m_pMemory[m_Root].m_Links.m_Tag = BLACK;
    }

    DECOMP_NOINLINE void RemoveRebalance(u16 elem)
    {
        while (elem != m_Root && Links(elem).m_Tag == BLACK)
        {
            u16 parent = Links(elem).m_Parent;
            if (elem == Links(parent).m_Left)
            {
                u16 sibling = Links(parent).m_Right;
                if (Links(sibling).m_Tag == RED)
                {
                    m_Elements.m_pMemory[sibling].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = RED;
                    RotateLeft(parent);
                    parent = Links(elem).m_Parent;
                    sibling = Links(parent).m_Right;
                }
                if (Links(Links(sibling).m_Left).m_Tag == BLACK && Links(Links(sibling).m_Right).m_Tag == BLACK)
                {
                    if (sibling != INVALID)
                        m_Elements.m_pMemory[sibling].m_Links.m_Tag = RED;
                    elem = parent;
                }
                else
                {
                    if (Links(Links(sibling).m_Right).m_Tag == BLACK)
                    {
                        u16 sl = Links(sibling).m_Left;
                        m_Elements.m_pMemory[sl].m_Links.m_Tag = BLACK;
                        m_Elements.m_pMemory[sibling].m_Links.m_Tag = RED;
                        RotateRight(sibling);
                        parent = Links(elem).m_Parent;
                        sibling = Links(parent).m_Right;
                    }
                    u16 pTag = Links(parent).m_Tag;
                    m_Elements.m_pMemory[sibling].m_Links.m_Tag = pTag;
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = BLACK;
                    u16 sr = Links(sibling).m_Right;
                    m_Elements.m_pMemory[sr].m_Links.m_Tag = BLACK;
                    RotateLeft(parent);
                    elem = m_Root;
                }
            }
            else
            {
                u16 sibling = Links(parent).m_Left;
                if (Links(sibling).m_Tag == RED)
                {
                    m_Elements.m_pMemory[sibling].m_Links.m_Tag = BLACK;
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = RED;
                    RotateRight(parent);
                    parent = Links(elem).m_Parent;
                    sibling = Links(parent).m_Left;
                }
                if (Links(Links(sibling).m_Right).m_Tag == BLACK && Links(Links(sibling).m_Left).m_Tag == BLACK)
                {
                    if (sibling != INVALID)
                        m_Elements.m_pMemory[sibling].m_Links.m_Tag = RED;
                    elem = parent;
                }
                else
                {
                    if (Links(Links(sibling).m_Left).m_Tag == BLACK)
                    {
                        u16 sr = Links(sibling).m_Right;
                        m_Elements.m_pMemory[sr].m_Links.m_Tag = BLACK;
                        m_Elements.m_pMemory[sibling].m_Links.m_Tag = RED;
                        RotateLeft(sibling);
                        parent = Links(elem).m_Parent;
                        sibling = Links(parent).m_Left;
                    }
                    u16 pTag = Links(parent).m_Tag;
                    m_Elements.m_pMemory[sibling].m_Links.m_Tag = pTag;
                    m_Elements.m_pMemory[parent].m_Links.m_Tag = BLACK;
                    u16 sl = Links(sibling).m_Left;
                    m_Elements.m_pMemory[sl].m_Links.m_Tag = BLACK;
                    RotateRight(parent);
                    elem = m_Root;
                }
            }
        }
        m_Elements.m_pMemory[elem].m_Links.m_Tag = BLACK;
    }

    DECOMP_NOINLINE void RemoveAll()
    {
        if (m_LastAlloc != INVALID)
        {
            u16 allocCount = static_cast<u16>(m_Elements.m_nAllocCount);
            u16 cur = (allocCount > 0) ? 0 : INVALID;
            while (cur != INVALID)
            {
                if (cur < allocCount && cur <= m_LastAlloc && Links(cur).m_Left != cur)
                {
                    m_Elements.m_pMemory[cur].m_Links.m_Right = m_FirstFree;
                    m_Elements.m_pMemory[cur].m_Links.m_Left = cur;
                    m_FirstFree = cur;
                }
                if (cur == m_LastAlloc)
                    break;
                u16 next = cur + 1;
                cur = (next < allocCount) ? next : INVALID;
            }
            m_Root = INVALID;
            m_NumElements = 0;
        }
    }

    DECOMP_NOINLINE void Purge()
    {
        RemoveAll();
        m_FirstFree = INVALID;
        m_Elements.Purge();
        m_LastAlloc = INVALID;
    }
};

struct Data16 { u8 pad[0x10]; };
struct Data24 { u8 pad[0x18]; };
typedef CUtlRBTree<Data16, 0> Tree16A;
typedef CUtlRBTree<Data16, 1> Tree16B;
typedef CUtlRBTree<Data16, 2> Tree16C;
typedef CUtlRBTree<Data16, 3> Tree16D;
typedef CUtlRBTree<Data24, 4> Tree24;

extern "C" CUtlMemoryStatic<u8> g_MemA_1407B4D00;
extern "C" CUtlMemoryStatic<u8> g_MemB_1407B4D60;
extern "C" CUtlMemoryStatic<u8> g_MemC_1407B4DC0;
extern "C" CUtlMemoryStatic<u8> g_MemD_1407B4E20;

// @decomp va=0x1407b4060 symbol=?Links@?$CUtlRBTree@UData16@ClientRBTree@@$0A@@ClientRBTree@@QEAAAEAULinks_t@2@G@Z status=cleaned name=CUtlRBTree<Data16,0>::Links subsys=client_entities
// @decomp va=0x1407b6720 symbol=?Links@?$CUtlRBTree@UData16@ClientRBTree@@$00@ClientRBTree@@QEAAAEAULinks_t@2@G@Z status=cleaned name=CUtlRBTree<Data16,1>::Links subsys=client_entities
// @decomp va=0x1407b6ae0 symbol=?Links@?$CUtlRBTree@UData16@ClientRBTree@@$01@ClientRBTree@@QEAAAEAULinks_t@2@G@Z status=cleaned name=CUtlRBTree<Data16,2>::Links subsys=client_entities
// @decomp va=0x1407b7180 symbol=?Links@?$CUtlRBTree@UData16@ClientRBTree@@$02@ClientRBTree@@QEAAAEAULinks_t@2@G@Z status=cleaned name=CUtlRBTree<Data16,3>::Links subsys=client_entities
// @decomp va=0x1407b6c50 symbol=?Links@?$CUtlRBTree@UData24@ClientRBTree@@$03@ClientRBTree@@QEAAAEAULinks_t@2@G@Z status=cleaned name=CUtlRBTree<Data24,4>::Links subsys=client_entities

static void Instantiate(Tree16A* a, Tree16B* b, Tree16C* c, Tree16D* d, Tree24* t24, u16 i)
{
    (void)a->Links(i);
    (void)b->Links(i);
    (void)c->Links(i);
    (void)d->Links(i);
    (void)t24->Links(i);
}

} // namespace ClientRBTree

void* g_ClientRBTreeKeep = (void*)&ClientRBTree::Instantiate;
