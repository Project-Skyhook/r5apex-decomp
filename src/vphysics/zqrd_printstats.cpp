// Physics (QHull): prints summary statistics for a hull run.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>

extern "C"
{
    int qh_fprintf(void*, const char*, ...);
    double Sqrt_1411CE2F8(double);
    void PrintStat_140587C80(void*, int, int*);
    extern int qh_num_points, qh_num_vertices, qh_hull_dim;
    extern int qh_numstats_14D412750, qh_samples_14D411BA0, qh_samples_14D411BC8;
    extern double qh_moments_14D411BA8[2], qh_moments_14D411AD8[2];
    extern char qh_input_14D410E5C[], qh_command_14D410D5C[], qh_version_14171F240[], qh_options_14D410F5C[];
    extern double qh_MAXabs_coord, qh_DISTround, qh_ANGLEround, qh_MINoutside, qh_MINvisible, qh_MAXcoplanar;
    extern double qh_width_14D411220, qh_NEARinside, qh_premerge_cos, qh_postmerge_cos;
    extern int qh_keep_14D410D2C, qh_PREmerge_14D410BC0, qh_POSTmerge_14D410BBC;
    extern double qh_premerge_centrum, qh_postmerge_centrum, qh_merge_14D411210, qh_min_14D4111D8;
    extern double* qh_buffer_14D411200;
}

static FORCEINLINE void FinishDeviation(double* moments, int samples)
{
    double mean = moments[0] / samples;
    moments[1] = Sqrt_1411CE2F8(moments[1] / samples - mean * mean);
}

// @decomp va=0x140587980 symbol=PrintStats_140587980 status=cleaned name=PrintStats subsys=physics
extern "C" DECOMP_NOINLINE void PrintStats_140587980(void* fp, const char* message)
{
    if (!fp)
        return;
    if (qh_num_points != qh_num_vertices)
        qh_moments_14D411BA8[0] = qh_moments_14D411BA8[1] = 0.0;
    else
        FinishDeviation(qh_moments_14D411BA8, qh_samples_14D411BA0);
    FinishDeviation(qh_moments_14D411AD8, qh_samples_14D411BC8);
    qh_fprintf(fp, "\n%s\n qhull invoked by: %s | %s\n%s with options:\n%s\n", message, qh_input_14D410E5C, qh_command_14D410D5C, qh_version_14171F240, qh_options_14D410F5C);
    qh_fprintf(fp, "\nprecision constants:\n %6.2g max. abs. coordinate in the (transformed) input ('Qbd:n')\n %6.2g max. roundoff error for distance computation ('En')\n %6.2g max. roundoff error for angle computations\n %6.2g min. distance for outside points ('Wn')\n %6.2g min. distance for visible facets ('Vn')\n %6.2g max. distance for coplanar facets ('Un')\n %6.2g max. facet width for recomputing centrum and area\n",
               qh_MAXabs_coord, qh_DISTround, qh_ANGLEround, qh_MINoutside, qh_MINvisible, qh_MAXcoplanar, qh_width_14D411220);
    if (qh_keep_14D410D2C)
        qh_fprintf(fp, " %6.2g max. distance for near-inside points\n", qh_NEARinside);
    if (qh_premerge_cos < DBL_MAX / 2)
        qh_fprintf(fp, " %6.2g max. cosine for pre-merge angle\n", qh_premerge_cos);
    if (qh_PREmerge_14D410BC0)
        qh_fprintf(fp, " %6.2g radius of pre-merge centrum\n", qh_premerge_centrum);
    if (qh_postmerge_cos < DBL_MAX / 2)
        qh_fprintf(fp, " %6.2g max. cosine for post-merge angle\n", qh_postmerge_cos);
    if (qh_POSTmerge_14D410BBC)
        qh_fprintf(fp, " %6.2g radius of post-merge centrum\n", qh_postmerge_centrum);
    qh_fprintf(fp, " %6.2g max. distance for merging two simplicial facets\n %6.2g max. roundoff error for arithmetic operations\n %6.2g min. denominator for divisions\n  zero diagonal for Gauss: ", qh_merge_14D411210, DBL_EPSILON, qh_min_14D4111D8);
    for (int i = 0; i < qh_hull_dim; ++i)
        qh_fprintf(fp, "%6.2e ", qh_buffer_14D411200[i]);
    qh_fprintf(fp, "\n\n");
    int next = 0;
    while (next < qh_numstats_14D412750)
        PrintStat_140587C80(fp, next, &next);
}
