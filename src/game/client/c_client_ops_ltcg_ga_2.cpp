// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_rotation32.h"
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from c_client_ops_ltcg_ga_7.cpp ---
namespace ag_u0 {
// Source Engine client entities: CUtlRBTree 32-bit left rotation routine (280 B).

namespace
{
using TreeType32 = UtlTree::CUtlRBTree<s32, 32>;
using Node32 = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType32 g_Tree_142323380;

static DECOMP_NOINLINE Node32* TreeLinks_140901340(TreeType32*, s32 index);

static FORCEINLINE void RotateLeft_Tree32(s32 elem)
{
    s32 right = TreeLinks_140901340(nullptr, elem)->m_Right;
    g_Tree_142323380.m_pElements[elem].m_Right = TreeLinks_140901340(nullptr, right)->m_Left;
    if (TreeLinks_140901340(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeLinks_140901340(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeLinks_140901340(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_142323380.m_Root)
    {
        if (TreeLinks_140901340(nullptr, TreeLinks_140901340(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142323380.m_Root = right;

    static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeLinks_140901340(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_Tree_142323380.m_pElements[index];
}
} // namespace

// @decomp va=0x140903100 symbol=RotateLeft_140903100 status=cleaned name=CUtlRBTree::RotateLeft_140903100 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140903100(TreeType32*, s32 elem)
{
    RotateLeft_Tree32(elem);
}
} // namespace ag_u0

// --- Merged from c_client_ops_ltcg_ga_8.cpp ---
namespace ag_u1 {
// Client entity factory functions (LTCG).

namespace AgW3cFactories
{
struct IMemAlloc
{
    virtual void  Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

struct StrDict
{
    u8     m_pad00[0x08];
    void** m_pEntries;
    u16    m_wMaxCount;
    u8     m_pad12[0x14];
    u16    m_wHighWater;
};

struct FactObj6cf
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x518 - 0x30];
    void*  m_pSym518;
    u8     m_pad520[0xA40 - 0x520];
};
} // namespace AgW3cFactories

using namespace AgW3cFactories;

extern "C"
{
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern StrDict    g_SymTable_1647ccf48;

extern void* g_vtbl_6cf0_1413f8260;
extern void* g_vtbl_6cf1_1413fb490;
extern void* g_vtbl_6cf2_1413ee4a8;
extern void* g_vtbl_6cf3_1413fc270;
extern void* g_vtbl_6cf4_1413fd490;

extern IMemAlloc* InitMemAlloc_140462930();
extern void       MemSet_14119FFD0(void* dst, s32 val, size_t n);
extern void       Hardpoint_Ctor_1406CF960(void* self);
extern u16        SymFind_140480FF0(StrDict* dict, const char** name);
extern u16*       SymGetKey_140481D30(StrDict* dict, u16 idx);
extern void*      SymInsert_14047BDA0(StrDict* dict, const char* name);
}

namespace AgW3cFactories
{
static FORCEINLINE void* MemAllocZero(size_t size)
{
    IMemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    void* mem = alloc->Alloc(size);
    MemSet_14119FFD0(mem, 0, size);
    return mem;
}

template <typename T>
static FORCEINLINE void* ReturnAdjusted(T* p, void* result)
{
    if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))))
        return nullptr;
    return result;
}
} // namespace AgW3cFactories

// @decomp va=0x1406cfd30 symbol=CreateHardpointFrontier_1406CFD30 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateHardpointFrontier_1406CFD30(s32 entnum, s32 serialNum)
{
    FactObj6cf* p = static_cast<FactObj6cf*>(MemAllocZero(0xA40));
    if (p)
    {
        Hardpoint_Ctor_1406CF960(p);
        void* res = &p->vtbl18;
        p->vtbl00 = &g_vtbl_6cf0_1413f8260;
        p->vtbl10 = &g_vtbl_6cf1_1413fb490;
        *static_cast<void**>(res) = &g_vtbl_6cf2_1413ee4a8;
        p->vtbl20 = &g_vtbl_6cf3_1413fc270;
        p->vtbl28 = &g_vtbl_6cf4_1413fd490;
        const char* key = "info_hardpoint_frontier";
        u16 idx = SymFind_140480FF0(&g_SymTable_1647ccf48, &key);
        void* sym;
        if (idx < g_SymTable_1647ccf48.m_wMaxCount && idx <= g_SymTable_1647ccf48.m_wHighWater &&
            *SymGetKey_140481D30(&g_SymTable_1647ccf48, idx) != idx &&
            (sym = g_SymTable_1647ccf48.m_pEntries[idx * 2 + 1]) != nullptr)
        {
            p->m_pSym518 = sym;
        }
        else
        {
            p->m_pSym518 = SymInsert_14047BDA0(&g_SymTable_1647ccf48, "info_hardpoint_frontier");
        }
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}
} // namespace ag_u1

// --- Merged from c_client_ops_ltcg_ga_9.cpp ---
namespace ag_u2 {
// Source Engine client entities: RB-tree left rotations and tree node/size
// traversal compiled with LTCG (214-280 B).

namespace AgW5aLtcg
{
using TreeType32 = UtlTree::CUtlRBTree<s32, 32>;
using Node32 = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct TreeSub98
{
    u8 m_pad00[0x1D9];
    u8 m_bFlag1D9; // +0x1D9
};

struct TreeNode
{
    u8         m_pad00[0x5C];
    s32        m_nSize5C;     // +0x5C
    u8         m_pad60[0x38];
    TreeSub98* m_pSub98;      // +0x98
    u8         m_padA0[0xC8];
    TreeNode*  m_pSibling168; // +0x168
    u8         m_pad170[0x28];
    TreeNode*  m_pParent198;  // +0x198
    TreeNode*  m_pChild1A0;   // +0x1A0
    u8         m_pad1A8[0x08];
    u16        m_wIdx1B0;     // +0x1B0
};

struct SizeTableEntry
{
    s32 m_nSize;
    s32 m_pad04;
};

struct SizeTableMgr
{
    u8              m_pad00[0x88];
    SizeTableEntry* m_pEntries88; // +0x88
};
} // namespace AgW5aLtcg

using namespace AgW5aLtcg;

extern "C"
{
    extern TreeType32    g_TreeA_1422D3B30;
    extern TreeType32    g_TreeB_1422C8CF0;
    extern SizeTableMgr* g_SizeTableMgr_14d4e6d50;
}

static DECOMP_NOINLINE Node32* TreeALinks_140711E40(TreeType32*, s32 index);
static DECOMP_NOINLINE Node32* TreeBLinks_1407121A0(TreeType32*, s32 index);

static FORCEINLINE void RotateLeft_TreeA(s32 elem)
{
    s32 right = TreeALinks_140711E40(nullptr, elem)->m_Right;
    g_TreeA_1422D3B30.m_pElements[elem].m_Right = TreeALinks_140711E40(nullptr, right)->m_Left;
    if (TreeALinks_140711E40(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeALinks_140711E40(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeA_1422D3B30).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeALinks_140711E40(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeA_1422D3B30).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_TreeA_1422D3B30.m_Root)
    {
        if (TreeALinks_140711E40(nullptr, TreeALinks_140711E40(nullptr, elem)->m_Parent)->m_Left == elem)
            g_TreeA_1422D3B30.m_pElements[TreeALinks_140711E40(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_TreeA_1422D3B30.m_pElements[TreeALinks_140711E40(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_TreeA_1422D3B30.m_Root = right;

    static_cast<volatile TreeType32&>(g_TreeA_1422D3B30).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_TreeA_1422D3B30).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeALinks_140711E40(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_TreeA_1422D3B30.m_pElements[index];
}

static FORCEINLINE void RotateLeft_TreeB(s32 elem)
{
    s32 right = TreeBLinks_1407121A0(nullptr, elem)->m_Right;
    g_TreeB_1422C8CF0.m_pElements[elem].m_Right = TreeBLinks_1407121A0(nullptr, right)->m_Left;
    if (TreeBLinks_1407121A0(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeBLinks_1407121A0(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeB_1422C8CF0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeBLinks_1407121A0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeB_1422C8CF0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_TreeB_1422C8CF0.m_Root)
    {
        if (TreeBLinks_1407121A0(nullptr, TreeBLinks_1407121A0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_TreeB_1422C8CF0.m_pElements[TreeBLinks_1407121A0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_TreeB_1422C8CF0.m_pElements[TreeBLinks_1407121A0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_TreeB_1422C8CF0.m_Root = right;

    static_cast<volatile TreeType32&>(g_TreeB_1422C8CF0).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_TreeB_1422C8CF0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeBLinks_1407121A0(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_TreeB_1422C8CF0.m_pElements[index];
}

// @decomp va=0x140714780 symbol=RotateLeft_140714780 status=cleaned name=sub_140714780 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714780(TreeType32*, s32 elem)
{
    RotateLeft_TreeA(elem);
}

// @decomp va=0x140714e40 symbol=RotateLeft_140714E40 status=cleaned name=sub_140714e40 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714E40(TreeType32*, s32 elem)
{
    RotateLeft_TreeB(elem);
}

// @decomp va=0x14072fc60 symbol=Tree_CountNodesAndSize_14072FC60 status=cleaned name=sub_14072fc60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_CountNodesAndSize_14072FC60(TreeNode* root, s32* outCount, s32* outSize)
{
    *outCount = 0;
    *outSize = 0;
    TreeNode* cur = root;
    while (cur)
    {
        ++(*outCount);
        s32 sz;
        if (cur->m_pSub98 && cur->m_pSub98->m_bFlag1D9)
            sz = (cur->m_wIdx1B0 != 0xFFFFu) ? g_SizeTableMgr_14d4e6d50->m_pEntries88[cur->m_wIdx1B0].m_nSize : 0;
        else
            sz = cur->m_nSize5C;
        *outSize += sz;
        TreeNode* child = cur->m_pChild1A0;
        s32 numKids = 0;
        for (TreeNode* k = child; k; k = k->m_pSibling168)
            ++numKids;
        if (numKids != 0)
        {
            cur = child;
            continue;
        }
        while (cur)
        {
            if (cur->m_pSibling168)
            {
                cur = cur->m_pSibling168;
                break;
            }
            cur = cur->m_pParent198;
        }
    }
}
} // namespace ag_u2
