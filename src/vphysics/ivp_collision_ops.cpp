// VPhysics, IVP, QHull set/poly/mem, CPhysicsSurfaceProps, and CVPhysicsPackedParser operations

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "tier0/print_stream.h"
#include <float.h>

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

struct Vector
{
    f32 x;
    f32 y;
    f32 z;
};

struct IVP_TriangleBase
{
    void* vftable;
};

struct IVP_U_VectorBase
{
    u16 memsize;
    u16 n_elems;
    void** elems;
};

struct IVP_CompactLedgetreeNode
{
    s32 offset_right_node;
    s32 offset_compact_ledge;
    u8 _pad08[0x13];
    u8 m_nFlag1B;
};

struct IVP_LedgeNodeList
{
    s32 capacity;
    s32 count;
    void** elems;
};

struct IVP_LedgeVisitState
{
    bool m_bHasLedge;
    u8 _pad01[3];
    s32 m_nLeafCount;
};

struct IVP_CompactSurfaceHeader
{
    u8 _pad00[0x20];
    s32 offset_ledgetree_root;
};

struct CPhysCollideCompactSurfaceObj
{
    void* vftable;
    Vector* m_pMassCenter;
    IVP_CompactSurfaceHeader* m_pCompactSurface;
};

struct IVP_BVHNode
{
    u8 _pad00[0x28];
    void* m_pLeaf;
    IVP_BVHNode* m_pLeft;
    IVP_BVHNode* m_pRight;
};

struct IVP_DeferredCmdQueue
{
    u8 _pad00[0x08];
    u8* m_pBase;
    u32 _pad10;
    u32 m_nReadPos;
};

struct IVP_Cmd20
{
    void (__fastcall* fn)(u32 a, void* b, u32 c, f32 d);
    u32 a;
    u32 _pad0C;
    void* b;
    u32 c;
    f32 d;
};

struct IVP_Cmd30
{
    void (__fastcall* fn)(void* a, void* b, u32 c, f32 d);
    u8 a[0x10];
    u8 b[0x10];
    u32 c;
    f32 d;
};

struct IVP_Cmd28
{
    void (__fastcall* fn)(void* a, u32 b, u32 c, u32 d, u32 e, f32 f);
    void* a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    f32 f;
};

struct IVP_Cmd50
{
    void (__fastcall* fn)(void* a, u32 b, u32 c, u32 d, f32 e, f32 f, f32 g, f32 h, f32 i);
    u8 a[0x28];
    u32 b;
    u32 c;
    u32 d;
    f32 e;
    f32 f;
    f32 g;
    f32 h;
    f32 i;
};

struct IVP_HashNode
{
    IVP_HashNode* next;
    void* value;
    u8 key[1];
};

struct IVP_ByteHashTable
{
    s32 m_nKeySize;
    u32 m_nBucketCount;
    void* m_pNotFoundValue;
    IVP_HashNode** m_pBuckets;
};

struct CPhysicsCollisionTraceBox
{
    u32 f00;
    u16 f04;
    u16 _pad06;
    f32 f08;
    u32 _pad0C;
    u64 f10;
};

struct CSurfacePropsPhysics
{
    f32 friction;
    f32 elasticity;
    f32 density;
    f32 thickness;
    f32 dampening;
};

struct CSurfacePropsEntry
{
    u8 _pad00[0x10];
    u16 m_NameSym;
    u16 _pad12;
    CSurfacePropsPhysics m_Physics;
    u8 _pad28[0x50];
};

struct CPhysicsSurfacePropsObj
{
    void* vftable;
    u8 m_SymbolTable[0x68];
    CSurfacePropsEntry* m_pProps; // +0x70
    u8 _pad78[0x10];
    s32 m_nCount;                 // +0x88
    u8 _pad8C[0x140];
    s32 m_nDefaultIndex;          // +0x1CC
};

struct CVPhysicsPackedHeader
{
    u16 f00;
    u16 f02;
    u16 m_nEntryCount;
};

