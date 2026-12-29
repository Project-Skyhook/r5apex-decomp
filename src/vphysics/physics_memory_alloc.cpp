// Physics memory allocators, linked lists, freelists, and container growth helpers.

#include "tier0/platform.h"
#include <string.h>

// Side A vphysics: linked-list node allocation and cvar pointer list append helpers


struct IMemAlloc_W11P2
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_W11P2* g_pMemAlloc;
extern "C" IMemAlloc_W11P2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_W11P2* GetAlloc_W11P2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct LinkedIter_W11P2
{
    u16 index;
    LinkedIter_W11P2(u16 i) : index(i) {}
};

struct LinkedElem10_W11P2
{
    u16 m_Data[3];
    u16 m_Previous;
    u16 m_Next;
};
static_assert(sizeof(LinkedElem10_W11P2) == 10, "elem10");

struct LinkedList10_W11P2
{
    LinkedElem10_W11P2* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedIter_W11P2 m_LastAlloc;
    u8 pad_24[4];
    LinkedElem10_W11P2* m_pElements;

    FORCEINLINE bool valid(const LinkedIter_W11P2& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedIter_W11P2 next(const LinkedIter_W11P2& i) const { u16 idx = i.index + 1; return valid(idx) ? LinkedIter_W11P2(idx) : LinkedIter_W11P2(0xffff); }
    FORCEINLINE LinkedIter_W11P2 first() const { return valid(0) ? LinkedIter_W11P2(0) : LinkedIter_W11P2(0xffff); }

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
                nNewAlloc = (31 + sizeof(LinkedElem10_W11P2)) / sizeof(LinkedElem10_W11P2);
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
            m_pMemory = (LinkedElem10_W11P2*)GetAlloc_W11P2()->Realloc(m_pMemory, (size_t)m_nAllocationCount * sizeof(LinkedElem10_W11P2));
        else
        {
            size_t bytes = (size_t)nNewAlloc * sizeof(LinkedElem10_W11P2);
            m_pMemory = (LinkedElem10_W11P2*)GetAlloc_W11P2()->Alloc(bytes);
        }
    }
};

extern "C" int g_overflow_W11P2;
extern "C" int g_invalid_W11P2;

// @decomp va=0x14058ed40 symbol=LinkedList10_AllocNode_58ed40 status=cleaned name=sub_14058ed40 subsys=physics
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_58ed40(LinkedList10_W11P2* __restrict self)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedIter_W11P2 candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            self->Grow();
            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (g_overflow_W11P2 < 10)
                    ++g_overflow_W11P2;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (g_invalid_W11P2 < 10)
                ++g_invalid_W11P2;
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

// ---------------------------------------------------------------------------

// Side A vphysics: RB-tree lookup and surface font position query


namespace PhysTreeFindW11
{
    struct Node
    {
        u16 left, right, parent, color;
        int item;
        u32 pad[2];
    };
    struct Tree
    {
        bool (*less)(const int&, const int&);
        Node* nodes;
        u8 capacity;
        u8 pad[15];
        u16 root;
    };
    extern "C" Node* TreeLinks_14054c540(Tree*, u16);
}

// @decomp va=0x140549e60 symbol=PhysTree_Find_140549e60 status=cleaned name=sub_140549e60 subsys=physics
extern "C" DECOMP_NOINLINE u16 PhysTree_Find_140549e60(PhysTreeFindW11::Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = PhysTreeFindW11::TreeLinks_14054c540(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = PhysTreeFindW11::TreeLinks_14054c540(self, i)->right;
        else
            break;
    }
    return i;
}

struct FontLookupKeyW11
{
    u32 a;
    u32 b;
    u32 c;
};

struct FontHandleEntryW11
{
    u8 pad00[0x0c];
    int m_nX;
    int m_nY;
};

struct CMatSystemSurfaceW11
{
    u8 pad00[0x10298];
    u8 m_FontTable[8];
    FontHandleEntryW11* m_pFontEntries; // +0x102a0
};

extern "C" u16 FontLookup_140549e60(void* pTable, const FontLookupKeyW11* pKey);

