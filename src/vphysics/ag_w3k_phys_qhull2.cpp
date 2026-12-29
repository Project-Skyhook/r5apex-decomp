// vphysics / qhull & ivp: setfree, pointid, mergevertex_del, and VHash rehash.
#include "tier0/platform.h"
#include <string.h>

namespace QHull2W3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    vertexT* next;
    vertexT* prev;
    u8 pad10[0x14];
    u32 flags;
};

struct facetT {
    u8 pad00[0x40];
    setT* vertices;
    u8 pad48[0x24];
    s32 id;
};

struct IVP_VHashElem {
    u32 hash_index;
    u32 pad04;
    void* elem;
};

struct IVP_VHash {
    void* vtbl;
    s32 size_mm;
    s32 nelems;
    IVP_VHashElem* elems;
};

struct IMemAlloc {
    void (__fastcall **vtbl)(IMemAlloc*);
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kqh2(void* fp, const char* fmt, ...);
void __fastcall qh_memfree_140572B40_w3kqh2(void* object, s32 insize);
s32 __fastcall qh_setindex_140584080_w3kqh2(setT* set, void* elem);
void* __fastcall qh_setdel_140583F90_w3kqh2(setT* set, void* elem);
void __fastcall qh_setlarger_1405840D0_w3kqh2(setT** setp);
void __fastcall IVP_VHash_add_elem_14058A570_w3kqh2(IVP_VHash* self, void* elem, u32 hash);
IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930_w3kqh2();

extern void* g_qh_fout_14d4114a8_w3kqh2;
extern s32 g_qh_IStracing_14d410b54_w3kqh2;
extern s32 g_qh_num_mergevertex_14d411aa0_w3kqh2;
extern setT* g_qh_del_vertices_14d4115f8_w3kqh2;
extern setT* g_qh_other_points_14d4115f0_w3kqh2;
extern s32 g_qh_num_points_14d410d38_w3kqh2;
extern s32 g_qh_hull_dim_14d410d30_w3kqh2;
extern double* g_qh_first_point_14d410d40_w3kqh2;
extern double* g_qh_interior_point_14d4114b0_w3kqh2;
extern s32 g_qh_mem_SHORTsize_14d411690_w3kqh2;
extern s32* g_qh_mem_indextable_14d4116a8_w3kqh2;
extern void** g_qh_mem_freelists_14d411698_w3kqh2;
extern s32 g_qh_mem_freeshort_14d4116ec_w3kqh2;
extern IMemAlloc* g_pMemAlloc_14d40b538_w3kqh2;
}

} // namespace QHull2W3K

using namespace QHull2W3K;

// @decomp va=0x140584010 size=112 status=cleaned symbol=qh_setfree_w3k
extern "C" DECOMP_NOINLINE void qh_setfree_w3k(setT** setp) {
    setT* set = *setp;
    if (set) {
        s32 size = set->maxsize * static_cast<s32>(sizeof(setelem_t)) + 0x10;
        if (size <= g_qh_mem_SHORTsize_14d411690_w3kqh2) {
            g_qh_mem_freeshort_14d4116ec_w3kqh2++;
            void** freelistp = &g_qh_mem_freelists_14d411698_w3kqh2[g_qh_mem_indextable_14d4116a8_w3kqh2[size]];
            *reinterpret_cast<void**>(*setp) = *freelistp;
            *freelistp = *setp;
        } else {
            qh_memfree_140572B40_w3kqh2(set, size);
        }
        *setp = nullptr;
    }
}

// @decomp va=0x14057d980 size=135 status=cleaned symbol=qh_pointid_w3k
extern "C" DECOMP_NOINLINE s32 qh_pointid_w3k(double* point) {
    if (!point) {
        return -3;
    }
    if (point == g_qh_interior_point_14d4114b0_w3kqh2) {
        return -2;
    }
    if (point >= g_qh_first_point_14d410d40_w3kqh2 &&
        point < g_qh_first_point_14d410d40_w3kqh2 + g_qh_num_points_14d410d38_w3kqh2 * g_qh_hull_dim_14d410d30_w3kqh2) {
        return static_cast<s32>(point - g_qh_first_point_14d410d40_w3kqh2) / g_qh_hull_dim_14d410d30_w3kqh2;
    }
    s32 id = qh_setindex_140584080_w3kqh2(g_qh_other_points_14d4115f0_w3kqh2, point);
    if (id != -1) {
        return id + g_qh_num_points_14d410d38_w3kqh2;
    }
    return -1;
}