struct CVPhysicsPackedEntry
{
    u16 m_Type;
    u16 m_TableIdx;
    u16 m_DataIdx;
    u16 m_Pad;
};

struct CVPhysicsPackedTypeTable
{
    const char* m_pszBlockName;
    const char** m_pSubNames; // array of 32-byte records where first qword is name
    u64 _pad10;
};

struct CVPhysicsPackedSubName
{
    const char* m_pszName;
    u64 _pad08;
    u64 _pad10;
    u64 _pad18;
};

class IPackedParserCustomHandler
{
public:
    virtual void Slot0() = 0;
    virtual void Reset() = 0;
};

struct CVPhysicsPackedParserObj
{
    void* vftable;
    CVPhysicsPackedHeader* m_pHeader;  // +0x08
    CVPhysicsPackedEntry* m_pEntries;  // +0x10
    u16* m_pStringOffsets;             // +0x18
    const char* m_pStringBase;         // +0x20
    s32 m_nCurIndex;                   // +0x28
    s32 m_nBlockIndex;                 // +0x2C
};

// QHull structures
struct qh_setT
{
    s32 maxsize;
    u32 _pad04;
    void* e[1];
};

struct qh_vertexT
{
    qh_vertexT* next;      // +0x00
    qh_vertexT* previous;  // +0x08
    f64* point;            // +0x10
    qh_setT* neighbors;    // +0x18
    u32 _pad20;
    u32 id_flags;          // +0x24 (low 24 bits = id, bit 28 = newlist)
};

struct qh_facetT;

struct qh_ridgeT
{
    union {
        qh_ridgeT* next;
        qh_setT* vertices;
    };                     // +0x00
    qh_facetT* top;        // +0x08
    qh_facetT* bottom;     // +0x10
    u32 id : 24;           // +0x18
    u32 _bit24 : 1;
    u32 tested : 1;
    u32 nonconvex : 1;
    u32 _padBits : 5;
    u32 _pad1C;
};

struct qh_facetT
{
    f64 furthestdist;      // +0x00
    f64 maxoutside;        // +0x08
    f64 offset;            // +0x10
    f64* normal;           // +0x18
    u8 _pad20[0x08];
    void* center;          // +0x28
    qh_facetT* previous;   // +0x30
    qh_facetT* next;       // +0x38
    qh_setT* vertices;     // +0x40
    qh_setT* ridges;       // +0x48
    u8 _pad50[0x08];
    qh_setT* outsideset;   // +0x58
    u8 _pad60[0x08];
    u32 visitid;           // +0x68
    u32 id;                // +0x6C
};

struct qh_stat_block
{
    f64 values[0x1CE];     // +0x000 .. +0xE6F
    u8 _padE70[4];
    s8 types[0x184];       // +0xE74 .. +0xFF7
    f64 init[64];          // +0xFF8
};

struct CMemBitmapVTable
{
    virtual void Slot0() = 0;
    virtual void DestroyTexture(s32 texId) = 0;
};

struct CMemoryBitmapObj
{
    void* vftable;
    u8 _pad08[0x24];
    s32 m_nTextureId;
};

struct CLinkedListEntry10
{
    u16 data[3];
    u16 prev;
    u16 next;
};

struct CLinkedListObj
{
    CLinkedListEntry10* m_pMemory; // +0x00
    u16 m_nAllocated;              // +0x08
    u8 _pad0A[0x0E];
    u16 m_Head;                    // +0x18
    u16 m_Tail;                    // +0x1A
    u16 _pad1C;
    u16 m_ElementCount;            // +0x1E
    u16 _pad20;
    u16 m_NumAllocated;            // +0x22
};

