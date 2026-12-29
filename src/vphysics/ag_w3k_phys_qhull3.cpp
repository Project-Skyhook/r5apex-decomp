// vphysics / qhull: vertex and vertex-set printing helpers.
#include "tier0/platform.h"

namespace QHull3W3K {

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
    u8 pad00[0x10];
    double* point;    // 0x10
    setT* neighbors;  // 0x18
    u8 pad20[0x04];
    u32 id : 24;      // 0x24
    u32 flags : 8;
};

struct facetT {
    u8 pad00[0x6C];
    s32 id;           // 0x6C
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kqh3(void* fp, const char* fmt, ...);
s32 __fastcall qh_pointid_14057D980_w3kqh3(double* point);
void __fastcall qh_qsort_1411AC6DC_w3kqh3(void* cmp, void* fp);

extern s32 g_qh_hull_dim_14d410d30_w3kqh3;
extern s32 g_qh_num_points_14d410d38_w3kqh3;
extern double* g_qh_first_point_14d410d40_w3kqh3;
extern double* g_qh_interior_point_14d4114b0_w3kqh3;
extern setT* g_qh_other_points_14d4115f0_w3kqh3;
}

} // namespace QHull3W3K

using namespace QHull3W3K;

// @decomp va=0x1405713a0 size=330 status=cleaned symbol=qh_printvertices_w3k
extern "C" DECOMP_NOINLINE void qh_printvertices_w3k(void* fp, void* cmp, setT* vertices) {
    if (!fp) {
        return;
    }
    qh_qsort_1411AC6DC_w3kqh3(cmp, fp);
    if (vertices) {
        setelem_t* vp = &vertices->e[0];
        vertexT* v;
        while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
            double* point = v->point;
            s32 id;
            if (!point) {
                id = -3;
            } else if (point == g_qh_interior_point_14d4114b0_w3kqh3) {
                id = -2;
            } else if (point >= g_qh_first_point_14d410d40_w3kqh3 &&
                       point < g_qh_first_point_14d410d40_w3kqh3 +
                               g_qh_num_points_14d410d38_w3kqh3 * g_qh_hull_dim_14d410d30_w3kqh3) {
                id = static_cast<s32>(point - g_qh_first_point_14d410d40_w3kqh3) / g_qh_hull_dim_14d410d30_w3kqh3;
            } else {
                setT* other = g_qh_other_points_14d4115f0_w3kqh3;
                s32 rawSize = other->e[other->maxsize].i;
                s32 count = rawSize ? rawSize - 1 : other->maxsize;
                s32 idx = -1;
                if (count <= other->maxsize) {
                    setelem_t* elemp = &other->e[0];
                    for (s32 i = 0; i < count; ++i) {
                        if ((elemp++)->p == point) {
                            idx = i;
                            break;
                        }
                    }
                }
                id = (idx != -1) ? (idx + g_qh_num_points_14d410d38_w3kqh3) : -1;
            }
            qh_fprintf_1401DBCB0_w3kqh3(fp, " p%d (v%d)", id, v->id);
        }
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
}

// @decomp va=0x140571120 size=336 status=cleaned symbol=qh_printvertex_w3k
extern "C" DECOMP_NOINLINE void qh_printvertex_w3k(void* fp, vertexT* vertex) {
    if (!fp) {
        return;
    }
    if (!vertex) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, "  NULLvertex\n");
        return;
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "- p%d (v%d):", qh_pointid_14057D980_w3kqh3(vertex->point), vertex->id);
    if (vertex->point) {
        double* p = vertex->point;
        s32 k = g_qh_hull_dim_14d410d30_w3kqh3;
        while (k--) {
            double val = *p++;
            qh_fprintf_1401DBCB0_w3kqh3(fp, " %5.2g", val);
        }
    }
    if (vertex->flags & 0x08) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, " deleted");
    }
    if (vertex->flags & 0x04) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, " ridgedeleted");
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
    if (vertex->neighbors) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, "  neighbors:");
        if (vertex->neighbors) {
            setelem_t* fpElem = &vertex->neighbors->e[0];
            facetT* f;
            while ((f = static_cast<facetT*>((fpElem++)->p)) != nullptr) {
                qh_fprintf_1401DBCB0_w3kqh3(fp, " f%d", f->id);
            }
        }
        qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
    }
}