// @decomp va=0x140549930 symbol=CMatSystemSurface_GetFontPos_549930 status=cleaned name=CMatSystemSurface::vfunc_171 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetFontPos_549930(CMatSystemSurfaceW11* self, u32 font, int& outX, int& outY)
{
    FontLookupKeyW11 key;
    key.a = font;
    key.b = 0;
    key.c = 0;
    u32 idx = FontLookup_140549e60(self->m_FontTable, &key);
    if (idx == 0xffffu)
    {
        outY = 0;
        outX = 0;
        return;
    }
    FontHandleEntryW11* entry = &self->m_pFontEntries[idx];
    outX = entry->m_nX;
    outY = entry->m_nY;
}

// ---------------------------------------------------------------------------

// Physics small object allocation helper


namespace PhysEasyW12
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

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(g_pMemAlloc);
    }

    extern "C" const char g_vtbl_5b4440[];

    struct BaseObj
    {
        const char* vtbl;
        u64 f08;
    };

    struct Obj28 : BaseObj
    {
        s32 f10;
        u8 pad[0x0C];
        s32 f20;
    };
}

namespace PhysEasyW12 {

// @decomp va=0x1405b4440 symbol=W12_CreateObj28 subsys=physics status=cleaned name=sub_1405b4440
extern "C" DECOMP_NOINLINE Obj28* W12_CreateObj28()
{
    Obj28* p = static_cast<Obj28*>(MemAlloc()->Alloc(0x28));
    if (p)
    {
        p->f08 = 0;
        p->vtbl = g_vtbl_5b4440;
        p->f10 = -1;
        p->f20 = 0;
    }
    else
    {
        p = nullptr;
    }
    return p;
}
} // namespace PhysEasyW12

// ---------------------------------------------------------------------------

// Physics memory allocation and container teardown helpers


namespace PhysAllocContainerImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };


    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(g_pMemAlloc);
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = reinterpret_cast<IMemAlloc*>(g_pMemAlloc);
                    if (!a)
                    {
                        a = reinterpret_cast<IMemAlloc*>(CreateGlobalMemAlloc());
                        g_pMemAlloc = reinterpret_cast<IMemAlloc_W11P2*>(a);
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    struct Node5b8940
    {
        void* f00;
        u64 f08;
        u64 f10;
        u64 f18;
        u64 f20;
        UtlMem<u8> m_mem; // +0x28
        s32 m_size;       // +0x40
    };

    extern "C" void Fn_1406b3190(void* p);
    extern "C" const char g_vtbl_5ae990[];
    extern "C" void Fn_14083b410(void* p);
    struct Obj5ae990
    {
        u8 pad00[8];
        const char* vtbl; // +0x08
        u8 pad10[0x10];
        UtlMem<u8> m_mem; // +0x20
    };

    extern "C" void* g_pWarningCtx_55e0a0;
    extern "C" const char g_szFmt_55e0a0[];
    extern "C" void SpeexWarningInt(void* ctx, const char* fmt, s32 val);
    extern "C" __declspec(noreturn) void QHullExit(s32 code, s32 a, s32 b);
}

namespace PhysAllocContainerImpl {

// @decomp va=0x1405b8940 symbol=PhysAlloc_InitNode status=cleaned name=PhysNode::InitAndPurge subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_InitNode(Node5b8940* __restrict self, void* arg)
{
    self->f00 = arg;
    self->f08 = 0;
    self->f10 = 0;
    self->f18 = 0;
    self->f20 = 0;
    self->m_size = 0;
    self->m_mem.Purge();
}

// @decomp va=0x1405ae990 symbol=PhysAlloc_ObjDtor status=cleaned name=sub_1405ae990 subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_ObjDtor(Obj5ae990* __restrict self)
{
    Fn_1406b3190(&self->m_mem);
    self->m_mem.Purge();
    self->vtbl = g_vtbl_5ae990;
    Fn_14083b410(&self->vtbl);
}

// @decomp va=0x1405a12e0 symbol=PhysAlloc_GrowRawBuffer status=cleaned name=PhysAlloc::GrowRawBuffer subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_GrowRawBuffer(void** ppBuf, u32* pCap, u32 newCap)
{
    if (*pCap < newCap)
    {
        void* old = *ppBuf;
        MemAlloc()->Free(old);
        *ppBuf = MemAlloc()->Alloc(newCap);
        *pCap = newCap;
    }
}

// @decomp va=0x14055e0a0 symbol=QHull_DupPairs status=cleaned name=QHull::DupPairs subsys=physics
extern "C" DECOMP_NOINLINE void* QHull_DupPairs(const void* src, s32 count, s32 stride)
{
    s32 bytes = count * stride * 8;
    void* dst = MemAlloc()->Alloc(bytes);
    if (!dst)
    {
        SpeexWarningInt(g_pWarningCtx_55e0a0, g_szFmt_55e0a0, count);
        QHullExit(4, 0, 0);
    }
    memcpy(dst, src, bytes);
    return dst;
}
} // namespace PhysAllocContainerImpl

