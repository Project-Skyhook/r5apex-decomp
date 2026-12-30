// Client container, linked-list, CUtlMemory, CUtlVector, and destructor templates.
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};
static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

// ===========================================================================
// Exact template clones in client_entities (0x140680000..0x140780000).

namespace ClientContainerClones
{

extern "C" IMemAlloc* g_pMemAlloc;

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// ---------------------------------------------------------------------------
// CUtlLinkedList<Elem10> node allocation clones
// ---------------------------------------------------------------------------
struct LinkedIter
{
    u16 index;
    LinkedIter(u16 i) : index(i) {}
};

struct LinkedElem10
{
    u16 m_Data[3];
    u16 m_Previous;
    u16 m_Next;
};
static_assert(sizeof(LinkedElem10) == 10, "elem10");

struct LinkedList10
{
    LinkedElem10* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedIter m_LastAlloc;
    u8 pad_24[4];
    LinkedElem10* m_pElements;

    FORCEINLINE bool valid(const LinkedIter& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedIter next(const LinkedIter& i) const { u16 idx = i.index + 1; return valid(idx) ? LinkedIter(idx) : LinkedIter(0xffff); }
    FORCEINLINE LinkedIter first() const { return valid(0) ? LinkedIter(0) : LinkedIter(0xffff); }

    FORCEINLINE void Grow()
    {
        s64 nGrowSize = m_nGrowSize;
        if (nGrowSize < 0)
            return;
        s64 nNewAlloc = 0;
        s64 nNewSize = m_nAllocationCount + 1;
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nNewAlloc = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            nNewAlloc = m_nAllocationCount;
            if (!nNewAlloc)
                nNewAlloc = (31 + sizeof(LinkedElem10)) / sizeof(LinkedElem10);
            while (nNewAlloc < nNewSize)
                nNewAlloc *= 2;
        }
        if ((u16)nNewAlloc < nNewSize)
        {
            if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
                --nNewAlloc;
            else
            {
                if ((u16)nNewSize != nNewSize)
                    return;
                while ((u16)nNewAlloc < nNewSize)
                    nNewAlloc = (nNewAlloc + nNewSize) / 2;
            }
        }
        m_nAllocationCount = nNewAlloc;
        if (m_pMemory)
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Realloc(m_pMemory, (size_t)m_nAllocationCount * sizeof(LinkedElem10));
        else
        {
            size_t bytes = (size_t)nNewAlloc * sizeof(LinkedElem10);
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Alloc(bytes);
        }
    }
};

// ---------------------------------------------------------------------------
// CUtlRBTree<Node16> NewNode clones
// ---------------------------------------------------------------------------
struct Node16 { u64 value; u16 left, right, parent, tag; };

template<typename NodeT>
struct Tree
{
    NodeT* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    NodeT* base;

    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const { return Valid(last) ? After(last) : First(); }

    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = (31 + s64(sizeof(NodeT))) / s64(sizeof(NodeT));
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<NodeT*>(GetMemAlloc()->Realloc(nodes, count * sizeof(NodeT)));
        else
        {
            auto bytes = count * sizeof(NodeT);
            nodes = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }
};

// ---------------------------------------------------------------------------
// GrowExternalStorage clone
// ---------------------------------------------------------------------------
static FORCEINLINE s64 CalcNewAlloc_Ext(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <size_t ElemSize>
struct UtlMemExt
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s64 m_nSavedGrowSize;

    FORCEINLINE void ConvertToGrowableMemory(s64 nGrowSize)
    {
        if (m_nGrowSize >= 0)
            return;
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount)
        {
            size_t nNumBytes = m_nAllocationCount * ElemSize;
            u8* pMemory = (u8*)GetMemAlloc()->Alloc(nNumBytes);
            memcpy(pMemory, m_pMemory, nNumBytes);
            m_pMemory = pMemory;
        }
        else
        {
            m_pMemory = nullptr;
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            ConvertToGrowableMemory(m_nSavedGrowSize);
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc_Ext(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(nNew)) + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
            return;
        }
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
    }
};

// ---------------------------------------------------------------------------
// Pointer vector Append clone
// ---------------------------------------------------------------------------
template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc_Ext(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

template<typename NodeT>
static FORCEINLINE u16 TreeNewNodeImpl(Tree<NodeT>* __restrict tree, int& growFails, int& idxFails)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        typename Tree<NodeT>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (growFails < 10) ++growFails;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (idxFails < 10) ++idxFails;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}

static FORCEINLINE u16 LinkedListAllocImpl(LinkedList10* __restrict self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedIter candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            self->Grow();
            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10) ++overflow;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10) ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }
    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern "C" int g_ll_ovf_1406B3510, g_ll_inv_1406B3510;
extern "C" int g_ll_ovf_1406BB000, g_ll_inv_1406BB000;
extern "C" int g_ll_ovf_1406BB220, g_ll_inv_1406BB220;
extern "C" int g_tn_gf_1406B61B0, g_tn_if_1406B61B0;
extern "C" int g_tn_gf_1406B63C0, g_tn_if_1406B63C0;
extern "C" int g_tn_gf_14070E6D0, g_tn_if_14070E6D0;
extern "C" TailVector<8> g_ptrvec_140698AE0;
extern "C" ScriptBinding::SQTypeTag g_entClass_1406AEE40;
extern "C" void SyncPropAnimCycle_1407CDFA0(void*, void*, float, float, const char*);

} // namespace ClientContainerClones
namespace ClientContainerClones
{

// @decomp va=0x1406b3510 symbol=LinkedList10_AllocNode_1406B3510 status=cleaned name=CUtlLinkedList<Elem10>::AllocNode_A subsys=client_entities
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_1406B3510(LinkedList10* __restrict self)
{
    return LinkedListAllocImpl(self, g_ll_ovf_1406B3510, g_ll_inv_1406B3510);
}

// @decomp va=0x1406bb000 symbol=LinkedList10_AllocNode_1406BB000 status=cleaned name=CUtlLinkedList<Elem10>::AllocNode_B subsys=client_entities
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_1406BB000(LinkedList10* __restrict self)
{
    return LinkedListAllocImpl(self, g_ll_ovf_1406BB000, g_ll_inv_1406BB000);
}

// @decomp va=0x1406bb220 symbol=LinkedList10_AllocNode_1406BB220 status=cleaned name=CUtlLinkedList<Elem10>::AllocNode_C subsys=client_entities
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_1406BB220(LinkedList10* __restrict self)
{
    return LinkedListAllocImpl(self, g_ll_ovf_1406BB220, g_ll_inv_1406BB220);
}

// @decomp va=0x1406b61b0 symbol=TreeNewNode_1406B61B0 status=cleaned name=CUtlRBTree<Node16>::NewNode_A subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_1406B61B0(Tree<Node16>* __restrict tree)
{
    return TreeNewNodeImpl(tree, g_tn_gf_1406B61B0, g_tn_if_1406B61B0);
}

// @decomp va=0x1406b63c0 symbol=TreeNewNode_1406B63C0 status=cleaned name=CUtlRBTree<Node16>::NewNode_B subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_1406B63C0(Tree<Node16>* __restrict tree)
{
    return TreeNewNodeImpl(tree, g_tn_gf_1406B63C0, g_tn_if_1406B63C0);
}

// @decomp va=0x14070e6d0 symbol=TreeNewNode_14070E6D0 status=cleaned name=CUtlRBTree<Node16>::NewNode_C subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14070E6D0(Tree<Node16>* __restrict tree)
{
    return TreeNewNodeImpl(tree, g_tn_gf_14070E6D0, g_tn_if_14070E6D0);
}

// @decomp va=0x14070e260 symbol=GrowExternalStorage_14070E260 status=cleaned name=CUtlMemory<Elem48>::GrowExternalStorage subsys=client_entities
extern "C" DECOMP_NOINLINE void GrowExternalStorage_14070E260(UtlMemExt<48>* __restrict self, s64 extra)
{
    self->Grow(extra);
}

// @decomp va=0x140698ae0 symbol=AppendPointer_140698AE0 status=cleaned name=CUtlVector<void*>::AppendPointer subsys=client_entities
extern "C" DECOMP_NOINLINE int AppendPointer_140698AE0(void*, void* const* __restrict value)
{
    auto& list = g_ptrvec_140698AE0;
    int index = list.m_Size;
    list.AddMultipleToTail(1);
    reinterpret_cast<void**>(list.m_Memory.m_pMemory)[index] = *value;
    return index;
}

// @decomp va=0x1406aee40 symbol=SQ_ApplyNamed_1406AEE40 status=cleaned name=SQ_ApplyNamed subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ApplyNamed_1406AEE40(ScriptBinding::VM* vm)
{
    void* receiver;
    if (!ScriptBinding::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptBinding::Value* args = vm->args;
    const char* name = args[4].stringObject + 0x40;
    float second = args[3].type == 0x05000004 ? args[3].number : float(args[3].integer);
    float first = args[2].type == 0x05000004 ? args[2].number : float(args[2].integer);
    ScriptBinding::Value arg = args[1];
    void* entity = ScriptBinding::CastType(arg.tagLane, &arg, &g_entClass_1406AEE40);
    SyncPropAnimCycle_1407CDFA0(receiver, entity, first, second, name);
    return ScriptBinding::Finish(vm, 0);
}
} // namespace ClientContainerClones

// ===========================================================================
// Source client CUtlLinkedList / CUtlRBTree node allocation instantiations.

namespace ClientLinkedLists
{

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct ListNode
{
    u8 pad[ElemSize];
    u16& Prev() { return *reinterpret_cast<u16*>(pad + PrevOff); }
    u16& Next() { return *reinterpret_cast<u16*>(pad + NextOff); }
};

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    u16    m_Head;             // +0x18
    u16    m_Tail;             // +0x1a
    u16    m_FirstFree;        // +0x1c
    u16    m_ElementCount;     // +0x1e
    u16    m_TotalElements;    // +0x20
    u16    m_LastAlloc;        // +0x22
    u8     m_pad24[4];
    NodeT* m_pElements;        // +0x28