// @decomp va=0x140579460 size=180 status=cleaned symbol=qh_mergevertex_del_w3k
extern "C" DECOMP_NOINLINE void qh_mergevertex_del_w3k(vertexT* vertex, facetT* facet1, facetT* facet2) {
    g_qh_num_mergevertex_14d411aa0_w3kqh2++;
    if (g_qh_IStracing_14d410b54_w3kqh2 >= 2) {
        qh_fprintf_1401DBCB0_w3kqh2(
            g_qh_fout_14d4114a8_w3kqh2,
            "qh_mergevertex_del: deleted v%d when merging f%d into f%d\n",
            vertex->flags & 0xFFFFFF, facet1->id, facet2->id);
    }
    qh_setdel_140583F90_w3kqh2(facet2->vertices, vertex);
    vertex->flags |= 0x8000000;
    s32* sizep;
    if (!g_qh_del_vertices_14d4115f8_w3kqh2 ||
        *(sizep = &g_qh_del_vertices_14d4115f8_w3kqh2->e[g_qh_del_vertices_14d4115f8_w3kqh2->maxsize].i) == 0) {
        qh_setlarger_1405840D0_w3kqh2(&g_qh_del_vertices_14d4115f8_w3kqh2);
        sizep = &g_qh_del_vertices_14d4115f8_w3kqh2->e[g_qh_del_vertices_14d4115f8_w3kqh2->maxsize].i;
    }
    setT* set = g_qh_del_vertices_14d4115f8_w3kqh2;
    s32 size = *sizep;
    set->e[size - 1].p = vertex;
    (*sizep)++;
    set->e[size].p = nullptr;
}

// @decomp va=0x14058a470 size=245 status=cleaned symbol=IVP_VHash_rehash_w3k
extern "C" DECOMP_NOINLINE void IVP_VHash_rehash_w3k(IVP_VHash* self, s32 new_size) {
    s32 old_size_mm = self->size_mm;
    IVP_VHashElem* old_elems = self->elems;
    self->size_mm = new_size - 1;
    s32 byte_size = new_size * static_cast<s32>(sizeof(IVP_VHashElem));
    IMemAlloc* a = g_pMemAlloc_14d40b538_w3kqh2;
    if (!a) {
        a = CreateGlobalMemAlloc_140462930_w3kqh2();
        g_pMemAlloc_14d40b538_w3kqh2 = a;
    }
    IVP_VHashElem* new_elems = static_cast<IVP_VHashElem*>(
        reinterpret_cast<void*(__fastcall*)(IMemAlloc*, s64)>(a->vtbl[1])(a, byte_size));
    memset(new_elems, 0, static_cast<size_t>(byte_size));
    self->elems = new_elems;
    s32 saved_nelems = self->nelems;
    IVP_VHashElem* cur = old_elems;
    for (s32 i = old_size_mm; i >= 0; --i) {
        if (cur->elem) {
            IVP_VHash_add_elem_14058A570_w3kqh2(self, cur->elem, cur->hash_index);
        }
        cur++;
    }
    self->nelems = (self->nelems & ~0xFFFFFF) | (saved_nelems & 0xFFFFFF);
    if (!(self->nelems & 0xFF000000) && old_elems) {
        IMemAlloc* fa = g_pMemAlloc_14d40b538_w3kqh2;
        if (!fa) {
            fa = CreateGlobalMemAlloc_140462930_w3kqh2();
            g_pMemAlloc_14d40b538_w3kqh2 = fa;
        }
        reinterpret_cast<void(__fastcall*)(IMemAlloc*, void*)>(fa->vtbl[5])(fa, old_elems);
    }
    reinterpret_cast<u8*>(&self->nelems)[3] = 0;
}
