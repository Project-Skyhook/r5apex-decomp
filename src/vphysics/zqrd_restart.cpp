// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <setjmp.h>
#include <string.h>

extern "C"
{
    extern jmp_buf qh_jmpbuf_14D411370;
    extern int qh_allow_14D411548, qh_restarts_14D411BF8, qh_flag_14D411630, qh_stop_14D410CCC;
    extern int qh_rerun_14D410CAC, qh_run_14D41154C, qh_optlen_14D411160, qh_line_14D41115C;
    extern double qh_joggle_14D411560, qh_maxjoggle_14D411C00, qh_tracedist_14D410CE8;
    extern char qh_options_14D410F5C[512];
    extern int qh_tracept_14D410CE0, qh_level_14D410CDC, qh_IStracing, qh_tracemerge_14D410CF0, qh_trace_14D410CD8;
    extern int qhmem_trace, qh_merging_14D410B80;
    extern void *qh_list_14D4114C8, *qh_ferr;
    void FreeBuild_140561EA0(int);
    void JoggleInput_14055F1E0();
    void InitBuild_140581460();
    void qh_buildhull();
    void Check_14057E7D0(void*, int);
    int qh_fprintf(void*, const char*, ...);
    int Format_1401DBD00(char*, const char*, ...);
    __declspec(noreturn) void QHullError_140588280(int, void*, void*);
}

static FORCEINLINE int Length(const char* text)
{
    return *text ? int(strlen(text)) : 0;
}

static FORCEINLINE void RecordRun()
{
    char buffer[200];
    Format_1401DBD00(buffer, "  %s", "_run");
    Format_1401DBD00(buffer + Length(buffer), " %d", qh_run_14D41154C);
    int length = Length(buffer);
    qh_line_14D41115C += length;
    int left = 511 - length;
    if (left < 0)
        left = 0;
    if (qh_line_14D41115C >= 80 && left > 0)
    {
        qh_line_14D41115C = length;
        strncat(qh_options_14D410F5C, "\n", left);
        --left;
    }
    strncat(qh_options_14D410F5C, buffer, left);
}

// @decomp va=0x1405587c0 symbol=qh_build_withrestart status=cleaned name=qh_build_withrestart subsys=physics
extern "C" DECOMP_NOINLINE void qh_build_withrestart()
{
    qh_allow_14D411548 = 1;
    for (;;)
    {
        int restart = setjmp(qh_jmpbuf_14D411370);
        if (restart)
        {
            ++qh_restarts_14D411BF8;
            if (qh_joggle_14D411560 > qh_maxjoggle_14D411C00)
                qh_maxjoggle_14D411C00 = qh_joggle_14D411560;
            qh_flag_14D411630 = 0;
            qh_stop_14D410CCC = 1;
        }
        if (!qh_rerun_14D410CAC && qh_joggle_14D411560 < DBL_MAX/2)
        {
            if (qh_run_14D41154C > 100)
            {
                qh_fprintf(qh_ferr, "\nqhull precision error: %d attempts to construct a convex hull\n        with joggled input.  Increase joggle above 'QJ%2.2g'\n\tor modify qh_JOGGLE... parameters in user.h\n", qh_run_14D41154C, qh_joggle_14D411560);
                QHullError_140588280(5, nullptr, nullptr);
            }
            if (qh_run_14D41154C && !restart)
                break;
        }
        else if (qh_run_14D41154C && qh_run_14D41154C >= qh_rerun_14D410CAC)
            break;
        qh_stop_14D410CCC = 0;
        FreeBuild_140561EA0(1);
        ++qh_run_14D41154C;
        if (!qh_optlen_14D411160)
            qh_optlen_14D411160 = Length(qh_options_14D410F5C);
        else
        {
            qh_options_14D410F5C[qh_optlen_14D411160] = 0;
            qh_line_14D41115C = 80;
        }
        RecordRun();
        if (qh_run_14D41154C == qh_rerun_14D410CAC)
        {
            qh_IStracing = qh_level_14D410CDC;
            if (qh_tracept_14D410CE0 != -1 || qh_tracedist_14D410CE8 < DBL_MAX/2 || qh_tracemerge_14D410CF0)
            {
                qh_trace_14D410CD8 = qh_IStracing ? qh_IStracing : 3;
                qh_IStracing = 0;
            }
            qhmem_trace = qh_IStracing;
        }
        if (qh_joggle_14D411560 < DBL_MAX/2)
            JoggleInput_14055F1E0();
        InitBuild_140581460();
        qh_buildhull();
        if (qh_joggle_14D411560 < DBL_MAX/2 && !qh_merging_14D410B80)
            Check_14057E7D0(qh_list_14D4114C8, 0);
    }
    qh_allow_14D411548 = 0;
}