    struct Iter
    {
        u16 idx;
        FORCEINLINE Iter(u16 i) : idx(i) {}
        FORCEINLINE operator u16() const { return idx; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(0xffff); }
    FORCEINLINE Iter After(u16 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(0xffff); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE u16 AllocInternal(int& ovf, int& inv)
    {
        u16 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[m_FirstFree].Next();
        }
        m_pMemory[elem].Next() = elem;
        m_pMemory[elem].Prev() = elem;
        return elem;
    }
};

// Variant with m_FirstFree/m_ElementCount/m_TotalElements/m_LastAlloc at +0x18..+0x23 (global)
template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16B
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    u16    m_Head;
    u16    m_Tail;
    u16    m_FirstFree;
    u16    m_ElementCount;
    u16    m_TotalElements;
    u16    m_LastAlloc;
    u8     m_pad24[4];
    NodeT* m_pElements;

    struct Iter
    {
        u16 idx;
        FORCEINLINE Iter(u16 i) : idx(i) {}
        FORCEINLINE operator u16() const { return idx; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(0xffff); }
    FORCEINLINE Iter After(u16 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(0xffff); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE u16 AllocInternal(int& ovf, int& inv)
    {
        u16 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[m_FirstFree].Next();
        }
        m_pMemory[elem].Next() = elem;
        m_pMemory[elem].Prev() = elem;
        return elem;
    }
};

// 32-bit index linked list
template <size_t ElemSize, size_t NextOff>
struct LinkedList32
{
    struct NodeT
    {
        u8 pad[ElemSize];
        s32& Next() { return *reinterpret_cast<s32*>(pad + NextOff); }
    };
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    s32    m_Head;             // +0x18
    s32    m_Tail;             // +0x1c
    s32    m_FirstFree;        // +0x20
    s32    m_ElementCount;     // +0x24
    s32    m_TotalElements;    // +0x28
    s32    m_LastAlloc;        // +0x2c
    NodeT* m_pElements;        // +0x30

    struct Iter
    {
        s32 idx;
        FORCEINLINE Iter(s32 i) : idx(i) {}
        FORCEINLINE operator s32() const { return idx; }
    };

    FORCEINLINE bool Valid(s32 i) const { return u32(i) < u32(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(-1); }
    FORCEINLINE Iter After(s32 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(-1); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (size < wanted)
        {
            if (size == 0 && wanted < 0)
                size = -1;
            else
            {
                while (size < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE s32 AllocInternal(int& ovf, int& inv)
    {
        s32 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[elem].Next();
        }
        m_pMemory[elem].Next() = -1;
        return elem;
    }
};

extern "C" int g_ll_ovf_6b6780, g_ll_inv_6b6780;
extern "C" int g_ll_ovf_6b7510, g_ll_inv_6b7510;
extern "C" int g_ll_ovf_6b6a50, g_ll_inv_6b6a50;
extern "C" int g_ll_ovf_70ea00, g_ll_inv_70ea00;
extern "C" int g_ll_ovf_6b5d10, g_ll_inv_6b5d10;
extern "C" int g_ll_ovf_6b5fa0, g_ll_inv_6b5fa0;
extern "C" LinkedList16<32, 0x18, 0x1a> g_list_6b6a50;
extern "C" LinkedList16<24, 0x10, 0x12> g_list_70ea00;

} // namespace ClientLinkedLists
namespace ClientLinkedLists
{

extern "C" {

// @decomp va=0x1406b6780 symbol=LinkedList20_AllocNode status=cleaned name=CUtlLinkedList<Elem20>::AllocNode subsys=client_entities
DECOMP_NOINLINE u16 LinkedList20_AllocNode(LinkedList16<20, 0x10, 0x12>* __restrict self)
{
    return self->AllocInternal(g_ll_ovf_6b6780, g_ll_inv_6b6780);
}

// @decomp va=0x1406b7510 symbol=LinkedList320_AllocNode status=cleaned name=CUtlLinkedList<Elem320>::AllocNode subsys=client_entities
DECOMP_NOINLINE u16 LinkedList320_AllocNode(LinkedList16<320, 0x130, 0x132>* __restrict self)
{
    return self->AllocInternal(g_ll_ovf_6b7510, g_ll_inv_6b7510);
}

} // extern "C"
} // namespace ClientLinkedLists

// ===========================================================================
// Source client CUtlMemory / CUtlVector growth and insertion instantiations.

namespace ClientUtlTemplates
{

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Alloc(nBytes));
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNewSize = m_nAllocationCount + num;
        EnsureCapacity(nNewSize);
    }
};

template <size_t ElemSize>
struct UtlVec64
{
    UtlMem64<ElemSize> m_Memory;
    s32                m_Size;
};

struct Elem24
{
    u64 q[3];
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;
    const char* m_pszFunction;
    const char* m_pszDescription;
    const char* m_pszReturnType;
    const char* m_pszArgTypes;
    u8          m_b28;
    u8          m_bIsStatic;
    u8          pad_2a[2];
    s32         m_nFlags;
    const char* m_pParamTypes;
    s32         m_nParamCount;
    s32         m_nReturnType;
    u64         m_ParamMem;
    s64         m_ParamCap;
    s64         m_ParamGrow;
    s32         m_ParamSize;
    s32         m_ParamPad;
    void*       m_pAdapter;

