// Exact template clones in client_entities (0x140680000..0x140780000).
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <string.h>
#include <intrin.h>

namespace ClientContainerClones
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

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
extern "C" void ApplyNamed_1406AEE40(void*, void*, float, float, const char*);

} // namespace ClientContainerClones
using namespace ClientContainerClones;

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
    ApplyNamed_1406AEE40(receiver, entity, first, second, name);
    return ScriptBinding::Finish(vm, 0);
}