// ---------------------------------------------------------------------------
// External runtime / engine symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern void* g_IVP_Triangle_vftable;
    extern void* g_IVP_point_hash_vftable;
    extern void* g_IVP_I_FPoint_VHash_vftable;
    extern void* g_IVP_I_Point_VHash_vftable;
    extern void* g_MemoryBitmap_vftable;
    extern void* g_IBitmap_vftable;
    extern u32 g_IVP_CRC32Table[256];
    extern f32 g_flIVPToHLScale;
    extern f32 g_flHLToIVPScale;
    extern u32 g_IVPActiveIds[28];
    extern u8 g_MatSurfaceSingleton[8];
    extern CVPhysicsPackedTypeTable g_PackedTypeTables[7];

    // QHull globals
    extern s32 qh_IStracing;
    extern s32 qh_NOfacetmerge;
    extern s32 qh_NOpremerge;
    extern s32 qh_hull_dim;
    extern s32 qh_num_points;
    extern f64* qh_first_point;
    extern void* qh_ferr_14D4114A8;
    extern f64* qh_interior_point;
    extern s32 qh_normal_size;
    extern s32 qh_center_size;
    extern s32 qh_CENTERtype;
    extern u32 qh_ridge_id;
    extern s32 qh_RANDOMdist;
    extern f64 qh_RANDOMfactor;
    extern s32 qh_rand_seed;
    extern s32 qh_stat_totcentrum;
    extern s32 qh_stat_totmergevert;
    extern s32 qh_stat_totridges;
    extern qh_setT* qh_del_vertices;
    extern s32* qhmem_sizetable;
    extern s32 qhmem_cntlarger;
    extern s32 qhmem_totlarger;
    extern qh_facetT* qh_facet_list;
    extern qh_facetT* qh_facet_tail;
    extern qh_facetT* qh_facet_next;
    extern qh_facetT* qh_newfacet_list;
    extern qh_vertexT* qh_current_vertex_14D411508;
    extern qh_vertexT* qh_newvertex_list_14D411520;
    extern qh_vertexT* qh_vertex_list;
    extern qh_vertexT* qh_vertex_tail;
    extern qh_facetT* qh_visible_list;
    extern s32 qh_num_facets;
    extern s32 qh_num_vertices;
    extern s32 qh_KEEPcoplanar;
    extern f64 qh_JOGGLEmax;
    extern s32 qh_num_good;
    extern qh_setT* qh_other_points;
    extern s32 qhmem_totshort_14D4116DC;
    extern s32 qhmem_totfree;
    extern s32 qhmem_freesize_14D411690;
    extern void** qhmem_freelists;
    extern s32* qhmem_indextable;
    extern qh_setT* qhmem_tempstack;
    extern void* qhmem_ferr;
    extern s32 qhmem_IStracing;
    extern qh_stat_block qh_stat;

    void* IVP_Tri_Check3(void* a, void* b, void* c);
    void* IVP_Tri_CheckN(IVP_U_VectorBase* vec);
    void IVP_VHash_Dtor(void* self);
    void IVP_U_Vector_Grow(IVP_U_VectorBase* vec);
    void IVP_LedgeNodeList_Grow(IVP_LedgeNodeList* list);
    s32 IVP_memcmp(const void* a, const void* b, size_t n);
    void* IVP_memset(void* dst, s32 val, size_t n);
    void* IVP_memcpy(void* dst, const void* src, size_t n);
    f32 IVP_sqrtf(f32 x);
    f64 IVP_sqrt(f64 x);
    void CPhysicsCollision_ConvertBox(void* self, void* a, void* b, CPhysicsCollisionTraceBox* box);
    const char* CUtlSymbolTable_String(void* table, const u16* sym);
    void CVPhysicsPackedParser_ParseKeyValues(CVPhysicsPackedParserObj* self, void* outStruct, s32 a2, s32 a3, void* handler);

    // QHull external functions
    void QHull_PrintFunc(const char* fmt, ...);
    void __declspec(noreturn) qh_errexit_nr(s32 exitcode, void* facet, void* ridge);
    void qh_errexit(s32 exitcode, void* facet, void* ridge);
    void qh_setprint(void* fp, const char* string, qh_setT* set);
    void qh_setlarger(qh_setT** setp);
    qh_setT* qh_setnew(s32 size);
    qh_setT* qh_settemp(s32 setsize);
    qh_setT* qh_settemppop();
    void qh_settemppush(qh_setT* set);
    s32 qh_setsize(qh_setT* set);
    void qh_setfree(qh_setT** setp);
    void qh_setzero(qh_setT* set, s32 index, s32 size);
    void* qh_setdel(qh_setT* set, void* oldelem);
    void qh_memfree(void* object, s32 size);
    void* qh_memalloc(s32 insize);
    s32 qh_pointid(f64* point);
    void qh_point_add(qh_setT* set, f64* point, void* elem);
    void qh_removevertex(qh_vertexT* vertex);
    void qh_appendvertex(qh_vertexT* vertex);
    void qh_removefacet(qh_facetT* facet);
    void qh_prependfacet(qh_facetT* facet, qh_facetT** facetlist);
    void qh_distplane(f64* point, qh_facetT* facet, f64* dist);
    void qh_printfacet_header(void* fp, s32 fmt, qh_facetT* facetlist, void* facets, s32 printall);
    void qh_printfacet_item(void* fp, s32 fmt, qh_facetT* facet, s32 printall);
    void qh_geom_call_inner(void* a, void* b, s32 dim, void* c, s32 id);
    f64* qh_getcenter(qh_setT* vertices);
    f64* qh_projectpoint(f64* point, qh_facetT* facet, f64 dist);
    void* qh_setdelnthsorted(qh_setT* set, void* elem);
    void qh_printvertexlist(void* fp, const char* string, qh_setT* vertices);
    void qh_fputs(const char* s, void* fp);
    s32 qh_printafacet_cb(void* fp, void* a, void* elem, s32 flags, s32 mode);
}