    FORCEINLINE ScriptFuncBinding()
    {
        m_ParamMem = 0;
        m_ParamCap = 0;
        m_ParamGrow = 0;
        m_ParamSize = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

} // namespace ClientUtlTemplates

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientUtlTemplates
{

extern "C" {

// @decomp va=0x1406b65d0 symbol=CUtlMemory8_Grow status=cleaned name=CUtlMemory<8>::Grow subsys=client_entities
DECOMP_NOINLINE void CUtlMemory8_Grow(UtlMem64<8>* pMem, s64 num)
{
    pMem->Grow(num);
}

// @decomp va=0x140697e40 symbol=ScriptFuncVec_AddToTail status=cleaned name=CUtlVector<ScriptFuncBinding>::AddToTail subsys=client_entities
DECOMP_NOINLINE s32 ScriptFuncVec_AddToTail(UtlVec64<0x68>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    ScriptFuncBinding* pDst = reinterpret_cast<ScriptFuncBinding*>(pVec->m_Memory.m_pMemory) + elem;
    new (pDst) ScriptFuncBinding();
    return elem;
}

} // extern "C"

} // namespace ClientUtlTemplates

// ===========================================================================
// Global CUtlVector<Elem64>::AddToTail and vector accessor helper.

namespace ClientUtlVec64
{

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

struct Elem64
{
    u64 q[8];
};

struct UtlVec64Global
{
    UtlMem64<64> m_Memory;
    s32          m_Size;
};

extern "C" UtlVec64Global g_Vec64_164323510;

struct Vec3 { f32 x, y, z; };
struct EntityWithPos
{
    u8 pad00[0xd0];
    Vec3 m_vecPos;
};
struct IEntList
{
    virtual void V0() = 0;
    void* pad[13];
    virtual EntityWithPos* GetEntity(s32 idx) = 0; // +0x70
};
extern "C" IEntList* g_pEntList_1414138F0;
extern "C" const char g_szFmt_141411068[];
extern "C" Vec3 g_vecOrigin_167215080;
extern "C" void Warn_1408DDB70(const char* fmt, s32 idx);

} // namespace ClientUtlVec64
namespace ClientUtlVec64
{

extern "C" {

// @decomp va=0x14069aee0 symbol=UtlVec64_AddToTail status=cleaned name=CUtlVector<Elem64>::AddToTail subsys=client_entities
DECOMP_NOINLINE s32 UtlVec64_AddToTail(void*, const Elem64* pSrc)
{
    s32 elem = g_Vec64_164323510.m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - g_Vec64_164323510.m_Memory.m_nAllocationCount > 0)
        g_Vec64_164323510.m_Memory.EnsureCapacity(nNewSize);
    g_Vec64_164323510.m_Size++;
    *reinterpret_cast<Elem64*>(g_Vec64_164323510.m_Memory.m_pMemory + static_cast<s64>(elem) * 64) = *pSrc;
    return elem;
}

} // extern "C"
} // namespace ClientUtlVec64

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity containers, game systems, panels, and script bindings
// ---------------------------------------------------------------------------

struct UtlElem72
{
    int m_nFlags;
    int m_nNext;
    u8 pad[0x48 - 8];
};

struct UtlElem32
{
    int m_a, m_b, m_c, m_d;
    u8 pad[0x20 - 16];
};

template <typename T>
struct UtlListStub
{
    void* m_pPad;
    T* m_pMemory; // +0x08
};

struct C_TeamEnt
{
    u8 pad_000[0xa00];
    int m_nStat[4]; // +0xa00..+0xa0c
    u8 pad_a10[4];
    int m_nTeamIdx; // +0xa14
};

class ISQStateClient
{
public:
    virtual void vf00() = 0;
};

struct SQObject16
{
    u32 _type;
    u32 _pad;
    union
    {
        int _integer;
        float _float;
    } _unVal;
    u32 _pad2;
};

struct SQVMStub
{
    u8 pad_00[0x54];
    int _stackbase;          // +0x54
    SQObject16* _stack;      // +0x58
    void* _sharedstate;      // +0x60
    u8 pad_68[0x10];
    int _top;                // +0x78
};

struct SQSharedStateStub
{
    u8 pad_0000[0x4428];
    void* _lasterror;        // +0x4428
    u8 pad_4430[8];
    int _hasError;           // +0x4438
};

class IClientFeatureFlags
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual bool QueryFlagB0(int idx) = 0; // +0xb0
    virtual bool QueryFlagB8(int idx) = 0; // +0xb8
    virtual bool QueryFlagC0(int idx) = 0; // +0xc0
    virtual bool QueryFlagC8(int idx) = 0; // +0xc8
    virtual bool QueryFlagD0(int idx) = 0; // +0xd0
};

struct CGameSystemPerFrameStub
{
    void* vtbl;
};

struct CRuiButtonStub
{
    void* vtbl;
    u8 pad_008[0x6c8];
    int m_nRuiHandle;       // +0x6d0
    int m_nRuiState;        // +0x6d4
    u64 m_pRuiData;         // +0x6d8
    u8 pad_6e0[0x70];
    u8 m_bRuiDirty;         // +0x750
};

extern "C" {
extern void* g_pIGameSystemVtblA;
extern void* g_pIGameSystemVtblB;
extern void GameSystem_Unregister(CGameSystemPerFrameStub* self);
extern void operator_delete_Sized_Client(void* pMem, u64 size);

extern void* g_pRuiButtonVtbl;
extern void* g_pRuiPanelVtbl;
extern void Rui_Destroy(int handle);
extern void RuiButton_BaseDtor(void* self);
extern void RuiPanel_BaseDtor(void* self);

extern int g_nNumTeams;
extern C_TeamEnt** g_ppTeams;
extern u8 g_bTeamOverrideEnabled[4];
extern int g_nTeamOverrideValues[4][6]; // stride 0x18 (24 bytes)

extern IClientFeatureFlags* g_pClientFeatureFlags;
extern void DevWarning_Client(const char* fmt, int arg1, int arg2);
extern void DevWarning_Client1(const char* fmt, int arg1);
extern void sq_pushbool_Client(SQVMStub* vm, u32 b);
extern void sq_throwerror_Client(void* pErr, SQVMStub* vm);
}

static inline void* GameSys_DeletingDtorImpl(CGameSystemPerFrameStub* self, int flags, u64 size)
{
    self->vtbl = &g_pIGameSystemVtblA;
    GameSystem_Unregister(self);
    self->vtbl = &g_pIGameSystemVtblB;
    GameSystem_Unregister(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, size);
    }
    return self;
}

// @decomp va=0x1405c6b60 symbol=IGameSystemPerFrame_Client_DeletingDtor status=cleaned name=IGameSystemPerFrame_Client::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* IGameSystemPerFrame_Client_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 8);
}

// @decomp va=0x1406be830 symbol=CRopeInitializer_DeletingDtor status=cleaned name=CRopeInitializer::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRopeInitializer_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x18);
}

// @decomp va=0x140782320 symbol=CVScriptGameSystem_DeletingDtor status=cleaned name=CVScriptGameSystem::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CVScriptGameSystem_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x20);
}

// @decomp va=0x1408395e0 symbol=C_GameTimescale_DeletingDtor status=cleaned name=C_GameTimescale::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameTimescale_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x38);
}

// @decomp va=0x14092ec30 symbol=GridButton_DeletingDtor status=cleaned name=GridButton::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* GridButton_DeletingDtor(CRuiButtonStub* self, int flags)
{
    self->vtbl = &g_pRuiButtonVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiButton_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x780);
    }
    return self;
}

struct CRuiPanelStub
{
    void* vtbl;
    u8 pad_008[0x278];
    int m_nRuiHandle;       // +0x280
    int m_nRuiState;        // +0x284
    u64 m_pRuiData;         // +0x288
    u8 pad_290[0x70];
    u8 m_bRuiDirty;         // +0x300
};

// @decomp va=0x140938a80 symbol=RuiPanel_DeletingDtor status=cleaned name=RuiPanel::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* RuiPanel_DeletingDtor(CRuiPanelStub* self, int flags)
{
    self->vtbl = &g_pRuiPanelVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiPanel_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x310);
    }
    return self;
}

// @decomp va=0x140938d00 symbol=RuiButton_DeletingDtor status=cleaned name=RuiButton::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* RuiButton_DeletingDtor(CRuiButtonStub* self, int flags)
{
    self->vtbl = &g_pRuiButtonVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiButton_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x770);
    }
    return self;
}

template <int kStatIdx>
static inline int GetTeamStatByIndex(int teamIndex)
{
    int nTeams = g_nNumTeams;
    if (teamIndex < 0 || teamIndex >= nTeams)
    {
        DevWarning_Client1("Invalid team index: %d", teamIndex);
        return 0;
    }
    C_TeamEnt* pTeam = nullptr;
    for (int i = 0; i < nTeams; ++i)
    {
        if (g_ppTeams[i]->m_nTeamIdx == teamIndex)
        {
            pTeam = g_ppTeams[i];
            break;
        }
    }
    s64 idx = pTeam->m_nTeamIdx;
    if (static_cast<u32>(idx) <= 3 && g_bTeamOverrideEnabled[idx])
    {
        return g_nTeamOverrideValues[idx][kStatIdx];
    }
    return pTeam->m_nStat[kStatIdx];
}