// ---------------------------------------------------------------------------

// Physics freelist release, hash table clear, and small pointer vector growth helpers


namespace PhysFreelistHashImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };


    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(g_pMemAlloc);
    }

    extern "C" s32 g_qhullMaxSize_572b40;
    extern "C" s32* g_qhullSizeToIdx_572b40;
    extern "C" void** g_qhullFreeLists_572b40;
    extern "C" s32 g_qhullShortFreeCnt_572b40;
    extern "C" s32 g_qhullLongFreeCnt_572b40;
    extern "C" s32 g_qhullLongAllocBytes_572b40;
    extern "C" s32 g_qhullTraceLevel_572b40;
    extern "C" const char g_szQHullFree_572b40[];
    extern "C" void QHullPrint_14058a1c0(const char* fmt, s32 size, s32 extra);

    struct HashNode
    {
        HashNode* next;
    };
    struct HashTable
    {
        s32 keySize;       // +0x00
        s32 bucketCount;   // +0x04
        u64 pad08;
        HashNode** buckets; // +0x10
    };

    struct SmallPtrVec
    {
        s32 capacity;   // +0x00
        s32 count;      // +0x04
        void** pData;   // +0x08
        u8 inlineBuf[8];
    };
}

namespace PhysFreelistHashImpl {

// @decomp va=0x140572b40 symbol=qh_memfree status=cleaned name=qh_memfree subsys=physics
extern "C" DECOMP_NOINLINE void qh_memfree(void* ptr, s32 insize)
{
    if (!ptr)
        return;

    s64 size = insize;
    if (static_cast<s32>(size) <= g_qhullMaxSize_572b40)
    {
        ++g_qhullShortFreeCnt_572b40;
        s32 idx = g_qhullSizeToIdx_572b40[size];
        void** slot = &g_qhullFreeLists_572b40[idx];
        *reinterpret_cast<void**>(ptr) = *slot;
        *slot = ptr;
    }
    else
    {
        ++g_qhullLongFreeCnt_572b40;
        g_qhullLongAllocBytes_572b40 -= static_cast<s32>(size);
        MemAlloc()->Free(ptr);
        if (g_qhullTraceLevel_572b40 >= 5)
            QHullPrint_14058a1c0(g_szQHullFree_572b40, static_cast<s32>(size), 0);
    }
}

// @decomp va=0x140589950 symbol=IVP_HashTable_Clear status=cleaned name=IVP_HashTable::Clear subsys=physics
extern "C" DECOMP_NOINLINE void IVP_HashTable_Clear(HashTable* self)
{
    for (s32 i = 0; i < self->bucketCount; ++i)
    {
        HashNode* node = self->buckets[i];
        while (node)
        {
            HashNode* next = node->next;
            MemAlloc()->Free(node);
            node = next;
        }
    }
    HashNode** buckets = self->buckets;
    if (buckets)
    {
        MemAlloc()->Free(buckets);
        self->buckets = nullptr;
    }
}

// @decomp va=0x1405897a0 symbol=SmallPtrVec_Grow status=cleaned name=SmallPtrVec::Grow subsys=physics
extern "C" DECOMP_NOINLINE void SmallPtrVec_Grow(SmallPtrVec* self)
{
    u32 allocSize = static_cast<u32>((self->capacity + 1) * 16);
    void** newData = static_cast<void**>(MemAlloc()->Alloc(allocSize));
    self->capacity = self->capacity * 2 + 1;
    for (s32 i = 0; i < self->count; ++i)
        newData[i] = self->pData[i];
    void** old = self->pData;
    if (reinterpret_cast<u8*>(old) != self->inlineBuf && old)
    {
        MemAlloc()->Free(old);
        self->pData = nullptr;
    }
    self->pData = newData;
}
} // namespace PhysFreelistHashImpl

