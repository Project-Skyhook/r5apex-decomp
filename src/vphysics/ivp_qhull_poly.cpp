// QHull convex hull polyhedron geometry and IVP compact ledge helpers

#include "tier0/platform.h"
#include "tier0/print_stream.h"

// ---------------------------------------------------------------------------
// QHull & IVP structures
// ---------------------------------------------------------------------------

struct qh_setT
{
    s32 maxsize;
    u32 _pad04;
    void* e[1];
};

struct qh_vertexT
{
    qh_vertexT* next;       // +0x00
    qh_vertexT* previous;   // +0x08
    f64* point;             // +0x10
    qh_setT* neighbors;     // +0x18
    u32 visitid;            // +0x20
    union
    {
        u32 id_and_flags;   // +0x24
        struct
        {
            u32 id : 24;
            u32 seen : 1;
            u32 seen2 : 1;
            u32 delridge : 1;
            u32 deleted : 1;
            u32 newlist : 1;
            u32 _res : 3;
        };
    };
};

struct qh_facetT;

struct qh_ridgeT
{
    qh_setT* vertices;      // +0x00
    qh_facetT* top;         // +0x08
    qh_facetT* bottom;      // +0x10
    union
    {
        u32 id_and_flags;   // +0x18
        struct
        {
            u32 id : 24;
            u32 top_flag : 1;
            u32 tested : 1;
            u32 nonconvex : 1;
            u32 _res : 5;
        };
    };
};

struct qh_facetT
{
    u64 f00;                // +0x00
    f64 furthestdist;       // +0x08
    u64 f10;                // +0x10
    f64* normal;            // +0x18
    qh_facetT* replace;     // +0x20
    f64* center;            // +0x28
    u64 f30;                // +0x30
    qh_facetT* next;        // +0x38
    qh_setT* vertices;      // +0x40
    qh_setT* ridges;        // +0x48
    qh_setT* neighbors;     // +0x50
    qh_setT* outsideset;    // +0x58
    qh_setT* coplanarset;   // +0x60
    u32 visitid;            // +0x68
    u32 id;                 // +0x6C
    union
    {
        u32 flags;          // +0x70
        struct
        {
            u32 _f0_8 : 9;
            u32 newfacet : 1;     // bit 9
            u32 visible : 1;      // bit 10
            u32 toporient : 1;    // bit 11
            u32 simplicial : 1;   // bit 12
            u32 seen : 1;         // bit 13
            u32 seen2 : 1;        // bit 14
            u32 _f15 : 1;
            u32 upperdelaunay : 1;// bit 16
            u32 _f17_25 : 9;
            u32 newmerge : 1;     // bit 26 (0x1a)
            u32 _f27_31 : 5;
        };
    };
    u32 _pad74;
};

struct qh_mem_info
{
    s32* indextable;
};

struct IVP_Compact_Ledge_Tri
{
    u16 idx0;
    u16 pad02;
    u16 idx1;
    u16 pad06;
    u16 idx2;
    u16 pad0A;
    u32 pad0C;
};

struct IVP_Compact_Ledge_Obj
{
    s32 c_point_offset;    // +0x00
    u32 pad04;
    u32 pad08;
    s16 n_triangles;       // +0x0C
    u16 pad0E;
    u32 pad10;
    u32 pad14;
    IVP_Compact_Ledge_Tri tris[1]; // +0x18 (first tri at +0x14/+0x18/+0x1C)
};

struct IVP_Compact_Ledgetree_Node
{
    s32 offset_right_node; // +0x00
    s32 offset_compact_ledge; // +0x04
    f32 center[3];         // +0x08
    f32 radius;            // +0x14
    u32 pad18;
};

class IMatSystemSurfaceBitmap
{
public:
    virtual s32 CreateNewTextureID(bool bProcedural) = 0; // +0x00
    virtual void DestroyTextureID(s32 id) = 0;            // +0x08
    virtual void Slot2() = 0;
    virtual bool IsTextureIDValid(s32 id) = 0;            // +0x18
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void DrawSetTextureRGBA(s32 id, const u8* rgba, s32 w, s32 h, s32 a5, s32 a6) = 0; // +0x58
};