// ---------------------------------------------------------------------------
// IVP core & compact surface helpers
// ---------------------------------------------------------------------------

// @decomp va=0x140550720 symbol=IVP_Triangle_ScalarDtor status=cleaned name=IVP_Triangle::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Triangle_ScalarDtor(IVP_TriangleBase* self, u32 flags)
{
    self->vftable = &g_IVP_Triangle_vftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x140);
    }
    return self;
}

// @decomp va=0x14054cbc0 symbol=MemoryBitmap_ScalarDtor status=cleaned name=vgui::MemoryBitmap::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE void* MemoryBitmap_ScalarDtor(CMemoryBitmapObj* self, u32 flags)
{
    self->vftable = &g_MemoryBitmap_vftable;
    if (self->m_nTextureId)
    {
        reinterpret_cast<CMemBitmapVTable*>(g_MatSurfaceSingleton)->DestroyTexture(self->m_nTextureId);
    }
    self->vftable = &g_IBitmap_vftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x30);
    }
    return self;
}

// ---------------------------------------------------------------------------
// CPhysicsSurfaceProps
// ---------------------------------------------------------------------------

static FORCEINLINE CSurfacePropsEntry* GetSurfaceDataInline(CPhysicsSurfacePropsObj* self, s32 index)
{
    if (index > 127)
    {
        if (index != 0xF000)
        {
            index = 0;
        }
        else
        {
            index = self->m_nDefaultIndex;
        }
    }
    if (index < 0 || index > self->m_nCount - 1)
    {
        return nullptr;
    }
    return &self->m_pProps[index];
}

// ---------------------------------------------------------------------------
// CVPhysicsPackedParser
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// QHull set, vertex, facet, and memory operations
// ---------------------------------------------------------------------------

// @decomp va=0x140580490 symbol=qh_delvertex status=cleaned name=qh_delvertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_delvertex(qh_vertexT* vertex)
{
    qh_current_vertex_14D411508 = (vertex == qh_current_vertex_14D411508) ? nullptr : qh_current_vertex_14D411508;
    qh_removevertex(vertex);
    qh_setfree(&vertex->neighbors);
    qh_memfree(vertex, 0x28);
}