// ---------------------------------------------------------------------------

// Physics global shifted table reset helper


namespace PhysShiftedTableImpl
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


    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(g_pMemAlloc);
    }

    struct Entry16
    {
        u8 b[16];
        static FORCEINLINE void* operator new[](size_t n) { return MemAlloc()->Alloc(n); }
    };

    extern "C" u8* g_pTableBase_5bd310;  // 0x168160a58
    extern "C" u32 g_nTableBias_5bd310;  // 0x168160a64
    extern "C" u32 g_nTableShift_5bd310; // 0x168160a68
    extern "C" u64 g_nTableMask_5bd310;  // 0x168160a70
}

namespace PhysShiftedTableImpl {

// @decomp va=0x1405bd310 symbol=PhysShiftedTable_Reset status=cleaned name=PhysShiftedTable::Reset subsys=physics
extern "C" DECOMP_NOINLINE u8* PhysShiftedTable_Reset(void* /*self*/, u32 bias, u32 count)
{
    if (g_pTableBase_5bd310)
    {
        u8* raw = g_pTableBase_5bd310 + (static_cast<u64>(g_nTableBias_5bd310) << 4);
        MemAlloc()->Free(raw);
    }
    g_nTableBias_5bd310 = bias;
    g_pTableBase_5bd310 = nullptr;
    g_nTableShift_5bd310 = bias >> 6;
    g_nTableMask_5bd310 = 0;

    if (count)
    {
        g_nTableMask_5bd310 = (~0ULL) << (bias & 0x3F);
        u8* mem = reinterpret_cast<u8*>(new Entry16[count]);
        g_pTableBase_5bd310 = mem - (static_cast<u64>(bias) << 4);
    }
    return g_pTableBase_5bd310;
}
} // namespace PhysShiftedTableImpl

// ---------------------------------------------------------------------------