template <int kSlot>
static inline int SqQueryFlagByIdx(SQVMStub* vm)
{
    SQObject16* pObj = &vm->_stack[1];
    int idx = (pObj->_type == 0x5000002) ? pObj->_unVal._integer : static_cast<int>(pObj->_unVal._float);
    bool bVal;
    if (static_cast<u32>(idx) > 9)
    {
        DevWarning_Client("Bink channel %i invalid. ID must be in the range 0 - %u\n", idx, 9);
        bVal = false;
    }
    else
    {
        switch (kSlot)
        {
        case 0: bVal = g_pClientFeatureFlags->QueryFlagC8(idx); break;
        case 1: bVal = g_pClientFeatureFlags->QueryFlagC0(idx); break;
        case 2: bVal = g_pClientFeatureFlags->QueryFlagD0(idx); break;
        case 3: bVal = g_pClientFeatureFlags->QueryFlagB8(idx); break;
        default: bVal = g_pClientFeatureFlags->QueryFlagB0(idx); break;
        }
    }
    sq_pushbool_Client(vm, bVal);
    SQSharedStateStub* ss = reinterpret_cast<SQSharedStateStub*>(vm->_sharedstate);
    if (ss->_hasError == 0)
    {
        return 1;
    }
    sq_throwerror_Client(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407ae710 symbol=SqQueryFlagC8 status=cleaned name=SqQueryFlagC8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagC8(SQVMStub* vm) { return SqQueryFlagByIdx<0>(vm); }

// @decomp va=0x1407ae7a0 symbol=SqQueryFlagC0 status=cleaned name=SqQueryFlagC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagC0(SQVMStub* vm) { return SqQueryFlagByIdx<1>(vm); }

// @decomp va=0x1407ae830 symbol=SqQueryFlagD0 status=cleaned name=SqQueryFlagD0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagD0(SQVMStub* vm) { return SqQueryFlagByIdx<2>(vm); }

// @decomp va=0x1407ae8c0 symbol=SqQueryFlagB8 status=cleaned name=SqQueryFlagB8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagB8(SQVMStub* vm) { return SqQueryFlagByIdx<3>(vm); }

// @decomp va=0x1407ae950 symbol=SqQueryFlagB0 status=cleaned name=SqQueryFlagB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagB0(SQVMStub* vm) { return SqQueryFlagByIdx<4>(vm); }

struct DefaultElem72
{
    int a;
    int b;
    u8 pad[0x48 - 8];
    DefaultElem72() { a = -1; b = 0x1ffff; }
};

struct DefaultElem32
{
    int a, b, c, d;
    u8 pad[0x20 - 16];
    DefaultElem32() { a = -1; b = -1; c = -1; d = -1; }
};

template <int kId>
static inline UtlElem72* GetUtlElem72(UtlListStub<UtlElem72>* self, u16 idx)
{
    static DefaultElem72 s_invalid;
    if (idx == 0xFFFF)
        return reinterpret_cast<UtlElem72*>(&s_invalid);
    return &self->m_pMemory[idx];
}

template <int kId>
static inline UtlElem32* GetUtlElem32(UtlListStub<UtlElem32>* self, int idx)
{
    static DefaultElem32 s_invalid;
    if (idx == -1)
        return reinterpret_cast<UtlElem32*>(&s_invalid);
    return &self->m_pMemory[idx];
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlMemory destructors and object factories
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UD1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD1
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD1()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    __forceinline ~UtlMem_UD1()
    {
        Purge();
    }
};

template <typename T>
struct UtlVec_UD1
{
    UtlMem_UD1<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }

    __forceinline ~UtlVec_UD1()
    {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct Obj70B_UD1
{
    u8             pad_00[0x28];
    UtlVec_UD1<u8> m_Vec0; // +0x28
    UtlVec_UD1<u8> m_Vec1; // +0x48
    UtlVec_UD1<u8> m_Vec2; // +0x68
    UtlVec_UD1<u8> m_Vec3; // +0x88
    UtlVec_UD1<u8> m_Vec4; // +0xa8
};

struct Inner5DB_UD1
{
    u8             pad_00[0x40];
    UtlVec_UD1<u8> m_Vec; // +0x40
    u8             pad_60[0x08];
};

struct Obj5DB_UD1
{
    u8                       pad_00[0x20];
    UtlVec_UD1<Inner5DB_UD1> m_Vec0; // +0x20
    UtlVec_UD1<Inner5DB_UD1> m_Vec1; // +0x40
};

static_assert(sizeof(Inner5DB_UD1) == 0x68, "Inner5DB");

struct Obj716_UD1
{
    void*          vtbl;     // +0x00
    u8             pad_08[0xe0];
    UtlVec_UD1<u8> m_Vec0;   // +0xe8
    u8             pad_108[0x378];
    UtlVec_UD1<u8> m_Vec1;   // +0x480
};

struct Obj6BD_UD1
{
    void*          vtbl;   // +0x00
    u8             pad_08[0x08];
    UtlVec_UD1<u8> m_Vec;  // +0x10
};

struct Child6BE_UD1;
struct Child6BEVtbl_UD1
{
    u8   pad_00[0x68];
    void (*Release)(Child6BE_UD1* pThis); // +0x68
};
struct Child6BE_UD1
{
    Child6BEVtbl_UD1* vtbl;
};

struct Obj6BE_UD1
{
    void*          vtbl;     // +0x00
    UtlVec_UD1<u8> m_Vec;    // +0x08
    Child6BE_UD1*  m_pChild; // +0x28
};

struct RegObj6CF_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj6CF_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
    u64            m_u28;   // +0x28
    u64            m_u30;   // +0x30
    u64            m_u38;   // +0x38
    u64            m_u40;   // +0x40
    u64            m_u48;   // +0x48
    u32            m_d50;   // +0x50
    u64            m_u54;   // +0x54
    u64            m_u5C;   // +0x5c
};

struct RegObj6D6_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj6D6_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
    u64            m_u28;   // +0x28
    u32            m_d30;   // +0x30
    u32            pad_34;
};

struct RegObj625_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj625_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
};

struct Slot74E_UD1
{
    void* m_pNext; // +0x00
    u8    pad_08[0x10];
    void* m_pBuf;  // +0x18
    u8    pad_20[0x10];
};

static_assert(sizeof(Slot74E_UD1) == 0x30, "Slot74E");

struct MsgPanel74EFull_UD1;
struct MsgPanel74EVtbl_UD1
{
    u8   pad_00[0x130];
    void (*SetVisible)(MsgPanel74EFull_UD1* pThis, bool bVis); // +0x130
};
struct MsgPanel74E_UD1
{
    MsgPanel74EVtbl_UD1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UD1          m_Slots[1023]; // +0x280
    u8                   pad_c250_gap[0x30];
    void*                m_pHead;       // +0xc280
    Slot74E_UD1*         m_pFreeList;   // +0xc288
};

struct MsgPanel74EFull_UD1;
struct MsgPanel74EFull_UD1
{
    MsgPanel74EVtbl_UD1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UD1          m_Slots[1023]; // +0x280
    void*                m_pC250;       // +0xc250
    u8                   pad_c258[0x28];
    void*                m_pC280;       // +0xc280
    Slot74E_UD1*         m_pFreeList;   // +0xc288
};

extern "C"
{
    extern void* g_Vtbl_716710_A[];
    extern void* g_Vtbl_716710_B[];
    extern void* g_Vtbl_6BDC10_A[];
    extern void* g_Vtbl_6BDC10_B[];
    extern void* g_Vtbl_6BE8C0_A[];
    extern void* g_Vtbl_6BE8C0_B[];

    extern void* g_pRegHead_6CF;
    extern void* g_Vtbl_6CF_0[];
    extern void* g_Vtbl_6CF_1[];
    extern void  (*g_pInit_6CF)(void* pObj, s32 a, s32 b, bool flag);

    extern void* g_Vtbl_6D6_0[];
    extern void* g_Vtbl_6D6_1[];
    extern void  (*g_pInit_6D6)(void* pObj, s32 a, s32 b, bool flag);

    extern void* g_Vtbl_625_0[];
    extern void* g_Vtbl_625_1[];
    extern void  (*g_pInit_625)(void* pObj, s32 a, s32 b, bool flag);
}