struct MemoryBitmapObj
{
    void* vftable;
    bool m_bUploaded;      // +0x08
    bool m_bValid;         // +0x09
    u8 _pad0A[6];
    const u8* m_pTexture;  // +0x10
    u64 _pad18;
    u32 _pad20;
    s32 m_nWidth;          // +0x24
    s32 m_nHeight;         // +0x28
    s32 m_nTextureId;      // +0x2C
};

// ---------------------------------------------------------------------------
// External QHull & IVP symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern s32 qh_hull_dim;
    extern s32 qh_IStracing;
    extern s32 qh_MERGING;
    extern s32 qh_PREmerge;
    extern s32 qh_VERIFYdirect;
    extern s32 qh_JOGGLEmax_flag;
    extern s32 qh_SCALElast;
    extern s32 qh_KEEPcoplanar;
    extern s32 qh_PRINTstatistics;
    extern f64 qh_MINoutside;
    extern f64 qh_DISTround;
    extern f64 qh_MAXabs_coord;
    extern f64 qh_JOGGLEmax;
    extern f64 qh_MINdenom_1;
    extern void* qh_ferr;
    extern s32 qh_normal_size;
    extern s32 qh_set_temp_size;
    extern qh_facetT* qh_facet_list;
    extern qh_facetT* qh_newfacet_list;
    extern qh_facetT* qh_visible_list;
    extern qh_facetT* qh_facet_next;
    extern s32 qh_num_visible;
    extern s32 qh_NEWfacets;
    extern u32 qh_tracefacet_id;
    extern qh_facetT* qh_tracefacet;
    extern qh_vertexT* qh_vertex_list;
    extern qh_vertexT* qh_newvertex_list;
    extern u32 qh_facet_id;
    extern u32 qh_visit_id;
    extern u32 qh_vertex_visit;
    extern s32 qh_VERTEXneighbors;
    extern s32 qh_CENTERtype;
    extern s32 qh_center_size;
    extern qh_facetT* qh_merge_tracefacet;
    extern qh_setT* qh_facet_mergeset;
    extern s32 qh_MERGEexact;
    extern s32 qh_POSTmerging;
    extern void* qh_fout;
    extern s32 qh_PRINTgeom;
    extern s32 qh_ERREVENT;
    extern s32 qh_PRINTout[28];
    extern s32 qh_ATinfinity;
    extern s32 qh_num_points;
    extern u32 qh_num_facets;
    extern s32 qh_voronoi_center_flag;

    extern s32* qhmem_indextable;
    extern void** qhmem_freelists;
    extern s32* qhmem_sizetable;
    extern s32 qhmem_tablelen;
    extern s32 qhmem_BUFsize;
    extern s32 qhmem_BUFinit;
    extern s32 qhmem_freesize;
    extern s32 qhmem_cntquick;
    extern s32 qhmem_cntshort;
    extern s32 qhmem_cntlong;
    extern s32 qhmem_cntquickfree;
    extern s32 qhmem_freelong;
    extern s32 qhmem_totshort;
    extern s32 qhmem_totbuffer;
    extern s32 qhmem_totlong;
    extern s32 qhmem_cntlarger;
    extern s32 qhmem_totlarger;

    extern s32 qhstat_numnew;
    extern s32 qhstat_maxnew;
    extern s32 qhstat_numnewv;
    extern s32 qhstat_maxnewv;
    extern s32 qhstat_numridges;
    extern s32 qhstat_totridges;
    extern s32 qhstat_maxridges;
    extern s32 qhstat_distcheck;
    extern s32 qhstat_vridges;
    extern s32 qhstat_totmergeinit;
    extern s32 qhstat_maxmergeinit;
    extern s32 qhstat_postmergeinit;
    extern s32 qhstat_totmerge;
    extern s32 qhstat_maxmerge;
    extern s32 qhstat_postmerge;

    extern u8 g_MatSystemSurface[8];

    void* Util_memset(void* dst, s32 val, size_t n);
    f64 Util_sqrt(f64 x);
    void Util_qsort(void* base, size_t num, size_t size, s32 (__cdecl* cmp)(const void*, const void*));
    s32 qh_compare_facetmerge(const void* a, const void* b);
    s32 qh_compare_facetmerge2(const void* a, const void* b);
    void QHull_PrintFunc(const char* fmt, ...);
    void* qh_memalloc(s32 size);
    void qh_memfree(void* p, s32 size);
    qh_setT* qh_setnew(s32 size);
    qh_setT* qh_settemp(s32 size);
    s32 qh_setsize(qh_setT* set);
    void qh_setfree(qh_setT** setp);
    void qh_setlarger(qh_setT** setp);
    void qh_normalize2(f64* normal, s32 dim, s32 toporient);
    void qh_printline3geom(void* fp, f64* p1, f64* p2, f64* color);
    qh_facetT* qh_newfacet();
    void qh_removevertex(qh_vertexT* v);
    void qh_appendvertex(qh_vertexT* v);
    void qh_appendfacet(qh_facetT* f);
    void qh_removefacet(qh_facetT* f);
    void qh_distplane(f64* point, qh_facetT* facet, f64* dist);
    void qh_maxouter_inner(void* a, f64* outer, f64* inner);
    f64* qh_facetcenter(qh_vertexT* v1, qh_vertexT* v2, void* a3, f64* offset);
    s32 qh_pointid(f64* point);
    s32 qh_skipfacet(qh_facetT* facet);
    s32 qh_test_appendmerge(qh_facetT* f1, qh_facetT* f2);
    void qh_vertexneighbors();
    void qh_vertexridges_facet(qh_vertexT* vertex, qh_facetT* facet, qh_setT** ridges);
    f64* qh_projectpoint(f64* point, qh_facetT* facet, f64 dist);
    void IVP_Compact_Ledge_ScalePoint(u8* pPoint, f32 scale, void* pHash);
    void qh_printfacetheader(void* fp, qh_facetT* facet);
    void qh_printfacetridges(void* fp, qh_facetT* facet);
    void qh_printridge(void* fp, qh_ridgeT* ridge);
    void qh_printvertex_ext(void* fp, qh_vertexT* vertex);
    void qh_printneighborhood(void* fp, s32 format, qh_facetT* f1, qh_facetT* f2);
    void qh_setvoronoi_all(s32 flag);
    qh_setT* qh_pointvertex();
}