// @decomp va=0x140570210 symbol=qh_geom_helper status=cleaned name=qh_geom_helper subsys=physics
extern "C" DECOMP_NOINLINE void qh_geom_helper(void* a, void* b, f64* point)
{
    s32 id = qh_pointid(point);
    qh_geom_call_inner(a, b, qh_hull_dim, point, id);
}

// @decomp va=0x140579a60 symbol=qh_movevertices status=cleaned name=qh_movevertices subsys=physics
extern "C" DECOMP_NOINLINE void qh_movevertices(qh_setT* vertices)
{
    if (!vertices)
        return;
    void** vp = &vertices->e[0];
    qh_vertexT* v;
    while ((v = static_cast<qh_vertexT*>(*vp++)) != nullptr)
    {
        if (!(v->id_flags & 0x10000000u))
        {
            qh_removevertex(v);
            qh_appendvertex(v);
        }
    }
}

// @decomp va=0x140580430 symbol=qh_delridge status=cleaned name=qh_delridge subsys=physics
extern "C" DECOMP_NOINLINE void qh_delridge(qh_ridgeT* ridge)
{
    qh_setdel(ridge->top->ridges, ridge);
    qh_setdel(ridge->bottom->ridges, ridge);
    qh_setfree(reinterpret_cast<qh_setT**>(ridge));
    qhmem_totfree++;
    void** freelistp = &qhmem_freelists[qhmem_indextable[0x20]];
    ridge->next = static_cast<qh_ridgeT*>(*freelistp);
    *freelistp = ridge;
}

// @decomp va=0x140583ba0 symbol=qh_setappend status=cleaned name=qh_setappend subsys=physics
extern "C" DECOMP_NOINLINE void qh_setappend(qh_setT** setp, void* elem)
{
    if (!elem)
        return;
    qh_setT* set = *setp;
    s32* sizep;
    s32 size;
    if (!set || (sizep = reinterpret_cast<s32*>(&set->e[set->maxsize]), (size = *sizep) == 0))
    {
        qh_setlarger(setp);
        set = *setp;
        sizep = reinterpret_cast<s32*>(&set->e[set->maxsize]);
        size = *sizep;
    }
    set->e[size - 1] = elem;
    (*sizep)++;
    set->e[size] = nullptr;
}

// @decomp va=0x140583dc0 symbol=qh_setcopy status=cleaned name=qh_setcopy subsys=physics
extern "C" DECOMP_NOINLINE qh_setT* qh_setcopy(qh_setT* set, s32 extra)
{
    s32 maxsize = set->maxsize;
    s32 size = *reinterpret_cast<s32*>(&set->e[maxsize]);
    size = size ? (size - 1) : maxsize;
    if (extra < 0)
        extra = 0;
    qh_setT* newset = qh_setnew(size + extra);
    *reinterpret_cast<s32*>(&newset->e[newset->maxsize]) = size + 1;
    IVP_memcpy(newset->e, set->e, static_cast<size_t>(size + 1) * sizeof(void*));
    return newset;
}

// @decomp va=0x14057daa0 symbol=qh_removevertex_impl status=cleaned name=qh_removevertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_removevertex_impl(qh_vertexT* vertex)
{
    qh_vertexT* next = vertex->next;
    qh_vertexT* prev = vertex->previous;
    qh_newvertex_list_14D411520 = (vertex == qh_newvertex_list_14D411520) ? next : qh_newvertex_list_14D411520;
    if (prev)
    {
        prev->next = next;
        next->previous = prev;
    }
    else
    {
        qh_vertex_list = vertex->next;
        qh_vertex_list->previous = nullptr;
    }
    qh_num_vertices--;
    if (qh_IStracing >= 4)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_removevertex: remove v%d from vertex_list\n", vertex->id_flags & 0xFFFFFFu);
    }
}

