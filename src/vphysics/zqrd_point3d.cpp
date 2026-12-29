// Physics (QHull): prints 3D coordinates of a hull point.
#include "tier0/platform.h"

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_hull_dim, qh_DROPdim;
extern "C" int PointId_14057D980(double*);

// @decomp va=0x140570350 symbol=PrintPoint3D_140570350 status=cleaned name=PrintPoint3D subsys=physics
extern "C" DECOMP_NOINLINE void PrintPoint3D_140570350(void* fp, double* point)
{
    double coords[4];
    int count = 0;
    for (int i = 0; i < qh_hull_dim; ++i)
    {
        if (qh_hull_dim == 4)
        {
            if (i != qh_DROPdim)
                coords[count++] = point[i];
        }
        else if (i == qh_DROPdim)
            coords[count++] = 0.0;
        else
            coords[count++] = point[i];
    }
    while (count < 3)
        coords[count++] = 0.0;
    for (int i = 0; i < 3; ++i)
        qh_fprintf(fp, "%8.4g ", coords[i]);
    qh_fprintf(fp, " # p%d\n", PointId_14057D980(point));
}