// ---------------------------------------------------------------------------
// QHull polyhedron & geometry functions
// ---------------------------------------------------------------------------

// @decomp va=0x140583670 symbol=qh_printlists status=cleaned name=qh_printlists subsys=physics
extern "C" DECOMP_NOINLINE void qh_printlists()
{
    QHull_PrintFunc("qh_printlists: facets:");
    for (qh_facetT* facet = qh_facet_list; facet && facet->next; facet = facet->next)
    {
        QHull_PrintFunc(" %d", facet->id);
    }
    QHull_PrintFunc(
        "\n  new facets %d visible facets %d next facet for addpoint %d\n  vertices (new %d):",
        qh_newfacet_list ? static_cast<s32>(qh_newfacet_list->id) : -1,
        qh_visible_list ? static_cast<s32>(qh_visible_list->id) : -1,
        qh_facet_next ? static_cast<s32>(qh_facet_next->id) : -1,
        qh_newvertex_list ? static_cast<s32>(qh_newvertex_list->id_and_flags & 0xFFFFFFu) : -1);
    for (qh_vertexT* vertex = qh_vertex_list; vertex && vertex->next; vertex = vertex->next)
    {
        QHull_PrintFunc(" %d", vertex->id_and_flags & 0xFFFFFFu);
    }
    QHull_PrintFunc("\n");
}