// @decomp va=0x14057b7f0 symbol=qh_appendvertex_impl status=cleaned name=qh_appendvertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_appendvertex_impl(qh_vertexT* vertex)
{
    qh_vertexT* tail = qh_vertex_tail;
    qh_newvertex_list_14D411520 = (tail == qh_newvertex_list_14D411520) ? vertex : qh_newvertex_list_14D411520;
    vertex->id_flags |= 0x10000000u;
    vertex->previous = tail->previous;
    vertex->next = tail;
    if (tail->previous)
        tail->previous->next = vertex;
    else
        qh_vertex_list = vertex;
    tail->previous = vertex;
    qh_num_vertices++;
    if (qh_IStracing >= 4)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_appendvertex: append v%d to vertex_list\n", vertex->id_flags & 0xFFFFFFu);
    }
}

// @decomp va=0x14057b770 symbol=qh_appendfacet status=cleaned name=qh_appendfacet subsys=physics
extern "C" DECOMP_NOINLINE void qh_appendfacet(qh_facetT* facet)
{
    qh_facetT* tail = qh_facet_tail;
    qh_newfacet_list = (tail == qh_newfacet_list) ? facet : qh_newfacet_list;
    qh_facet_next = (tail == qh_facet_next) ? facet : qh_facet_next;
    facet->previous = tail->previous;
    facet->next = tail;
    if (tail->previous)
        tail->previous->next = facet;
    else
        qh_facet_list = facet;
    tail->previous = facet;
    qh_num_facets++;
    if (qh_IStracing >= 4)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_appendfacet: append f%d to facet_list\n", facet->id);
    }
}

// @decomp va=0x14057da10 symbol=qh_removefacet_impl status=cleaned name=qh_removefacet subsys=physics
extern "C" DECOMP_NOINLINE void qh_removefacet_impl(qh_facetT* facet)
{
    qh_facetT* next = facet->next;
    qh_facetT* prev = facet->previous;
    qh_newfacet_list = (facet == qh_newfacet_list) ? next : qh_newfacet_list;
    qh_facet_next = (facet == qh_facet_next) ? next : qh_facet_next;
    qh_visible_list = (facet == qh_visible_list) ? next : qh_visible_list;
    if (prev)
    {
        prev->next = next;
        next->previous = prev;
    }
    else
    {
        qh_facet_list = next;
        next->previous = nullptr;
    }
    qh_num_facets--;
    if (qh_IStracing >= 4)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_removefacet: remove f%d from facet_list\n", facet->id);
    }
}

// @decomp va=0x14055ff60 symbol=qh_orientoutside status=cleaned name=qh_orientoutside subsys=physics
extern "C" DECOMP_NOINLINE s32 qh_orientoutside(qh_facetT* facet)
{
    f64 dist;
    qh_distplane(qh_interior_point, facet, &dist);
    if (dist > 0.0)
    {
        for (s32 k = qh_hull_dim; k--; )
        {
            facet->normal[k] = -facet->normal[k];
        }
        facet->offset = -facet->offset;
        return 1;
    }
    return 0;
}

// @decomp va=0x1405833f0 symbol=qh_prependfacet_impl status=cleaned name=qh_prependfacet subsys=physics
extern "C" DECOMP_NOINLINE void qh_prependfacet_impl(qh_facetT* facet, qh_facetT** facetlist)
{
    qh_facetT* list = *facetlist;
    if (qh_IStracing >= 4)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_prependfacet: prepend f%d before f%d\n", facet->id, list->id);
    }
    qh_facetT* prev = list->previous;
    facet->previous = prev;
    if (prev)
        prev->next = facet;
    list->previous = facet;
    facet->next = *facetlist;
    qh_facet_list = (qh_facet_list == list) ? facet : qh_facet_list;
    qh_facet_next = (qh_facet_next == list) ? facet : qh_facet_next;
    *facetlist = facet;
    qh_num_facets++;
}