namespace PhysEasyHelpersImpl
{

extern void* g_Cl0; extern void* g_Cl1; extern void* g_Cl2; extern void* g_Cl3; extern void* g_Cl4;
extern void* g_Cl5; extern void* g_Cl6; extern void* g_Cl7; extern void* g_Cl8; extern void* g_Cl9;

struct ImageFmtInfo
{
    u8 pad0[8];
    u8 blockSizeBytes;  // 0x08
    u8 pad9[6];
    u8 flags;           // 0x0F (bit 0 = compressed)
}; // 0x10 bytes

extern ImageFmtInfo g_ImageFmtTable[];

struct CVTFTexture
{
    u8 pad0[0x10];
    int width;          // 0x10
    int height;         // 0x14
    int depth;          // 0x18
    int format;         // 0x1C
    u8 pad20[0x80];
    u64* resList;       // 0xA0
    u8 padA8[0x10];
    int resCount;       // 0xB8
};

struct ClipRect
{
    int prevX; // 0x00
    int prevY; // 0x04
    int pad08; // 0x08
    int pad0C; // 0x0C
    int x0;    // 0x10
    int y0;    // 0x14
    int x1;    // 0x18
    int y1;    // 0x1C
}; // 0x20 bytes

struct MatSurf
{
    u8 pad0[0x18];
    int curOrgX;    // 0x18
    int curOrgY;    // 0x1C
    u8 pad20[0x28];
    int height;     // 0x48
    u8 pad4C[0xA4];
    ClipRect* clip; // 0xF0
    u8 padF8[0x10];
    int clipCount;  // 0x108
};

extern int g_Scissor[4];

struct Hasher
{
    int len;
    u32 mod;
};

extern u32 g_CrcTbl[256];

struct PackedTok
{
    u16 kind;   // 0x00
    u16 type;   // 0x02
    u16 index;  // 0x04
    u16 pad;    // 0x06
};

struct PackedHdr
{
    u16 pad0;
    u16 pad2;
    u16 count;  // 0x04
};

struct PackedTypeInfo
{
    void* defaultVal;   // 0x00
    u8* table;          // 0x08
    u64 pad10;          // 0x10
}; // 0x18 bytes

extern PackedTypeInfo g_PackedTypes[];

struct CVPhysicsPackedParser
{
    void* vtbl;
    PackedHdr* hdr;     // 0x08
    PackedTok* toks;    // 0x10
    u16* strOffs;       // 0x18
    const char* strBuf; // 0x20
    int cursor;         // 0x28
    int curTok;         // 0x2C
};

struct BlockPair
{
    u8 lo;
    u8 hi;
};

// @decomp va=0x1405a0c40 symbol=GetBlockPixel status=cleaned name=VTF::GetBlockPixel subsys=physics
extern "C" BlockPair GetBlockPixel(u8* buf, int fmt, int stride, int x, int y)
{
    int blkBytes = (fmt == 0x0D || fmt == 0x23) ? 8 : 16;
    u8* block = buf + ((y >> 2) * (stride >> 2) + (x >> 2)) * blkBytes;
    int idx = (x & 3) + (y & 3) * 4;
    int shift2 = idx * 2;
    BlockPair out;
    if (fmt == 0x0D)
    {
        out.lo = 0;
        out.hi = (*reinterpret_cast<u32*>(block + 4) >> shift2) & 3;
        return out;
    }
    out.hi = (*reinterpret_cast<u32*>(block + 0x0C) >> shift2) & 3;
    int shift3 = idx * 3;
    out.lo = static_cast<u8>((*reinterpret_cast<s64*>(block + 2) >> shift3) & 7);
    return out;
}

struct AnimDesc
{
    u8 pad0[0x98];
    u8 flags98;     // 0x98
    u8 pad99[0x347];
    int count;      // 0x3E0
    u8 pad3E4[0x1E5C];
    u8* base;       // 0x2240
};

struct AnimGlobals
{
    int offset;     // 0x142387f6c
    int pad;
    int stride;     // 0x142387f74
};

extern AnimGlobals g_AnimGlob;

// @decomp va=0x1405a9fb0 symbol=Anim_GetPtr status=cleaned name=AnimDesc::GetLanePtr subsys=physics
extern "C" u8** Anim_GetPtr(AnimDesc* self, u8** out)
{
    int lane = (self->count <= 0) ? 2 : ((self->flags98 >> 1) & 1);
    *out = nullptr;
    int off = g_AnimGlob.offset;
    if (off < 0)
    {
        u8* base = self->base;
        u32 rel = *reinterpret_cast<u32*>(base + (static_cast<u32>(off) & 0x7FFFFFFFu) + 4);
        *out = base + rel + static_cast<u32>(lane * g_AnimGlob.stride);
    }
    else
    {
        *out = self->base + static_cast<u32>(off) + static_cast<u32>(lane * g_AnimGlob.stride);
    }
    return out;
}

struct HashEntry32
{
    u64 key;
    u64 pad8;
    struct { u8 pad[0x10]; u64 val; }* ptr;
    u64 pad18;
};

struct HashTableBase
{
    u8 pad[0x1000];
    HashEntry32 entries[0x40000];
};

extern HashTableBase g_PhysHash;

struct HashOwner
{
    u8 pad[0xD70];
    u64 key;
};

struct FreeStack
{
    int idx;
    int pad;
    void* buf;
};

struct ConVarStub
{
    u8 pad[0x58];
    const char* val;
};

extern int g_ConVarFlags;
extern ConVarStub* g_pConVar;
extern const char g_szFlagStr[];
extern const char g_szEmpty[];
extern void (*g_fnSetStr)(char*, const char*);

} // namespace PhysEasyHelpersImpl