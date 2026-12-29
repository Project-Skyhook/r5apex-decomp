// Physics (QHull): qh_errexit — reports hull error diagnostics and aborts QHull execution.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>

extern "C"
{
    extern void* qh_ferr;
    extern int qh_error_14D411630, qh_finished_14D4115B4, qh_time_14D411544;
    extern int qh_last_14D411554, qh_merges_14D411C90, qh_postmerging, qh_force_14D410B2C;
    extern int qh_hull_dim, qh_count_14D411C70, qh_flag_14D410C68, qh_flag_14D410BEC, qh_stat_14D412754;
    extern int qh_PREmerge_14D410BC0, qh_MERGEexact_14D410B78, qh_DELAUNAY, qh_scale_14D410CB8;
    extern int qh_ATinfinity, qh_noerrexit_14D411594;
    extern double qh_bound_14D411560, qh_MAXabs_coord, qh_DISTround;
    extern char qh_input_14D410E5C[], qh_command_14D410D5C[], qh_version_14171F240[], qh_options_14D410F5C[];
    extern byte qh_jmpbuf_14D411240[];
    int qh_fprintf(void*, const char*, ...);
    void QHullPrint_14058a1c0(const char*, ...);
    void PrintError_140588570(const char*, void*, void*, void*, void*);
    void qh_produce_output();
    void PrintSummary_14055A920(void*);
    void GatherStats_1405872B0();
    void PrintStats_140587980(void*, const char*);
    void MemoryStats_140572C80(void*);
    void PrintStat_140587C80(void*, int, int*);
    void qh_printhelp_singular(void*);
    __declspec(noreturn) void Exit_1411BF4C8(int);
    __declspec(noreturn) void LongJump_14119E7D0(void*, int);
}

// @decomp va=0x140588280 symbol=QHullError_140588280 status=cleaned name=qh_errexit subsys=physics
extern "C" DECOMP_NOINLINE __declspec(noreturn) void QHullError_140588280(int code, void* facet, void* ridge)
{
    if (qh_ferr)
    {
        if (qh_error_14D411630)
        {
            QHullPrint_14058a1c0("\nqhull error while processing previous error.  Exit program\n");
            Exit_1411BF4C8(1);
        }
        qh_error_14D411630 = 1;
        if (!qh_finished_14D4115B4)
            qh_time_14D411544 = 1 - qh_time_14D411544;
        PrintError_140588570("ERRONEOUS", facet, nullptr, ridge, nullptr);
        QHullPrint_14058a1c0("\nWhile executing: %s | %s\n", qh_input_14D410E5C, qh_command_14D410D5C);
        QHullPrint_14058a1c0("Options selected for %s:\n%s\n", qh_version_14171F240, qh_options_14D410F5C);
        if (qh_last_14D411554 >= 0)
        {
            QHullPrint_14058a1c0("Last point added to hull was p%d.", qh_last_14D411554);
            if (qh_merges_14D411C90)
                QHullPrint_14058a1c0("  Last merge was #%d.", qh_merges_14D411C90);
            if (qh_finished_14D4115B4)
                QHullPrint_14058a1c0("\nQhull has finished constructing the hull.");
            else if (qh_postmerging)
                QHullPrint_14058a1c0("\nQhull has started post-merging.");
            QHullPrint_14058a1c0("\n");
        }
        if (qh_force_14D410B2C && (qh_finished_14D4115B4 || (!facet && !ridge)))
            qh_produce_output();
        else
        {
            if (code != 2 && qh_count_14D411C70 > qh_hull_dim + 1)
            {
                QHullPrint_14058a1c0("\nAt error exit:\n");
                PrintSummary_14055A920(qh_ferr);
                if (qh_flag_14D410C68)
                {
                    GatherStats_1405872B0();
                    PrintStats_140587980(qh_ferr, "at error exit");
                    MemoryStats_140572C80(qh_ferr);
                }
            }
            if (qh_flag_14D410BEC)
                PrintStat_140587C80(qh_ferr, qh_stat_14D412754, nullptr);
        }
        if (!code)
            code = 5;
        else if (code == 2)
            qh_printhelp_singular(qh_ferr);
        else if (code == 3 && !qh_PREmerge_14D410BC0)
        {
            void* fp = qh_ferr;
            if (qh_MERGEexact_14D410B78 || qh_bound_14D411560 < DBL_MAX / 2)
                qh_fprintf(fp, "\nA Qhull error has occurred.  Qhull should have corrected the above\nprecision error.  Please send the input and all of the output to\nqhull_bug@geom.umn.edu\n");
            else
            {
                qh_fprintf(fp, "\nPrecision problems were detected during construction of the convex hull.\nThis occurs because convex hull algorithms assume that calculations are\nexact, but floating-point arithmetic has roundoff errors.\n\nTo correct for precision problems, do not use 'Q0'.  By default, Qhull\nselects 'C-0' or 'Qx' and merges non-convex facets.  With option 'QJ',\nQhull joggles the input to prevent precision problems.  See \"Imprecision\nin Qhull\" (qh-impre.htm).\n\nIf you use 'Q0', the output may include\ncoplanar ridges, concave ridges, and flipped facets.  In 4-d and higher,\nQhull may produce a ridge with four neighbors or two facets with the same \nvertices.  Qhull reports these events when they occur.  It stops when a\nconcave ridge, flipped facet, or duplicate facet occurs.\n");
                if (qh_DELAUNAY && !qh_scale_14D410CB8 && qh_MAXabs_coord > 10000.0)
                    qh_fprintf(fp, "\nWhen computing the Delaunay triangulation of coordinates > 1.0,\n"
                           "  - use 'Qbb' to scale the last coordinate to [0,m] (max previous coordinate)\n");
                if (qh_DELAUNAY && !qh_ATinfinity)
                    qh_fprintf(fp, "When computing the Delaunay triangulation:\n"
                           "  - use 'Qz' to add a point at-infinity.  This reduces precision problems.\n");
                qh_fprintf(fp, "\nIf you need triangular output:\n"
                           "  - use option 'QJ' to joggle the input points and remove precision errors\n"
                           "  - or use option 'Ft' instead of 'Q0'.  It triangulates non-simplicial\n"
                           "    facets with added points.\n\nIf you must use 'Q0',\ntry one or more of the following options.  They can not guarantee an output.\n"
                           "  - use 'QbB' to scale the input to a cube.\n"
                           "  - use 'Po' to produce output and prevent partitioning for flipped facets\n"
                           "  - use 'V0' to set min. distance to visible facet as 0 instead of roundoff\n"
                           "  - use 'En' to specify a maximum roundoff error less than %2.2g.\n"
                           "  - options 'Qf', 'Qbb', and 'QR0' may also help\n", qh_DISTround);
                qh_fprintf(fp, "\nTo guarantee simplicial output:\n"
                           "  - use option 'QJ' to joggle the input points and remove precision errors\n"
                           "  - use option 'Ft' to triangulate the output by adding points\n"
                           "  - use exact arithmetic (see \"Imprecision in Qhull\", qh-impre.htm)\n");
            }
        }
        if (qh_noerrexit_14D411594)
        {
            QHullPrint_14058a1c0("qhull error while ending program.  Exit program\n");
            Exit_1411BF4C8(1);
        }
    }
    qh_noerrexit_14D411594 = 1;
    LongJump_14119E7D0(qh_jmpbuf_14D411240, code);
}