// @decomp va=0x1405800a0 symbol=qh_clearcenters status=cleaned name=qh_clearcenters subsys=physics
extern "C" DECOMP_NOINLINE void qh_clearcenters(s32 type)
{
    if (qh_CENTERtype != type)
    {
        for (qh_facetT* facet = qh_facet_list; facet && facet->next; facet = facet->next)
        {
            if (qh_CENTERtype == 1)
            {
                if (facet->center)
                {
                    qh_memfree(facet->center, qh_center_size);
                    facet->center = nullptr;
                }
            }
            else if (facet->center)
            {
                qh_memfree(facet->center, qh_normal_size);
                facet->center = nullptr;
            }
        }
        qh_CENTERtype = type;
    }
    if (qh_IStracing >= 2)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_clearcenters: switched to center type %d\n", type);
    }
}

// @decomp va=0x140572610 symbol=qh_printpoint_facets status=cleaned name=qh_printpoint_facets subsys=physics
extern "C" DECOMP_NOINLINE void qh_printpoint_facets(void* fp, qh_vertexT* v1, qh_vertexT* v2, qh_setT* facets)
{
    if (!fp)
        return;
    s32 id2 = qh_pointid(v2->point);
    s32 id1 = qh_pointid(v1->point);
    PrintStream_1401DBCB0(fp, "%d %d %d", qh_setsize(facets) + 2, id1, id2);
    if (facets)
    {
        void** fp_iter = facets->e;
        qh_facetT* f;
        while ((f = static_cast<qh_facetT*>(*fp_iter++)) != nullptr)
        {
            PrintStream_1401DBCB0(fp, " %d", f->visitid);
        }
    }
    PrintStream_1401DBCB0(fp, "\n");
}

// @decomp va=0x1405841b0 symbol=qh_setnew_impl status=cleaned name=qh_setnew subsys=physics
extern "C" DECOMP_NOINLINE qh_setT* qh_setnew_impl(s32 setsize)
{
    if (!setsize)
        setsize = 1;
    s32 sizereq = sizeof(qh_setT) + setsize * static_cast<s32>(sizeof(void*));
    qh_setT* set;
    if (static_cast<u32>(sizereq) <= static_cast<u32>(qhmem_freesize_14D411690))
    {
        void** freelistp = &qhmem_freelists[qhmem_indextable[sizereq]];
        set = static_cast<qh_setT*>(*freelistp);
        if (set)
        {
            qhmem_totshort_14D4116DC++;
            *freelistp = *reinterpret_cast<void**>(*freelistp);
        }
        else
        {
            set = static_cast<qh_setT*>(qh_memalloc(sizereq));
        }
        s32 actualsize = qhmem_sizetable[qhmem_indextable[sizereq]];
        if (actualsize > sizereq)
        {
            setsize += static_cast<s32>(static_cast<u64>(static_cast<s64>(actualsize - sizereq)) >> 3);
        }
    }
    else
    {
        set = static_cast<qh_setT*>(qh_memalloc(sizereq));
    }
    set->maxsize = setsize;
    *reinterpret_cast<s32*>(&set->e[setsize]) = 1;
    set->e[0] = nullptr;
    return set;
}

// @decomp va=0x140570260 symbol=qh_printpointvect status=cleaned name=qh_printpointvect subsys=physics
extern "C" DECOMP_NOINLINE void qh_printpointvect(void* fp, const char* string, s32 dim, f64* point, s32 id)
{
    if (!fp || !point)
        return;
    if (string)
    {
        qh_fputs(string, fp);
        if (id != -1)
        {
            PrintStream_1401DBCB0(fp, " p%d: ", id);
        }
    }
    for (s32 k = dim; k--; )
    {
        f64 val = *point++;
        if (string)
            PrintStream_1401DBCB0(fp, " %8.4g", val);
        else
            PrintStream_1401DBCB0(fp, "%6.16g ", val);
    }
    PrintStream_1401DBCB0(fp, "\n");
}