extern "C" {

// @decomp va=0x14070b2e0 symbol=DestroyVec5_70B2E0 status=cleaned name=sub_14070b2e0 subsys=client_entities
void DestroyVec5_70B2E0(Obj70B_UD1* pThis)
{
    pThis->m_Vec4.Destroy();
    pThis->m_Vec3.Destroy();
    pThis->m_Vec2.Destroy();
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
}

// @decomp va=0x140716710 symbol=DestroyVecPair_716710 status=cleaned name=sub_140716710 subsys=client_entities
void DestroyVecPair_716710(Obj716_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_716710_A;
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    pThis->vtbl = g_Vtbl_716710_B;
}

// @decomp va=0x1406bdc10 symbol=DestroyVecObj_6BDC10 status=cleaned name=sub_1406bdc10 subsys=client_entities
void DestroyVecObj_6BDC10(Obj6BD_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_6BDC10_A;
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_6BDC10_B;
}

// @decomp va=0x1406be8c0 symbol=DestroyChildVec_6BE8C0 status=cleaned name=sub_1406be8c0 subsys=client_entities
void DestroyChildVec_6BE8C0(Obj6BE_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_6BE8C0_A;
    pThis->m_Vec.m_Size = 0;
    pThis->m_Vec.m_Memory.Purge();
    if (pThis->m_pChild)
    {
        pThis->m_pChild->vtbl->Release(pThis->m_pChild);
        pThis->m_pChild = nullptr;
    }
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_6BE8C0_B;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlLinkedList destructors
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UD2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD2
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD2()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVec_UD2
{
    UtlMem_UD2<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct Obj6C7_UD2
{
    void*          vtbl;     // +0x00
    u8             pad_08[0x08];
    UtlVec_UD2<u8> m_Vec0;   // +0x10
    UtlVec_UD2<u8> m_Vec1;   // +0x30
    u8             pad_50[0x70];
    UtlVec_UD2<u8> m_Vec2;   // +0xc0
    UtlVec_UD2<u8> m_Vec3;   // +0xe0
};

struct Obj737_UD2
{
    void*          vtbl;   // +0x00
    u8             pad_08[0x10];
    UtlVec_UD2<u8> m_Vec;  // +0x18
};

struct Obj6B3_UD2
{
    void*         vtbl;        // +0x00
    UtlMem_UD2<u8> m_Mem;      // +0x08
    u16           m_Head;      // +0x20
    u16           m_Tail;      // +0x22
    u16           m_FirstFree; // +0x24
    u16           m_ElemCount; // +0x26
    void*         m_pElems;    // +0x28
};

struct LL20_UD2
{
    u8  data[0x10];
    u16 m_Prev; // +0x10
    u16 m_Next; // +0x12
};

struct Obj5D6_UD2
{
    void*               vtbl;        // +0x00
    UtlMem_UD2<LL20_UD2> m_Mem;      // +0x08
    u16                 m_Head;      // +0x20
    u16                 m_Tail;      // +0x22
    u16                 m_FirstFree; // +0x24
    u16                 m_ElemCount; // +0x26
    u16                 m_NumAlloc;  // +0x28
    u16                 m_LastAlloc; // +0x2a
    u32                 pad_2c;
    LL20_UD2*           m_pElems;    // +0x30
    UtlVec_UD2<u8>      m_Vec;       // +0x38
};

extern "C"
{
    extern void* g_Vtbl_6C7_A[];
    extern void* g_Vtbl_6C7_B[];
    extern void* g_Vtbl_6C7_C[];
    extern void* g_Vtbl_737_B[];
    extern void* g_Vtbl_737_C[];
    extern void* g_Vtbl_5D6_A[];
    extern void* g_Vtbl_5D6_B[];
    extern void* g_Vtbl_5D6_C[];

    void BaseDtor_83B410(void* pThis);
    void LL_RemoveAll_6B7A60(void* pList);
}

extern "C" {

// @decomp va=0x1406c7590 symbol=DestroyVec4_6C7590 status=cleaned name=sub_1406c7590 subsys=client_entities
void DestroyVec4_6C7590(Obj6C7_UD2* pThis)
{
    pThis->vtbl = g_Vtbl_6C7_A;
    pThis->m_Vec3.Destroy();
    pThis->m_Vec2.Destroy();
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    pThis->vtbl = g_Vtbl_6C7_B;
    BaseDtor_83B410(pThis);
    pThis->vtbl = g_Vtbl_6C7_C;
    BaseDtor_83B410(pThis);
}

// @decomp va=0x140737570 symbol=DestroyVec1_737570 status=cleaned name=sub_140737570 subsys=client_entities
void DestroyVec1_737570(Obj737_UD2* pThis)
{
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_737_B;
    BaseDtor_83B410(pThis);
    pThis->vtbl = g_Vtbl_737_C;
    BaseDtor_83B410(pThis);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity scalar deleting destructors and list purges
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD3
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD3()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVec_UD3
{
    UtlMem_UD3<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct UtlLL_UD3
{
    UtlMem_UD3<u8> m_Mem;       // +0x00
    u16            m_Head;      // +0x18
    u16            m_Tail;      // +0x1a
    u16            m_FirstFree; // +0x1c
    u16            m_ElemCount; // +0x1e
    u16            m_NumAlloc;  // +0x20
    u16            m_LastAlloc; // +0x22
    u32            pad_24;
    void*          m_pElems;    // +0x28
};

struct Ent6DA_UD3
{
    u8             pad_00[0xac0];
    UtlVec_UD3<u8> m_Vec0; // +0xac0
    UtlVec_UD3<u8> m_Vec1; // +0xae0
};

struct Ent5E1_UD3
{
    u8             pad_00[0xa30];
    UtlVec_UD3<u8> m_Vec; // +0xa30
};

struct PairLL_UD3
{
    UtlMem_UD3<u8> m_Mem0;      // +0x00
    u16            m_Head0;     // +0x18
    u16            m_Tail0;     // +0x1a
    u16            m_Free0;     // +0x1c
    u16            m_Cnt0;      // +0x1e
    s32            m_Alloc0;    // +0x20
    u32            pad_24;
    s32            m_Num0;      // +0x28
    s32            m_Last0;     // +0x2c
    void*          m_pElems0;   // +0x30
    UtlMem_UD3<u8> m_Mem1;      // +0x38
    u16            m_Head1;     // +0x50
    u16            m_Tail1;     // +0x52
    u16            m_Free1;     // +0x54
    u16            m_Cnt1;      // +0x56
    s32            m_Alloc1;    // +0x58
    u32            pad_5c;
    s32            m_Num1;      // +0x60
    s32            m_Last1;     // +0x64
    void*          m_pElems1;   // +0x68
};

struct LeafSys5C7_UD3
{
    void*          vtbl;            // +0x00
    UtlVec_UD3<u8> m_Vec0;          // +0x08
    u8             pad_28[0x08];
    s32            m_nCount;        // +0x30
    u32            pad_34;
    s64            m_Arr[1];        // +0x38
};

struct Obj69B460_UD3
{
    UtlMem_UD3<u8> m_Mem0; // +0x00
    UtlMem_UD3<u8> m_Mem1; // +0x18
    u8             pad_30[0x18];
    UtlMem_UD3<u8> m_Mem2; // +0x48
};

extern "C"
{
    void EntBaseDtor_616890(void* pThis);
    void FreeSized_1B3280(void* pThis, size_t sz);

    void LL_RemoveAll_6B2DF0(void* pList);
    void LL_RemoveAll_6B2E80(void* pList);
    void LL_RemoveAll_6B38B0(void* pList);
    void LL_RemoveAll_6B7A60(void* pList);
    void LL_RemoveAll_6B3790(void* pList);

    extern Obj69B460_UD3 g_ListA_69B0B0;
}

extern "C" {

// @decomp va=0x1406da420 symbol=CTriggerMultipleClientSide_vfunc1_W8 status=cleaned name=C_TriggerMultipleClientSide::vfunc_1 subsys=client_entities
void* CTriggerMultipleClientSide_vfunc1_W8(Ent6DA_UD3* pThis, u32 flags)
{
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_UD3()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xb00);
    }
    return pThis;
}

// @decomp va=0x1405e18c0 symbol=CAmbientGeneric_vfunc1_W8 status=cleaned name=C_AmbientGeneric::vfunc_1 subsys=client_entities
void* CAmbientGeneric_vfunc1_W8(Ent5E1_UD3* pThis, u32 flags)
{
    pThis->m_Vec.Destroy();
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_UD3()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xa80);
    }
    return pThis;
}

// @decomp va=0x1405c6ab0 symbol=PurgePairLL_5C6AB0 status=cleaned name=sub_1405c6ab0 subsys=client_entities
void PurgePairLL_5C6AB0(PairLL_UD3* pThis)
{
    LL_RemoveAll_6B2E80(&pThis->m_Mem1);
    pThis->m_Mem1.Purge();
    LL_RemoveAll_6B2DF0(&pThis->m_Mem0);
    pThis->m_Mem0.Purge();
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client container cleanup and multi-vector destructors
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UD4()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem64_UD4
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD4()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec64_UD4
{
    UtlMem64_UD4 m_Memory; // +0x00
    s32          m_Size;   // +0x18

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct PoolNode_UD4
{
    u8  pad_00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
};

struct Obj5D6_UD4
{
    void*         vtbl;     // +0x00
    PoolNode_UD4* m_pNodes; // +0x08
    s64           m_nAlloc; // +0x10
    s64           m_nGrow;  // +0x18
    u16           m_nHead;  // +0x20
    u16           m_nTail;  // +0x22
    u16           m_nFree;  // +0x24
    u16           m_nCount; // +0x26
    u16           pad_28;
    u16           m_nMax;   // +0x2a
    u8            pad_2c[0x0c];
    UtlVec64_UD4  m_Vec;    // +0x38
};

struct SubVecElem_UD4
{
    UtlVec64_UD4 m_Vec; // +0x00
    u8           pad_1c[0x04];
    u8*          m_pObj; // +0x20
};

struct EntLink_UD4
{
    EntLink_UD4*  m_pNext;  // +0x00
    EntLink_UD4*  m_pPrev;  // +0x08
    u8*           m_pOwner; // +0x10
};

struct Ent642_UD4
{
    void*        vtbl0; // +0x00
    u64          pad08;
    void*        vtbl1; // +0x10
    void*        vtbl2; // +0x18
    void*        vtbl3; // +0x20
    void*        vtbl4; // +0x28
    u8           pad_30[0x800];
    UtlVec64_UD4 m_Vec; // +0x830
    u8           pad_84c[0x1bd];
    u8           m_bActive; // +0xa09
    u8           pad_a0a[0x9e];
    EntLink_UD4  m_Link;    // +0xaa8
};

struct LeafSys_UD4
{
    u8           pad_00[0x08];
    UtlMem64_UD4 m_Mem08;       // +0x08
    s32          m_nCount20;    // +0x20
    u8           pad_24[0x0c];
    u32          m_nBitsCount;  // +0x30
    u32          pad_34;
    u64          m_Bits[1];     // +0x38
};

struct TreeNode6BA_UD4
{
    s32          m_nLeft;  // +0x00
    s32          m_nRight; // +0x04
    u8           pad_08[0x10];
    UtlVec64_UD4 m_Vec;    // +0x18 (size 0x20 -> total 0x38!)
};

struct Tree6BA_UD4
{
    u8               pad_00[0x08];
    TreeNode6BA_UD4* m_pNodes;     // +0x08
    s32              m_nTotal;     // +0x10
    u8               pad_14[0x0c];
    s32              m_nRoot;      // +0x20
    s32              m_nCount;     // +0x24
    s32              m_nFreeHead;  // +0x28
    s32              m_nMaxUsed;   // +0x2c
};

struct Obj5C5_UD4
{
    void*        vtbl0; // +0x00
    u8           pad_08[0x280050];
    void*        vtbl1; // +0x280058
    UtlVec64_UD4 m_Vec; // +0x280060 (size 0x20 -> ends 0x280080)
    u8           pad_280080[0x100010];
    UtlMem64_UD4 m_Mem38; // +0x380090
};

struct Item70A_UD4
{
    u8    pad_00[0x18];
    void* m_pBuf; // +0x18
};

struct Bucket70A_UD4
{
    u8           pad_00[0x4fd8];
    UtlVec64_UD4 m_Vec; // +0x4fd8
};

struct Vec70A_UD4
{
    Bucket70A_UD4** m_pMemory; // +0x00
    s64             m_nAlloc;  // +0x08
    s64             m_nGrow;   // +0x10
    s32             m_Size;    // +0x18
};

struct Node5EB_UD4;
struct Node5EBVtbl_UD4
{
    u8   pad_00[0x160];
    void (*Unregister)(Node5EB_UD4* pThis, void* pArg); // +0x160
};
struct Node5EB_UD4
{
    Node5EBVtbl_UD4* vtbl;
};

struct Obj5EB_UD4
{
    u8           pad_00[0x18];
    UtlVec64_UD4 m_Vec;   // +0x18 (size 0x20 -> ends 0x38)
    u8           pad_38[0x820];
    void*        m_p858;  // +0x858
    u8           pad_860[0x10];
    Node5EB_UD4* m_pNode; // +0x870
    u8           pad_878[0x14];
    s32          m_n88C;  // +0x88c
};

struct HashTbl69B_UD4
{
    UtlMem64_UD4 m_MemA;    // +0x00
    UtlMem64_UD4 m_MemB;    // +0x18
    u8           pad_30[0x18];
    void*        m_pExtra;  // +0x48
};

struct GlobalVecPtr_UD4
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    s32    m_Size;    // +0x18
};

extern "C"
{
    extern void* g_Vt_5D6_0[];
    extern void* g_Vt_5D6_1[];
    extern void* g_Vt_5D6_2[];
    void BaseDtor_83B410(void* pThis);

    void TreeDtor_6B2DF0(void* p);
    void TreeDtor_6B2E80(void* p);

    s32* GetNode_6BA860(Tree6BA_UD4* pTree, s32 idx);

    extern void* g_Vt_642_0[];
    extern void* g_Vt_642_1[];
    extern void* g_Vt_642_2[];
    extern void* g_Vt_642_3[];
    extern void* g_Vt_642_4[];
    void EntPreDtor_6437E0(void* pThis);
    bool CheckFlag_B18CA0(void* pObj);
    void EntBaseDtor_616890(void* pThis);

    extern void* g_Vt_5C5_0[];
    extern void* g_Vt_5C5_1[];
    void SubCleanup_5C5B40(void* pThis);
    void VecCleanup_6B3190(void* p);
    void BaseDtor_801CE0(void* pThis);

    void FreeSized_117FCF0(void* p, size_t sz);

    void Unreg_33F180(s32 id, void* pArg);

    void HashCleanupA_6B3790(void* p);
    void HashCleanupB_6B7A60(void* p);
    extern HashTbl69B_UD4 g_HashTbl_69B;

    extern void* g_Vt_6F0[];
    extern GlobalVecPtr_UD4 g_HudListA_6F0;
    extern GlobalVecPtr_UD4 g_HudListB_6F0;
    extern u8 g_TypeA_6F0[];
    extern u8 g_TypeB_6F0[];
    void* DynamicCast_119FA5C(void* p, s32 vfdelta, void* pSrc, void* pDst, s32 isRef);
}

extern "C" {

// @decomp va=0x1405c5a00 symbol=DestroyObj_5C5A00 status=cleaned name=sub_1405c5a00 subsys=client_entities
void DestroyObj_5C5A00(Obj5C5_UD4* pThis)
{
    pThis->vtbl0 = g_Vt_5C5_0;
    pThis->vtbl1 = g_Vt_5C5_1;
    SubCleanup_5C5B40(pThis);
    VecCleanup_6B3190(&pThis->m_Mem38);
    pThis->m_Mem38.Purge();
    pThis->m_Vec.Destroy();
    BaseDtor_801CE0(pThis);
}

// @decomp va=0x14069b0b0 symbol=DestroyGlobalHash_69B0B0 status=cleaned name=sub_14069b0b0 subsys=client_entities
void DestroyGlobalHash_69B0B0()
{
    HashCleanupA_6B3790(&g_HashTbl_69B.m_MemA);
    if (g_HashTbl_69B.m_pExtra)
        GetMemAlloc_UD4()->Free(g_HashTbl_69B.m_pExtra);
    HashCleanupB_6B7A60(&g_HashTbl_69B.m_MemB);
    g_HashTbl_69B.m_MemB.Purge();
    g_HashTbl_69B.m_MemA.Purge();
}

// @decomp va=0x1405ebe90 symbol=DestroyObj_5EBE90 status=cleaned name=sub_1405ebe90 subsys=client_entities
void* DestroyObj_5EBE90(Obj5EB_UD4* pThis)
{
    Unreg_33F180(pThis->m_n88C, pThis->m_p858);
    pThis->m_p858 = nullptr;
    if (pThis->m_pNode)
        pThis->m_pNode->vtbl->Unregister(pThis->m_pNode, pThis);
    pThis->m_Vec.Destroy();
    FreeSized_117FCF0(pThis, 0x890);
    return pThis;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlRBTree Grow and AddToTail templates
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UGA1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_UGA1
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA1()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA1()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_UGA1
{
    UtlMem64_UGA1<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_UGA1 { u64 q0, q1, q2; };

extern "C"
{
    extern UtlVec64_UGA1<8> g_VecPtr_698AE0;
}

extern "C" {

// @decomp va=0x1406987a0 symbol=UtlVec12_AddToTail_6987A0 status=cleaned name=sub_1406987a0 subsys=client_entities
s32 UtlVec12_AddToTail_6987A0(UtlVec64_UGA1<12>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<s32*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 12) = -1;
    return elem;
}

// @decomp va=0x14070d0c0 symbol=UtlVec410_Grow_70D0C0 status=cleaned name=sub_14070d0c0 subsys=client_entities
void UtlVec410_Grow_70D0C0(UtlVec64_UGA1<0x410>* pVec, s32 num)
{
    s32 elem = pVec->m_Size;
    s64 need = static_cast<s64>(elem + num) - pVec->m_Memory.m_nAllocationCount;
    if (need > 0)
        pVec->m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
    pVec->m_Size += num;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector<T> growth and insertion instantiations
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UGA2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_UGA2
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA2()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA2()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_UGA2
{
    UtlMem64_UGA2<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_UGA2 { u64 q[3]; };
struct Elem34_UGA2 { u32 d[13]; };
struct Elem40_UGA2 { u64 q[8]; };
struct Elem6C_UGA2 { u8 data[0x6c]; };
struct Elem188_UGA2 { u8 data[0x188]; };

struct Elem68_UGA2
{
    u64 q00;
    u64 q08;
    u64 q10;
    u64 q18;
    u64 q20;
    u16 w28;
    u16 pad_2a[3];
    u64 q30;
    u32 d38;
    u32 d3c;
    u64 q40;
    u64 q48;
    u64 q50;
    u32 d58;
    u32 pad_5c;
};

static_assert(sizeof(Elem24_UGA2) == 0x18, "Elem24");
static_assert(sizeof(Elem34_UGA2) == 0x34, "Elem34");
static_assert(sizeof(Elem40_UGA2) == 0x40, "Elem40");

extern "C" {

// @decomp va=0x1406988d0 symbol=UtlVec24_AddToTail_6988D0 status=cleaned name=sub_1406988d0 subsys=client_entities
s32 UtlVec24_AddToTail_6988D0(UtlVec64_UGA2<0x18>* pVec, const Elem24_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    Elem24_UGA2* pDst = reinterpret_cast<Elem24_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x18);
    *pDst = *pSrc;
    return elem;
}

// @decomp va=0x14070a2a0 symbol=UtlVec34_AddToTail_70A2A0 status=cleaned name=sub_14070a2a0 subsys=client_entities
s32 UtlVec34_AddToTail_70A2A0(UtlVec64_UGA2<0x34>* pVec, const Elem34_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<Elem34_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x34) = *pSrc;
    return elem;
}

// @decomp va=0x14070a130 symbol=UtlVec6C_AddToTail_70A130 status=cleaned name=sub_14070a130 subsys=client_entities
s32 UtlVec6C_AddToTail_70A130(UtlVec64_UGA2<0x6c>* pVec, const Elem6C_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<Elem6C_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x6c) = *pSrc;
    return elem;
}

// @decomp va=0x1406b2f10 symbol=UtlVec188_AddToTail_6B2F10 status=cleaned name=sub_1406b2f10 subsys=client_entities
void UtlVec188_AddToTail_6B2F10(UtlVec64_UGA2<0x188>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client memory alloc/free, CUtlMemory purge, and beam init ops
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_UM1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMemPurge_UM1
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UM1()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct Entry188_UM1
{
    char                    m_szName[0x130]; // +0x00
    UtlMemPurge_UM1<1>      m_Mem;           // +0x130
    u64                     m_u148;          // +0x148
    u64                     m_u150;          // +0x150
    u8                      m_b158;          // +0x158
    u8                      pad_159[0x07];
    u64                     m_u160;          // +0x160
    u64                     m_u168;          // +0x168
    u8                      pad_170[0x18];
};

struct Vec188_UM1
{
    Entry188_UM1* m_pMemory;
    s64           m_nAlloc;
    s64           m_nGrow;
    s32           m_Size;
};

struct NestedFree_UM1
{
    u8    pad_00[0x2ee8];
    void* m_p2EE8; // +0x2ee8
    u8    pad_2ef0[0x10];
    void* m_p2F00; // +0x2f00
};

struct Owner622_UM1
{
    u8              pad_00[0x8a0];
    u8              m_bOwned; // +0x8a0
    u8              pad_8a1[0x07];
    NestedFree_UM1* m_pData;  // +0x8a8
};

struct Obj5EC_UM1
{
    u8                 pad_00[0x28];
    UtlMemPurge_UM1<8> m_Mem;  // +0x28
    s32                m_Size; // +0x40
    u8                 pad_44[0x06];
    u16                m_w4A;  // +0x4a
    u8                 pad_4c[0x04];
    void*              m_p50;  // +0x50
};

struct Obj633_UM1
{
    void*              vtbl;   // +0x00
    u8                 pad_08[0x20];
    UtlMemPurge_UM1<8> m_Mem;  // +0x28
    s32                m_Size; // +0x40
};

struct Obj646_UM1
{
    u8                 pad_00[0x100];
    u8                 m_Mutex[0x30]; // +0x100
    UtlMemPurge_UM1<1> m_Mem;         // +0x130
};

struct Obj755_UM1
{
    void* vtbl;  // +0x00
    u64   m_u08; // +0x08
    u64   m_u10; // +0x10
    u64   m_u18; // +0x18
    u64   m_u20; // +0x20
    u16   m_w28; // +0x28
    u32   m_d2A; // +0x2a (packed u16)
    u16   m_w2E; // +0x2e
    u64   m_u30; // +0x30
};

#pragma pack(push, 2)
struct Obj755Packed_UM1
{
    void* vtbl;  // +0x00
    u64   m_u08; // +0x08
    u64   m_u10; // +0x10
    u64   m_u18; // +0x18
    u64   m_u20; // +0x20
    s16   m_w28; // +0x28
    u32   m_d2A; // +0x2a
    s16   m_w2E; // +0x2e
    u64   m_u30; // +0x30
};
#pragma pack(pop)

struct Obj6B2_UM1
{
    u8   pad_00[0x04];
    s32  m_Inline; // +0x04
    s32* m_pData;  // +0x08
};

struct BeamMgr_UM1;
struct BeamMgrVtbl_UM1
{
    u8   pad_00[0x10];
    void (*InitPool)(BeamMgr_UM1* pThis); // +0x10
};
struct BeamMgr_UM1
{
    BeamMgrVtbl_UM1* vtbl;
    u8               pad_08[0x18];
    void*            m_pPool;   // +0x20
    u8               pad_28[0x10];
    s32              m_nMax;    // +0x38
};

struct IConVarSys_UM1;
struct IConVarSysVtbl_UM1
{
    u8  pad_00[0x40];
    s32 (*FindParm)(IConVarSys_UM1* pThis, const char* pszName, s32 defVal); // +0x40
};
struct IConVarSys_UM1
{
    IConVarSysVtbl_UM1* vtbl;
};

struct RegObj6CF_UM1
{
    void*          vtbl0; // +0x00
    s32            m_n08; // +0x08
    s32            pad_0c;
    void*          vtbl1; // +0x10
    RegObj6CF_UM1* m_pNext; // +0x18
    u64            m_u20; // +0x20
    u64            m_u28; // +0x28
    u64            m_u30; // +0x30
    u64            m_u38; // +0x38
    u64            m_u40; // +0x40
    u64            m_u48; // +0x48
    u32            m_d50; // +0x50
    u64            m_u54; // +0x54
    u64            m_u5C; // +0x5c
};

struct Slot74E_UM1
{
    u8    pad_00[0x18];
    void* m_pText; // +0x18
    u8    pad_20[0x10];
};

struct MsgPanel74E_UM1;
struct MsgPanel74EVtbl_UM1
{
    u8   pad_00[0x130];
    void (*SetVisible)(MsgPanel74E_UM1* pThis, bool bVis); // +0x130
};
struct MsgPanel74E_UM1
{
    MsgPanel74EVtbl_UM1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UM1          m_Slots[1023]; // +0x280
    u8                   pad_c250_gap[0x20];
};

extern "C"
{
    extern Vec188_UM1      g_Entries_645320;
    extern void*           g_Vtbl_633970[];
    extern void*           g_Vtbl_7556E0[];
    extern void            (*g_pDestroy_646410)(void* pMutex);
    extern u8              g_bCmdLine_769EF0;
    extern IConVarSys_UM1  g_CmdLine_769EF0;
    extern const char      g_szMaxBeams_769EF0[];
}

extern "C" {

// @decomp va=0x140622000 symbol=FreeNestedData_622000 status=cleaned name=sub_140622000 subsys=client_entities
void FreeNestedData_622000(Owner622_UM1* pThis)
{
    if (!pThis->m_bOwned)
        return;
    GetMemAlloc_UM1()->Free(pThis->m_pData->m_p2F00);
    pThis->m_pData->m_p2F00 = nullptr;
    GetMemAlloc_UM1()->Free(pThis->m_pData->m_p2EE8);
    GetMemAlloc_UM1()->Free(pThis->m_pData);
    pThis->m_bOwned = 0;
    pThis->m_pData = nullptr;
}

// @decomp va=0x1405ec050 symbol=ResetObj_5EC050 status=cleaned name=sub_1405ec050 subsys=client_entities
void ResetObj_5EC050(Obj5EC_UM1* pThis)
{
    if (pThis->m_w4A > 1)
        GetMemAlloc_UM1()->Free(pThis->m_p50);
    pThis->m_p50 = nullptr;
    pThis->m_Size = 0;
    pThis->m_Mem.Purge();
    pThis->m_Mem.Purge();
}

// @decomp va=0x140633970 symbol=DestroyObj_633970 status=cleaned name=sub_140633970 subsys=client_entities
extern "C" void BaseDtor_633970(void* pThis);
void DestroyObj_633970(Obj633_UM1* pThis)
{
    pThis->vtbl = g_Vtbl_633970;
    pThis->m_Size = 0;
    pThis->m_Mem.Purge();
    pThis->m_Mem.Purge();
    pThis->vtbl = g_Vtbl_7556E0;
    BaseDtor_633970(pThis);
}

// @decomp va=0x140646410 symbol=DestroyObj_646410 status=cleaned name=sub_140646410 subsys=client_entities
void DestroyObj_646410(Obj646_UM1* pThis)
{
    pThis->m_Mem.Purge();
    g_pDestroy_646410(pThis->m_Mutex);
}

// @decomp va=0x1406b2d20 symbol=AllocSmallBuf_6B2D20 status=cleaned name=sub_1406b2d20 subsys=client_entities
void AllocSmallBuf_6B2D20(Obj6B2_UM1* pThis, s32 nCount)
{
    if (nCount == 0)
        return;
    if (nCount == 1)
    {
        pThis->m_pData = &pThis->m_Inline;
        return;
    }
    pThis->m_pData = static_cast<s32*>(GetMemAlloc_UM1()->Alloc(static_cast<size_t>(nCount) * sizeof(s32)));
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client templated helpers: prediction field describers,
// entity data instantiators, string-pair setters, and script dispatchers
// ---------------------------------------------------------------------------

// ---- C_EntityDataInstantiator::vfunc_3 ----

struct EntityDataEntry
{
    void* key;  // +0x00
    void* data; // +0x08
};

struct EntityDataBucket
{
    EntityDataEntry* entries; // +0x00
    u8 pad_08[0x10];
    int count;                // +0x18
    int pad_1c;
};

struct EntityDataMap
{
    EntityDataBucket* buckets; // +0x00
};

struct EntityDataInstantiator
{
    u8 pad_00[0x08];
    EntityDataMap map; // +0x08
};

extern "C" int EntityDataMap_Find(EntityDataMap* pMap, EntityDataEntry* pKey);
extern "C" void EntityData_Free(void* pData, u64 size);

template<u64 DataSize>
static __forceinline void EntityDataInstantiator_Remove(EntityDataInstantiator* self, void* pEnt)
{
    EntityDataEntry key;
    key.key = pEnt;
    key.data = nullptr;
    int handle = EntityDataMap_Find(&self->map, &key);
    if (handle != -1)
    {
        u32 bucketIdx = (u32)handle >> 16;
        EntityData_Free(self->map.buckets[bucketIdx].entries[(u16)handle].data, DataSize);

        EntityDataBucket* pBucket = &self->map.buckets[bucketIdx];
        int count = pBucket->count;
        if ((u16)handle < count && count > 0)
        {
            if ((u16)handle != count - 1)
                pBucket->entries[(u16)handle] = pBucket->entries[count - 1];
            --pBucket->count;
        }
    }
}




// ---- CPredictionCopy::DescribeField<T> ----

extern "C" void PredictionCopy_ReportError(void* self, void* pField, const char* pFieldName, const char* fmt, ...);
extern "C" void PredictionCopy_ReportDiff(void* self, void* pField, const char* pFieldName, int diffType, const char* fmt, ...);

// @decomp va=0x140907c00 symbol=CPredictionCopy_DescribeField_Short status=cleaned name=CPredictionCopy::DescribeField<short> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Short(void* self, void* pField, const char* pFieldName, int diffType, const s16* pOut, const s16* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "short differs (net %i pred %i) diff(%i)\n", (int)*pIn, (int)*pOut, (int)*pOut - (int)*pIn);
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "short (%i)\n", (int)*pOut);
}

// @decomp va=0x140907e70 symbol=CPredictionCopy_DescribeField_Bool status=cleaned name=CPredictionCopy::DescribeField<bool> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Bool(void* self, void* pField, const char* pFieldName, int diffType, const u8* pOut, const u8* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "bool differs (net %s pred %s)\n", *pIn ? "true" : "false", *pOut ? "true" : "false");
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "bool (%s)\n", *pOut ? "true" : "false");
}

// @decomp va=0x140907f30 symbol=CPredictionCopy_DescribeField_Float status=cleaned name=CPredictionCopy::DescribeField<float> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Float(void* self, void* pField, const char* pFieldName, int diffType, const float* pOut, const float* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "float differs (net %f pred %f) diff(%f)\n", (double)*pIn, (double)*pOut, (double)(*pOut - *pIn));
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "float (%f)\n", (double)*pOut);
}

// @decomp va=0x1409085d0 symbol=CPredictionCopy_DescribeField_UChar status=cleaned name=CPredictionCopy::DescribeField<unsigned char> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_UChar(void* self, void* pField, const char* pFieldName, int diffType, const u8* pOut, const u8* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "byte differs (net %d pred %d)\n", (int)*pIn, (int)*pOut);
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "byte (%d)\n", (int)*pOut);
}

// ---- String pair setters (0x14047fa30) ----

extern "C" void Client_UtlStr_Set(void* pDst, const char* pStr, size_t nLen);

static __forceinline size_t ClientStrLenPlus1(const char* pStr)
{
    return pStr ? strlen(pStr) + 1 : 0;
}




// ---- Squirrel CallScriptFunction wrappers (0x141055bf0) ----

#pragma pack(push, 4)
struct ScriptArg
{
    union
    {
        u64 u64Val;
        s32 i32Val;
        float vec[3];
        const char* strVal;
        void* ptrVal;
    };
    u32 type; // +0x0c
};
#pragma pack(pop)

extern "C" void Client_CallScriptFn(void* pVM, void* pFunc, ScriptArg* args, int nArgs, void* pRet, void* pThis);
