// vphysics / qhull: set validation, reset, vertex creation, and facet cleanup helpers.
#include "tier0/platform.h"
#include <string.h>

namespace QHullW3K {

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
    void* next;       // 0x00
    void* previous;   // 0x08
    double* point;    // 0x10
    setT* neighbors;  // 0x18
    u32 pad20;        // 0x20
    u32 id : 24;      // 0x24
    u32 flags : 8;
};

extern "C" {
void __cdecl QHull_PrintFunc_14058A1C0_w3kqh(const char* fmt, ...);
void __cdecl qh_fprintf_1401DBCB0_w3kqh(void* fp, const char* fmt, ...);
void __fastcall qh_errexit_140588280_w3kqh(s32 exitcode, void* facet, void* ridge);
__declspec(noreturn) void __fastcall qh_errexit_nr_140588280_w3kqh(s32 exitcode, void* facet, void* ridge);
void __fastcall qh_setprint_140584480_w3kqh(void* fp, const char* string, setT* set);
void* __fastcall qh_memalloc_140572950_w3kqh(s32 size);
s32 __fastcall qh_pointid_14057D980_w3kqh(double* point);
s32 __fastcall qh_setsize_1405845C0_w3kqh(setT* set);
setT* __fastcall qh_settemppop_140584780_w3kqh();
void __fastcall qh_setfree_err_140584840_w3kqh(setT* set);
void __fastcall qh_memfree_140572B40_w3kqh(void* object, s32 insize);
setT* __fastcall qh_findbestlower_or_facet_140568ED0_w3kqh(void* a, void* b, s32 c);
void __fastcall qh_qsort_1411AC6DC_w3kqh(void* base, void* cmp);
void __fastcall qh_process_vertex_140571120_w3kqh(void* ctx, vertexT* vertex);

extern void* g_qh_ferr_14d4116d0_w3kqh;
extern void* g_qh_fout_14d4114a8_w3kqh;
extern s32 g_qh_IStracing_14d410b54_w3kqh;
extern s32 g_qh_num_vertices_14d411540_w3kqh;
extern s32 g_qh_vertex_id_14d411500_w3kqh;
extern vertexT* g_qh_newvertex_list_14d411508_w3kqh;
extern s32 g_qh_num_mem_14d411cb0_w3kqh;
extern setT* g_qh_TEMPset_14d4116c8_w3kqh;
extern s32 g_qh_mem_SHORTsize_14d411690_w3kqh;
extern s32* g_qh_mem_indextable_14d4116a8_w3kqh;
extern void** g_qh_mem_freelists_14d411698_w3kqh;
extern s32 g_qh_mem_freeshort_14d4116ec_w3kqh;
}

} // namespace QHullW3K

using namespace QHullW3K;

// @decomp va=0x1405848f0 size=115 status=cleaned symbol=qh_setzero_w3k
extern "C" DECOMP_NOINLINE void qh_setzero_w3k(setT* set, s32 index, s32 size) {
    s32 maxsize;
    if (size <= 0 || size > (maxsize = set->maxsize)) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setzero): index %d or size %d out of bounds for set:\n",
            0, size);
        qh_setprint_140584480_w3kqh(g_qh_ferr_14d4116d0_w3kqh, "", set);
        qh_errexit_140588280_w3kqh(5, nullptr, nullptr);
        maxsize = set->maxsize;
    }
    set->e[maxsize].i = size + 1;
    memset(&set->e[0], 0, static_cast<size_t>(size + 1) * sizeof(setelem_t));
}

// @decomp va=0x140583c80 size=144 status=cleaned symbol=qh_setcheck_w3k
extern "C" DECOMP_NOINLINE void qh_setcheck_w3k(setT* set, const char* tname, s32 id) {
    if (!set) {
        return;
    }
    s32 maxsize = set->maxsize;
    s32 actual = set->e[maxsize].i;
    s32 size = actual ? actual - 1 : maxsize;
    if (size > maxsize || !maxsize) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setcheck): actual size %d of %s%d is greater than max size %d\n",
            size, tname, id, maxsize);
    } else if (set->e[size].p) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setcheck): %s%d (size %d max %d) is not null terminated.\n",
            tname, id, maxsize, size - 1);
    } else {
        return;
    }
    qh_setprint_140584480_w3kqh(g_qh_ferr_14d4116d0_w3kqh, "ERRONEOUS", set);
    qh_errexit_nr_140588280_w3kqh(5, nullptr, nullptr);
}

// @decomp va=0x1405831a0 size=224 status=cleaned symbol=qh_newvertex_w3k
extern "C" DECOMP_NOINLINE vertexT* qh_newvertex_w3k(double* point) {
    g_qh_num_mem_14d411cb0_w3kqh++;
    vertexT* vertex = static_cast<vertexT*>(qh_memalloc_140572950_w3kqh(sizeof(vertexT)));
    memset(vertex, 0, sizeof(vertexT));
    if (g_qh_num_vertices_14d411540_w3kqh == 0xffffff) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull input error: more than %d vertices.  Id field overflows and two vertices\nmay have the same identifier.  Vertices not sorted correctly.\n",
            0xffffff);
        qh_errexit_nr_140588280_w3kqh(1, nullptr, nullptr);
    }
    if (g_qh_num_vertices_14d411540_w3kqh == g_qh_vertex_id_14d411500_w3kqh) {
        g_qh_newvertex_list_14d411508_w3kqh = vertex;
    }
    vertex->id = g_qh_num_vertices_14d411540_w3kqh++;
    vertex->point = point;
    if (g_qh_IStracing_14d410b54_w3kqh >= 4) {
        qh_fprintf_1401DBCB0_w3kqh(
            g_qh_fout_14d4114a8_w3kqh,
            "qh_newvertex: vertex p%d (v%d) created\n",
            qh_pointid_14057D980_w3kqh(point),
            vertex->id);
    }
    return vertex;
}

// @decomp va=0x140571270 size=301 status=cleaned symbol=qh_collectzero_or_print_w3k
extern "C" DECOMP_NOINLINE void qh_collectzero_or_print_w3k(void* ctx, void* cmp, void* a, void* b, s32 c) {
    setT* tmp = qh_findbestlower_or_facet_140568ED0_w3kqh(a, b, c);
    qh_qsort_1411AC6DC_w3kqh(cmp, ctx);
    if (!tmp) {
        return;
    }
    vertexT* v;
    for (setelem_t* vp = &tmp->e[0]; (v = static_cast<vertexT*>((vp++)->p)) != nullptr; ) {
        qh_process_vertex_140571120_w3kqh(ctx, v);
    }
    setT* top = qh_settemppop_140584780_w3kqh();
    if (top != tmp) {
        qh_setfree_err_140584840_w3kqh(top);
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
            tmp,
            qh_setsize_1405845C0_w3kqh(tmp),
            qh_setsize_1405845C0_w3kqh(g_qh_TEMPset_14d4116c8_w3kqh) + 1,
            top,
            qh_setsize_1405845C0_w3kqh(top));
        qh_errexit_140588280_w3kqh(5, nullptr, nullptr);
    }
    s32 insize = tmp->maxsize * 8 + 0x10;
    if (insize <= g_qh_mem_SHORTsize_14d411690_w3kqh) {
        g_qh_mem_freeshort_14d4116ec_w3kqh++;
        void** freelistp = &g_qh_mem_freelists_14d411698_w3kqh[g_qh_mem_indextable_14d4116a8_w3kqh[insize]];
        *reinterpret_cast<void**>(tmp) = *freelistp;
        *freelistp = tmp;
    } else {
        qh_memfree_140572B40_w3kqh(tmp, insize);
    }
}
