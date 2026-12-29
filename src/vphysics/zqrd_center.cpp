// Physics (QHull): prints the computed center coordinates of a facet.
#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte pad[0x18];
    double* normal;
    byte pad20[8];
    double* center;
    byte pad30[0x10];
    void* vertices;
    byte pad48[0x24];
    int id;
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_center_type, qh_hull_dim, qh_ATinfinity, qh_DELAUNAY;
extern "C" double* FacetCenter_14055ED80(void*);
extern "C" double* Centrum_14055CA80(Facet*);
}

// @decomp va=0x14056ba40 symbol=PrintCenter_14056BA40 status=cleaned name=PrintCenter subsys=physics
extern "C" DECOMP_NOINLINE void PrintCenter_14056BA40(void* fp, int format, const char* prefix, Facet* facet)
{
    if (!fp || (qh_center_type != 1 && qh_center_type != 2))
        return;
    if (prefix)
        qh_fprintf(fp, prefix, facet->id);
    int dim;
    if (qh_center_type == 1)
    {
        dim = qh_hull_dim - 1;
        if (facet->normal && (facet->flags & 0x10000) && qh_ATinfinity)
        {
            for (int i = 0; i < dim; ++i)
                qh_fprintf(fp, "%6.16g ", -10.101);
        }
        else
        {
            if (!facet->center)
                facet->center = FacetCenter_14055ED80(facet->vertices);
            for (int i = 0; i < dim; ++i)
                qh_fprintf(fp, "%6.16g ", facet->center[i]);
        }
    }
    else
    {
        dim = qh_hull_dim;
        if (format == 24 && qh_DELAUNAY)
            --dim;
        if (!facet->center)
            facet->center = Centrum_14055CA80(facet);
        for (int i = 0; i < dim; ++i)
            qh_fprintf(fp, "%6.16g ", facet->center[i]);
    }
    if (format == 7 && dim == 2)
        qh_fprintf(fp, " 0\n");
    else
        qh_fprintf(fp, "\n");
}