// @decomp va=0x140589bf0 symbol=IVP_U_Hesse_calc_hesse status=cleaned name=IVP_U_Hesse::calc_hesse subsys=physics
extern "C" DECOMP_NOINLINE void IVP_U_Hesse_calc_hesse(f32* outPlane, const f32* p0, const f32* p1, const f32* p2)
{
    f32 p0x = p0[0];
    f32 p0y = p0[1];
    f32 p0z = p0[2];
    f32 d1x = p1[0] - p0x;
    f32 d1y = p1[1] - p0y;
    f32 d1z = p1[2] - p0z;
    f32 d2x = p2[0] - p0x;
    f32 d2y = p2[1] - p0y;
    f32 d2z = p2[2] - p0z;
    f32 nx = d2y * d1z - d2z * d1y;
    f32 ny = d2z * d1x - d2x * d1z;
    f32 nz = d2x * d1y - d2y * d1x;
    outPlane[0] = nx;
    outPlane[2] = nz;
    outPlane[1] = ny;
    outPlane[3] = -(ny * p0y + nx * p0x + nz * p0z);
}

// @decomp va=0x14057b670 symbol=qh_vertexridges_facet_Impl status=cleaned name=qh_vertexridges_facet subsys=physics
extern "C" DECOMP_NOINLINE void qh_vertexridges_facet_Impl(qh_vertexT* vertex, qh_facetT* facet, qh_setT** ridges)
{
    qh_ridgeT** ridgep = reinterpret_cast<qh_ridgeT**>(&facet->ridges->e[0]);
    qh_ridgeT* ridge;
    while ((ridge = *ridgep++) != nullptr)
    {
        qh_facetT* neighbor = (ridge->top == facet) ? ridge->bottom : ridge->top;
        if (neighbor->visitid == qh_visit_id)
        {
            qh_setT* verts = ridge->vertices;
            if (verts)
            {
                qh_vertexT** vp = reinterpret_cast<qh_vertexT**>(&verts->e[0]);
                qh_vertexT* v;
                while ((v = *vp++) != nullptr)
                {
                    if (v == vertex)
                    {
                        qh_setT* set = *ridges;
                        s32* sizep;
                        s32 size;
                        if (!set || (sizep = reinterpret_cast<s32*>(&set->e[set->maxsize]), (size = *sizep) == 0))
                        {
                            qh_setlarger(ridges);
                            set = *ridges;
                            sizep = reinterpret_cast<s32*>(&set->e[set->maxsize]);
                            size = *sizep;
                        }
                        set->e[size - 1] = ridge;
                        (*sizep)++;
                        set->e[size] = nullptr;
                        break;
                    }
                }
            }
        }
    }
    facet->visitid = qh_visit_id - 1;
}

// @decomp va=0x1405754f0 symbol=qh_getmergeset_initial status=cleaned name=qh_getmergeset_initial subsys=physics
extern "C" DECOMP_NOINLINE void qh_getmergeset_initial(qh_facetT* facetlist)
{
    qh_visit_id++;
    for (qh_facetT* facet = facetlist; facet && facet->next; facet = facet->next)
    {
        facet->visitid = qh_visit_id;
        facet->newmerge = 1;
        if (facet->neighbors)
        {
            qh_facetT** np = reinterpret_cast<qh_facetT**>(&facet->neighbors->e[0]);
            qh_facetT* neighbor;
            while ((neighbor = *np++) != nullptr)
            {
                if (neighbor->visitid != qh_visit_id && qh_test_appendmerge(facet, neighbor))
                {
                    if (neighbor->ridges)
                    {
                        qh_ridgeT** rp = reinterpret_cast<qh_ridgeT**>(&neighbor->ridges->e[0]);
                        qh_ridgeT* ridge;
                        while ((ridge = *rp++) != nullptr)
                        {
                            qh_facetT* other = (ridge->top == neighbor) ? ridge->bottom : ridge->top;
                            if (facet == other)
                            {
                                ridge->nonconvex = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (facet->ridges)
        {
            qh_ridgeT** rp = reinterpret_cast<qh_ridgeT**>(&facet->ridges->e[0]);
            qh_ridgeT* ridge;
            while ((ridge = *rp++) != nullptr)
            {
                ridge->tested = 1;
            }
        }
    }
    s32 num = qh_setsize(qh_facet_mergeset);
    if (qh_MERGEexact)
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge);
    }
    else
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge2);
    }
    if (qh_POSTmerging)
    {
        qhstat_postmergeinit += num;
    }
    else
    {
        qhstat_totmergeinit += num;
        qhstat_maxmergeinit = (qhstat_maxmergeinit < num) ? num : qhstat_maxmergeinit;
    }
    if (qh_IStracing >= 2)
    {
        PrintStream_1401DBCB0(qh_ferr, "qh_getmergeset_initial: %d merges found\n", num);
    }
}

// ---------------------------------------------------------------------------
// Additional QHull set/point helpers and IVP hash/tree/vector operations
// ---------------------------------------------------------------------------

struct IVP_HashNode
{
    IVP_HashNode* next; // +0x00
    void* elem;         // +0x08
    u8 key[1];          // +0x10
};

struct IVP_HashObj
{
    s32 key_size;       // +0x00
    u32 size;           // +0x04
    void* not_found;    // +0x08
    IVP_HashNode** elems; // +0x10
};

struct IVP_U_VectorObj
{
    s32 memsize;        // +0x00
    s32 n_elems;        // +0x04
    void** elems;       // +0x08
};

struct IVP_U_Vector16Obj
{
    u16 memsize;        // +0x00
    u16 n_elems;        // +0x02
    u32 _pad04;
    void** elems;       // +0x08
};

struct IVP_LedgeNode28
{
    u8 _pad00[0x28];
    void* leaf;         // +0x28
    IVP_LedgeNode28* left;  // +0x30
    IVP_LedgeNode28* right; // +0x38
};

struct IVP_U_MinlistElem
{
    u8 _pad00[0x06];
    u16 prev;           // +0x06
    u16 next;           // +0x08
};
static_assert(sizeof(IVP_U_MinlistElem) == 0x0A, "IVP_U_MinlistElem size");

struct IVP_U_MinlistObj
{
    IVP_U_MinlistElem* elems; // +0x00
    u16 malloced_size;        // +0x08
    u8 _pad0A[0x0E];
    u16 first_element;        // +0x18
    u16 last_element;         // +0x1A
    u16 _pad1C;
    u16 counter;              // +0x1E
    u16 _pad20;
    u16 max_index;            // +0x22
};

extern "C" {
    extern u32 g_ivpCrcTable[256];
    extern f64* qh_first_point;
    extern qh_setT* qh_other_points;
    extern qh_setT* qhmem_tempstack;
    extern s32 qhmem_LASTsize;
    extern s32 qhmem_IStracing;
    extern qh_facetT* qh_facet_tail;

    void IVP_U_Vector_Grow(IVP_U_VectorObj* vec);
    void IVP_U_Vector16_Grow(IVP_U_Vector16Obj* vec);
    s32 Util_memcmp(const void* a, const void* b, size_t n);
    f32 Util_sqrtf(f32 x);
    void qh_setzero(qh_setT* set, s32 index, s32 size);
    void qh_point_add(qh_setT* set, f64* point, qh_vertexT* elem);
    void qh_memfree_long(void* p, s32 size);
    void qh_prependfacet(qh_facetT* facet, qh_facetT** facetlist);
}

// @decomp va=0x140583c10 symbol=qh_setappend2ndlast status=cleaned name=qh_setappend2ndlast subsys=physics
extern "C" DECOMP_NOINLINE void qh_setappend2ndlast(qh_setT** setp, void* newelem)
{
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
    void** endp = &set->e[size - 1];
    *sizep = size + 1;
    *endp = *(endp - 1);
    *(endp + 1) = nullptr;
    *(endp - 1) = newelem;
}

// @decomp va=0x140551a30 symbol=IVP_Mindist_CollectLeaves status=cleaned name=IVP_Mindist_CollectLeaves subsys=physics
extern "C" DECOMP_NOINLINE void IVP_Mindist_CollectLeaves(void* self, IVP_U_Vector16Obj* vec, IVP_LedgeNode28* node)
{
    while (!node->leaf)
    {
        if (node->left)
            IVP_Mindist_CollectLeaves(self, vec, node->left);
        node = node->right;
        if (!node)
            return;
    }
    void* leaf = node->leaf;
    u16 n = vec->n_elems;
    if (n >= vec->memsize)
    {
        IVP_U_Vector16_Grow(vec);
        n = vec->n_elems;
    }
    vec->elems[n] = leaf;
    vec->n_elems++;
}

// @decomp va=0x140584640 symbol=qh_settemp_Impl status=cleaned name=qh_settemp subsys=physics
extern "C" DECOMP_NOINLINE qh_setT* qh_settemp_Impl(s32 setsize)
{
    qh_setT* newset = qh_setnew(setsize);
    if (newset)
    {
        qh_setT* stack = qhmem_tempstack;
        s32* sizep;
        s32 size;
        if (!stack || (sizep = reinterpret_cast<s32*>(&stack->e[stack->maxsize]), (size = *sizep) == 0))
        {
            qh_setlarger(&qhmem_tempstack);
            stack = qhmem_tempstack;
            sizep = reinterpret_cast<s32*>(&stack->e[stack->maxsize]);
            size = *sizep;
        }
        stack->e[size - 1] = newset;
        (*sizep)++;
        stack->e[size] = nullptr;
    }
    if (qhmem_IStracing >= 5)
    {
        s32 depth = qh_setsize(qhmem_tempstack);
        QHull_PrintFunc("qh_settemp: temp set %p of %d elements, depth %d\n", newset, newset->maxsize, depth);
    }
    return newset;
}

// @decomp va=0x140584840 symbol=qh_settemppush status=cleaned name=qh_settemppush subsys=physics
extern "C" DECOMP_NOINLINE void qh_settemppush(qh_setT* set)
{
    if (set)
    {
        qh_setT* stack = qhmem_tempstack;
        s32* sizep;
        s32 size;
        if (!stack || (sizep = reinterpret_cast<s32*>(&stack->e[stack->maxsize]), (size = *sizep) == 0))
        {
            qh_setlarger(&qhmem_tempstack);
            stack = qhmem_tempstack;
            sizep = reinterpret_cast<s32*>(&stack->e[stack->maxsize]);
            size = *sizep;
        }
        stack->e[size - 1] = set;
        (*sizep)++;
        stack->e[size] = nullptr;
    }
    if (qhmem_IStracing >= 5)
    {
        QHull_PrintFunc("qh_settemppush: depth %d temp set %p of %d elements\n", qh_setsize(qhmem_tempstack), set, qh_setsize(set));
    }
}

// @decomp va=0x140560170 symbol=qh_printmatrix status=cleaned name=qh_printmatrix subsys=physics
extern "C" DECOMP_NOINLINE void qh_printmatrix(void* fp, const char* string, f64** rows, s32 numrow, s32 numcol)
{
    PrintStream_1401DBCB0(fp, "%s\n", string);
    for (s32 i = 0; i < numrow; ++i)
    {
        f64* row = rows[i];
        for (s32 j = 0; j < numcol; ++j)
        {
            f64 val = *row;
            row++;
            PrintStream_1401DBCB0(fp, "%6.3g ", val);
        }
        PrintStream_1401DBCB0(fp, "\n");
    }
}

// ---------------------------------------------------------------------------
// Wave 3 QHull & IVP polygon/hash/tree operations
// ---------------------------------------------------------------------------

struct IVP_PolygonPlaneObj
{
    u8 _pad00[0x40];
    f32* p0;         // +0x40
    u8 _pad48[0x08];
    f32** pp1;       // +0x50
    f32** pp2;       // +0x58
    u8 _pad60[0xC0];
    f32 plane[4];    // +0x120
};

struct IVP_VHashElem
{
    u32 hash_index;
    u32 _pad04;
    void* elem;
};

struct IVP_VHashObj
{
    void* _vftable;
    u32 size_mm;      // +0x08
    union
    {
        u32 nelems_and_flags; // +0x0C
        struct
        {
            u32 nelems : 24;
            u32 _flags : 8;
        };
    };
    IVP_VHashElem* elems; // +0x10
};

struct IVP_BuilderObj
{
    void* m_pObj00;        // +0x00 (vfunc +8 = scalar dtor)
    u8 m_vec08[0x08];      // +0x08
    u8 _pad10[0x08];
    u8 m_vec18[0x08];      // +0x18
    void** m_ppItems20;    // +0x20
    u8 _pad28[0x08];
    s32 m_nItems;          // +0x30
    u32 _pad34;
    void* m_pHash38;       // +0x38
    u8 _pad40[0x08];
    IVP_U_VectorObj* m_pPolys48; // +0x48
};

class IIVPDeletable
{
public:
    virtual void Slot0() = 0;
    virtual void DeleteSelf(s32 flags) = 0; // +0x08
};

class ITraceIVPQuery
{
public:
    virtual void GetSupport(const f32* dir, f32* outSupport) = 0; // +0x00
};

struct IVP_TriEdge;
struct IVP_TriFace;

struct IVP_TriEdge
{
    void* vertex;          // +0x00
    IVP_TriFace* face;     // +0x08
    IVP_TriEdge* next;     // +0x10
    u8 _pad18[0x08];
    IVP_TriEdge* selfRef;  // +0x20
    IVP_TriEdge* opposite; // +0x28
    u8 _pad30[0x18];
};
static_assert(sizeof(IVP_TriEdge) == 0x48, "IVP_TriEdge size");

struct IVP_TriFace
{
    u8 _pad00[0x20];
    IVP_TriFace* neighbor; // +0x20
    u8 _pad28[0x18];
    IVP_TriEdge edges[3];  // +0x40, +0x88, +0xD0
};

struct IVP_BuildTreeNode
{
    u8 _pad00[0x10];
    f32 center[3];         // +0x10
    u32 _pad1C;
    f32 radius;            // +0x20
    u8 boxSizes[3];        // +0x24..0x26
    u8 _pad27;
    u8* compactLedge;      // +0x28
    IVP_BuildTreeNode* left;  // +0x30
    IVP_BuildTreeNode* right; // +0x38
};

struct IVP_Compact_Ledge_OutNode
{
    s32 offset_right_node;    // +0x00
    s32 offset_compact_ledge; // +0x04
    f32 center[3];            // +0x08
    f32 radius;               // +0x14
    u8 boxSizes[3];           // +0x18..0x1A
    u8 free0;                 // +0x1B
};
static_assert(sizeof(IVP_Compact_Ledge_OutNode) == 0x1C, "IVP_Compact_Ledge_OutNode size");

struct IVP_Compact_Surface_Builder
{
    u8 _pad00[0xA8];
    IVP_Compact_Ledge_OutNode* curNode; // +0xA8
};

extern "C" {
    extern qh_setT* qh_del_vertices;
    extern s32 qhstat_delvertex;
    extern s32 qhstat_newridge;
    extern u32 qh_ridge_id;
    extern s32 qh_RANDOMdist;
    extern s32 qh_RANDOMseed;
    extern f64 qh_RANDOMfactor;
    extern s32 g_ivpNextEdgeOff[4];
    extern s32 g_ivpPrevEdgeOff[4];

    void qh_setdelsorted_ext(qh_setT* set, void* elem);
    void qh_printvertices(void* fp, const char* fmt, qh_setT* vertices);
    void IVP_VHash_Rehash(IVP_VHashObj* self, s32 newSize);
    s32 qh_printneighborhood_v(void* fp, void* a2, void* elem, s32 a4, s32 a5);
    void* Util_memcpy(void* dst, const void* src, size_t n);
    void IVP_Polygon_CalcNormal_Ext(void* poly);
    void IVP_Vec_Clear(void* vec);
    void IVP_Hash_Destroy(void* hash);
    void Util_operator_delete(void* p, size_t size);
    void CTraceIVP_SetLedge(ITraceIVPQuery* query, void* ledge, u8 flags);
}

