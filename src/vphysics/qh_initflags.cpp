// Parse the Qhull options used by the convex hull builder.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include <stddef.h>
#include <string.h>

extern "C" {
int qh_fprintf_1401DBCB0(void* fp, const char* fmt, ...);
int qh_sprintf_1401DBD00(char* buf, const char* fmt, ...);
__declspec(noreturn) void qh_errexit_140588280(int exitcode, void* facet, void* ridge);
void* qh_calloc_140589CE0(int count, int size);
int qh_fprintf_err_14058A1C0(const char* fmt, ...);
long qh_strtol_1411ADE3C(const char* s, char** endp, int base);
double qh_strtod_1411B2848(const char* s, char** endp);
int qh_isdigit_1411BADD8(int c);
int qh_toupper_1411BC5D8(int c);
char* qh_strncpy_1411BD6D0(char* dst, const char* src, size_t n);
char* qh_strncat_1411C1A80(char* dst, const char* src, size_t n);
void* qh_fopen_1411C3528(const char* path, const char* mode, int share);

// Qhull option state and output streams.
extern int g_qh_14D410AE0; // ALLpoints
extern int g_qh_14D410AE4; // ANGLEmerge
extern int g_qh_14D410AE8; // APPROXhull
extern double g_qh_14D410AF0; // MINoutside / W-outside
extern int g_qh_14D410AF8; // ATinfinity
extern int g_qh_14D410AFC; // AVOIDold
extern int g_qh_14D410B00; // BESToutside
extern int g_qh_14D410B04; // CDDinput
extern int g_qh_14D410B08; // CDDoutput
extern int g_qh_14D410B0C; // CHECKfrequently
extern double g_qh_14D410B10; // premerge_cos
extern double g_qh_14D410B18; // postmerge_cos
extern int g_qh_14D410B20; // DELAUNAY
extern int g_qh_14D410B24; // DOintersections
extern int g_qh_14D410B28; // DROPdim
extern int g_qh_14D410B2C; // FORCEoutput
extern int g_qh_14D410B30; // GOODpoint
extern int g_qh_14D410B44; // GOODvertex
extern int g_qh_14D410B50; // HALFspace
extern int g_qh_14D410B54; // IStracing
extern int g_qh_14D410B58; // KEEParea
extern int g_qh_14D410B5C; // KEEPcoplanar
extern int g_qh_14D410B60; // KEEPinside
extern int g_qh_14D410B64; // KEEPmerge
extern double g_qh_14D410B68; // KEEPminArea
extern double g_qh_14D410B70; // MAXcoplanar
extern int g_qh_14D410B78; // MERGEexact
extern int g_qh_14D410B7C; // MERGEindependent
extern int g_qh_14D410B80; // MERGING
extern double g_qh_14D410B88; // premerge_centrum
extern double g_qh_14D410B90; // postmerge_centrum
extern int g_qh_14D410B98; // MERGEvertices
extern double g_qh_14D410BA0; // MINvisible
extern int g_qh_14D410BA8; // NOnearinside
extern int g_qh_14D410BAC; // NOpremerge
extern int g_qh_14D410BB0; // ONLYgood
extern int g_qh_14D410BB4; // ONLYmax
extern int g_qh_14D410BB8; // PICKfurthest
extern int g_qh_14D410BBC; // POSTmerge
extern int g_qh_14D410BC0; // PREmerge
extern int g_qh_14D410BC4; // PRINTcentrums
extern int g_qh_14D410BC8; // PRINTcoplanar
extern int g_qh_14D410BCC; // 0x14d410bcc
extern int g_qh_14D410BD0; // PRINTdots
extern int g_qh_14D410BD4; // PRINTgood
extern int g_qh_14D410BD8; // PRINTinner
extern int g_qh_14D410BDC; // PRINTneighbors
extern int g_qh_14D410BE0; // PRINTnoplanes
extern int g_qh_14D410BE4; // PRINToptions1st
extern int g_qh_14D410BE8; // PRINTouter
extern int g_qh_14D410BEC; // PRINTprecision
extern int g_qh_14D410BF0[28]; // PRINTout[28]
extern int g_qh_14D410C60; // PRINTridges
extern int g_qh_14D410C64; // PRINTspheres
extern int g_qh_14D410C68; // PRINTstatistics
extern int g_qh_14D410C6C; // PRINTsummary
extern int g_qh_14D410C70; // PRINTtransparent
extern int g_qh_14D410C78; // PROJECTdelaunay
extern int g_qh_14D410C80; // RANDOMdist
extern double g_qh_14D410C88; // RANDOMfactor
extern int g_qh_14D410CA0; // RANDOMoutside
extern int g_qh_14D410CA4; // REPORTfreq
extern int g_qh_14D410CA8; // REPORTfreq2
extern int g_qh_14D410CAC; // RERUN
extern int g_qh_14D410CB0; // ROTATErandom
extern int g_qh_14D410CB4; // SCALEinput
extern int g_qh_14D410CB8; // SCALElast
extern int g_qh_14D410CBC; // SETroundoff
extern int g_qh_14D410CC0; // SKIPcheckmax
extern int g_qh_14D410CC4; // SKIPconvex
extern int g_qh_14D410CCC; // STOPcone
extern int g_qh_14D410CD0; // STOPpoint
extern int g_qh_14D410CD4; // TESTvneighbors
extern int g_qh_14D410CF4; // UPPERdelaunay
extern int g_qh_14D410CF8; // VERIFYoutput
extern int g_qh_14D410CFC; // VIRTUALmemory
extern int g_qh_14D410D00; // VORONOI
extern int g_qh_14D410CE0; // TRACEpoint
extern double g_qh_14D410CE8; // WIDEtrace
extern int g_qh_14D410CF0; // TRACEmerge
extern char* g_qh_14D410D18; // feasible_string
extern int g_qh_14D410D28; // GETarea
extern char g_qh_14D410D5C[256]; // qhull_command
extern char g_qh_14D410F5C[512]; // qhull_options
extern int g_qh_14D41115C; // qhull_optionlen
extern double g_qh_14D4111A8; // DISTround
extern void* g_qh_14D4114A0; // fout
extern void* g_qh_14D4114A8; // ferr
extern double g_qh_14D411560; // JOGGLEmax
extern void* g_qh_14D4116D0; // stdout/output
}

static DECOMP_NOINLINE void qh_appendprint_140561A70(int format)
{
    for (int i = 0; i < 28; i++)
    {
        if (g_qh_14D410BF0[i] == format)
            return;
        if (!g_qh_14D410BF0[i])
        {
            g_qh_14D410BF0[i] = format;
            return;
        }
    }
}
static DECOMP_NOINLINE void qh_option_140567220(const char* option, int* i, double* r)
{
    char buf[200];
    qh_sprintf_1401DBD00(buf, "  %s", option);
    if (i)
        qh_sprintf_1401DBD00(buf + (buf[0] ? (int)strlen(buf) : 0), " %d", *i);
    if (r)
        qh_sprintf_1401DBD00(buf + (buf[0] ? (int)strlen(buf) : 0), " %2.2g", *r);
    int len = buf[0] ? (int)strlen(buf) : 0;
    g_qh_14D41115C += len;
    int maxlen = 511 - len;
    if (maxlen < 0)
        maxlen = 0;
    if (g_qh_14D41115C >= 80 && maxlen > 0)
    {
        g_qh_14D41115C = len;
        qh_strncat_1411C1A80(g_qh_14D410F5C, "\n", (size_t)maxlen);
        maxlen--;
    }
    qh_strncat_1411C1A80(g_qh_14D410F5C, buf, (size_t)maxlen);
}
#define qh_isspace(c) (((c) >= 9 && (c) <= 13) || (c) == 32)

static FORCEINLINE void qh_append_option_str(const char* name, char* string)
{
    qh_sprintf_1401DBD00(string, "  %s", name);
    int slen = string[0] ? (int)strlen(string) : 0;
    g_qh_14D41115C += slen;
    int maxlen = 511 - slen;
    if (maxlen < 0)
        maxlen = 0;
    if (g_qh_14D41115C >= 80 && maxlen > 0)
    {
        g_qh_14D41115C = slen;
        qh_strncat_1411C1A80(g_qh_14D410F5C, "\n", (size_t)maxlen);
        maxlen--;
    }
    qh_strncat_1411C1A80(g_qh_14D410F5C, string, (size_t)maxlen);
}

static FORCEINLINE void qh_append_print_inline(int format)
{
    for (int k = 0; k < 28; k++)
    {
        if (g_qh_14D410BF0[k] == format)
            break;
        if (!g_qh_14D410BF0[k])
        {
            g_qh_14D410BF0[k] = format;
            break;
        }
    }
}

static FORCEINLINE int qh_strtol_ws(char* s, char** endp)
{
    int i = (int)qh_strtol_1411ADE3C(s, endp, 10);
    if (s < *endp && (*endp)[-1] == ' ')
        (*endp)--;
    return i;
}

static FORCEINLINE double qh_strtod_ws(char* s, char** endp)
{
    double r = qh_strtod_1411B2848(s, endp);
    if (s < *endp && (*endp)[-1] == ' ')
        (*endp)--;
    return r;
}

// @decomp va=0x140562c40 symbol=qh_initflags status=cleaned name=qh_initflags subsys=physics
extern "C" DECOMP_NOINLINE void qh_initflags(char* command)
{
    char* s;
    char* t;
    char* prev_s;
    char* start;
    char key;
    int i;
    int num;
    int isgeom = 0;
    int quoted;
    double r;
    // The hull builder supplies a short command containing the precision and merge settings.
    char string[200];
    char filename[500];

    s = command;
    if (s != g_qh_14D410D5C)
    {
        g_qh_14D410D5C[0] = '\0';
        qh_strncat_1411C1A80(g_qh_14D410D5C, s, 255);
    }
    while (*s && !qh_isspace(*s))
        s++;

    while (*s)
    {
        while (*s && qh_isspace(*s))
            s++;
        if (*s == '-')
            s++;
        if (!*s)
            break;
        prev_s = s;
        switch (*s++)
        {
        case 'd':
            qh_append_option_str("delaunay", string);
            g_qh_14D410B20 = 1;
            break;
        case 'f':
            qh_append_option_str("facets", string);
            qh_append_print_inline(5);
            break;
        case 'i':
            qh_append_option_str("incidence", string);
            qh_append_print_inline(13);
            break;
        case 'm':
            qh_append_option_str("mathematica", string);
            qh_append_print_inline(14);
            break;
        case 'n':
            qh_append_option_str("normals", string);
            qh_append_print_inline(11);
            break;
        case 'o':
            qh_append_option_str("offFile", string);
            qh_append_print_inline(16);
            break;
        case 'p':
            qh_append_option_str("points", string);
            qh_append_print_inline(20);
            break;
        case 's':
            qh_append_option_str("summary", string);
            g_qh_14D410C6C = 1;
            break;
        case 'v':
            qh_append_option_str("voronoi", string);
            g_qh_14D410D00 = 1;
            g_qh_14D410B20 = 1;
            break;
        case 'A':
            if (!qh_isdigit_1411BADD8(*s) && *s != '.' && *s != '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: no maximum cosine angle given for option 'An'.  Ignored.\n");
            }
            else
            {
                if (*s == '-')
                {
                    g_qh_14D410B10 = -qh_strtod_ws(s, &s);
                    qh_option_140567220("Angle-premerge-", NULL, &g_qh_14D410B10);
                    g_qh_14D410BC0 = 1;
                }
                else
                {
                    g_qh_14D410B18 = qh_strtod_ws(s, &s);
                    qh_option_140567220("Angle-postmerge", NULL, &g_qh_14D410B18);
                    g_qh_14D410BBC = 1;
                }
                g_qh_14D410B80 = 1;
            }
            break;
        case 'C':
            if (!qh_isdigit_1411BADD8(*s) && *s != '.' && *s != '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: no centrum radius given for option 'Cn'.  Ignored.\n");
            }
            else
            {
                if (*s == '-')
                {
                    g_qh_14D410B88 = -qh_strtod_ws(s, &s);
                    qh_option_140567220("Centrum-premerge-", NULL, &g_qh_14D410B88);
                    g_qh_14D410BC0 = 1;
                }
                else
                {
                    g_qh_14D410B90 = qh_strtod_ws(s, &s);
                    qh_option_140567220("Centrum-postmerge", NULL, &g_qh_14D410B90);
                    g_qh_14D410BBC = 1;
                }
                g_qh_14D410B80 = 1;
            }
            break;
        case 'E':
            if (*s == '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: negative maximum roundoff given for option 'An'.  Ignored.\n");
            }
            else if (!qh_isdigit_1411BADD8(*s))
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: no maximum roundoff given for option 'En'.  Ignored.\n");
            }
            else
            {
                g_qh_14D4111A8 = qh_strtod_ws(s, &s);
                qh_option_140567220("Distance-roundoff", NULL, &g_qh_14D4111A8);
                g_qh_14D410CBC = 1;
            }
            break;
        case 'H':
            g_qh_14D410B50 = 1;
            start = s;
            qh_strtod_ws(s, &t);
            while (t > s)
            {
                if (*t && !qh_isspace(*t))
                {
                    if (*t == ',')
                        t++;
                    else
                        qh_fprintf_err_14058A1C0("qhull warning: origin for Halfspace intersection should be 'Hn,n,n,...'\n");
                }
                s = t;
                qh_strtod_ws(s, &t);
            }
            if (start < t)
            {
                g_qh_14D410D18 = (char*)qh_calloc_140589CE0((int)(t - start + 1), 1);
                if (!g_qh_14D410D18)
                {
                    qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull error: insufficient memory for 'Hn,n,n'\n");
                    qh_errexit_140588280(4, NULL, NULL);
                }
                qh_strncpy_1411BD6D0(g_qh_14D410D18, start, (size_t)(t - start));
                qh_option_140567220("Halfspace-about", NULL, NULL);
                qh_option_140567220(g_qh_14D410D18, NULL, NULL);
            }
            else
            {
                qh_option_140567220("Halfspace", NULL, NULL);
            }
            break;
        case 'R':
            if (!qh_isdigit_1411BADD8(*s))
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: missing random perturbation for option 'Rn'.  Ignored\n");
            }
            else
            {
                g_qh_14D410C88 = qh_strtod_ws(s, &s);
                qh_option_140567220("Random_perturb", NULL, &g_qh_14D410C88);
                g_qh_14D410C80 = 1;
            }
            break;
        case 'V':
            if (!qh_isdigit_1411BADD8(*s) && *s != '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: missing visible distance for option 'Vn'.  Ignored\n");
            }
            else
            {
                g_qh_14D410BA0 = qh_strtod_ws(s, &s);
                qh_option_140567220("Visible", NULL, &g_qh_14D410BA0);
            }
            break;
        case 'U':
            if (!qh_isdigit_1411BADD8(*s) && *s != '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: missing coplanar distance for option 'Un'.  Ignored\n");
            }
            else
            {
                g_qh_14D410B70 = qh_strtod_ws(s, &s);
                qh_option_140567220("U-coplanar", NULL, &g_qh_14D410B70);
            }
            break;
        case 'W':
            if (*s == '-')
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: negative outside width for option 'Wn'.  Ignored.\n");
            }
            else if (!qh_isdigit_1411BADD8(*s))
            {
                qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qhull warning: missing outside width for option 'Wn'.  Ignored\n");
            }
            else
            {
                g_qh_14D410AF0 = qh_strtod_ws(s, &s);
                qh_option_140567220("W-outside", NULL, &g_qh_14D410AF0);
                g_qh_14D410AE8 = 1;
            }
            break;
        case 'F':
            while (*s && !qh_isspace(*s))
            {
                switch (*s++)
                {
                case 'a':
                    qh_option_140567220("Farea", NULL, NULL);
                    qh_appendprint_140561A70(1);
                    g_qh_14D410D28 = 1;
                    break;
                case 'A':
                    qh_option_140567220("FArea-total", NULL, NULL);
                    g_qh_14D410D28 = 1;
                    break;
                case 'c':
                    qh_option_140567220("Fcoplanars", NULL, NULL);
                    qh_appendprint_140561A70(3);
                    break;
                case 'C':
                    qh_option_140567220("FCentrums", NULL, NULL);
                    qh_appendprint_140561A70(4);
                    break;
                case 'd':
                    qh_option_140567220("Fd-cdd-in", NULL, NULL);
                    g_qh_14D410B04 = 1;
                    break;
                case 'D':
                    qh_option_140567220("FD-cdd-out", NULL, NULL);
                    g_qh_14D410B08 = 1;
                    break;
                case 'F':
                    qh_option_140567220("FFacets-xridge", NULL, NULL);
                    qh_appendprint_140561A70(6);
                    break;
                case 'i':
                    qh_option_140567220("Finner", NULL, NULL);
                    qh_appendprint_140561A70(9);
                    break;
                case 'I':
                    qh_option_140567220("FIds", NULL, NULL);
                    qh_appendprint_140561A70(8);
                    break;
                case 'm':
                    qh_option_140567220("Fmerges", NULL, NULL);
                    qh_appendprint_140561A70(15);
                    break;
                case 'n':
                    qh_option_140567220("Fneighbors", NULL, NULL);
                    qh_appendprint_140561A70(10);
                    break;
                case 'N':
                    qh_option_140567220("FNeighbors-vertex", NULL, NULL);
                    qh_appendprint_140561A70(26);
                    break;
                case 'o':
                    qh_option_140567220("Fouter", NULL, NULL);
                    qh_appendprint_140561A70(12);
                    break;
                case 'O':
                    if (g_qh_14D410BE4)
                    {
                        qh_option_140567220("FOptions", NULL, NULL);
                        qh_appendprint_140561A70(17);
                    }
                    else
                    {
                        g_qh_14D410BE4 = 1;
                    }
                    break;
                case 'p':
                    qh_option_140567220("Fpoint-intersect", NULL, NULL);
                    qh_appendprint_140561A70(18);
                    break;
                case 'P':
                    qh_option_140567220("FPoint-nearest", NULL, NULL);
                    qh_appendprint_140561A70(19);
                    break;
                case 'Q':
                    qh_option_140567220("FQhull", NULL, NULL);
                    qh_appendprint_140561A70(21);
                    break;
                case 's':
                    qh_option_140567220("Fsummary", NULL, NULL);
                    qh_appendprint_140561A70(23);
                    break;
                case 'S':
                    qh_option_140567220("FSize", NULL, NULL);
                    qh_appendprint_140561A70(22);
                    g_qh_14D410D28 = 1;
                    break;
                case 't':
                    qh_option_140567220("Ftriangles", NULL, NULL);
                    qh_appendprint_140561A70(24);
                    break;
                case 'v':
                    qh_appendprint_140561A70(25);
                    break;
                case 'V':
                    qh_option_140567220("FVertex-average", NULL, NULL);
                    qh_appendprint_140561A70(2);
                    break;
                case 'x':
                    qh_option_140567220("Fxtremes", NULL, NULL);
                    qh_appendprint_140561A70(27);
                    break;
                default:
                    s--;
                    qh_fprintf_err_14058A1C0("qhull warning: unknown 'F' output option %c, rest ignored\n", *s);
                    while (*++s && (*s < 9 || (*s > 13 && *s != 32)))
                        ;
                    break;
                }
            }
            break;
        case 'G':
            isgeom = 1;
            qh_append_print_inline(7);
            while (*s && !qh_isspace(*s))
            {
                const int gc = *s++;
                constexpr int firstGeometryOption = 'D';
                const int optionIndex = IndexOps::ThroughSimd(gc) - IndexOps::ThroughCarry(firstGeometryOption);
                switch (optionIndex)
                {
                case 'a' - firstGeometryOption:
                    qh_option_140567220("Gall-points", NULL, NULL);
                    g_qh_14D410BD0 = 1;
                    break;
                case 'c' - firstGeometryOption:
                    qh_option_140567220("Gcentrums", NULL, NULL);
                    g_qh_14D410BC4 = 1;
                    break;
                case 'h' - firstGeometryOption:
                    qh_option_140567220("Gintersections", NULL, NULL);
                    g_qh_14D410B24 = 1;
                    break;
                case 'i' - firstGeometryOption:
                    qh_option_140567220("Ginner", NULL, NULL);
                    g_qh_14D410BD8 = 1;
                    break;
                case 'n' - firstGeometryOption:
                    qh_option_140567220("Gno-planes", NULL, NULL);
                    g_qh_14D410BE0 = 1;
                    break;
                case 'o' - firstGeometryOption:
                    qh_option_140567220("Gouter", NULL, NULL);
                    g_qh_14D410BE8 = 1;
                    break;
                case 'p' - firstGeometryOption:
                    qh_option_140567220("Gpoints", NULL, NULL);
                    g_qh_14D410BC8 = 1;
                    break;
                case 'r' - firstGeometryOption:
                    qh_option_140567220("Gridges", NULL, NULL);
                    g_qh_14D410C60 = 1;
                    break;
                case 't' - firstGeometryOption:
                    qh_option_140567220("Gtransparent", NULL, NULL);
                    g_qh_14D410C70 = 1;
                    break;
                case 'v' - firstGeometryOption:
                    qh_option_140567220("Gvertices", NULL, NULL);
                    g_qh_14D410C64 = 1;
                    break;
                case 'D' - firstGeometryOption:
                    if (!qh_isdigit_1411BADD8(*s))
                    {
                        qh_fprintf_err_14058A1C0("qhull input error: missing dimension for option 'GDn'\n");
                    }
                    else
                    {
                        if (g_qh_14D410B28 >= 0)
                            qh_fprintf_err_14058A1C0("qhull warning: can only drop one dimension.  Previous 'GD%d' ignored\n", g_qh_14D410B28);
                        g_qh_14D410B28 = qh_strtol_ws(s, &s);
                        qh_option_140567220("GDrop-dim", &g_qh_14D410B28, NULL);
                    }
                    break;
                default:
                    s--;
                    qh_fprintf_err_14058A1C0("qhull warning: unknown 'G' print option %c, rest ignored\n", *s);
                    while (*++s && (*s < 9 || (*s > 13 && *s != 32)))
                        ;
                    break;
                }
            }
            break;
        case 'P':
            while (*s && !qh_isspace(*s))
            {
                switch (*s++)
                {
                case 'D':
                case 'd':
                    key = s[-1];
                    i = qh_strtol_ws(s, &s);
                    r = 0.0;
                    if (*s == ':')
                    {
                        s++;
                        r = qh_strtod_ws(s, &s);
                    }
                    if (key == 'd')
                        qh_option_140567220("Pdrop-facets-dim-less", &i, &r);
                    else
                        qh_option_140567220("PDrop-facets-dim-more", &i, &r);
                    break;
                case 'g':
                    qh_option_140567220("Pgood-facets", NULL, NULL);
                    g_qh_14D410BD4 = 1;
                    break;
                case 'G':
                    qh_option_140567220("PGood-facet-neighbors", NULL, NULL);
                    g_qh_14D410BDC = 1;
                    break;
                case 'o':
                    qh_option_140567220("Poutput-forced", NULL, NULL);
                    g_qh_14D410B2C = 1;
                    break;
                case 'p':
                    qh_option_140567220("Pprecision-ignore", NULL, NULL);
                    g_qh_14D410BEC = 0;
                    break;
                case 'A':
                    if (!qh_isdigit_1411BADD8(*s))
                    {
                        qh_fprintf_err_14058A1C0("qhull input error: missing facet count for keep area option 'PAn'\n");
                    }
                    else
                    {
                        g_qh_14D410B58 = qh_strtol_ws(s, &s);
                        qh_option_140567220("PArea-keep", &g_qh_14D410B58, NULL);
                        g_qh_14D410D28 = 1;
                    }
                    break;
                case 'F':
                    if (!qh_isdigit_1411BADD8(*s))
                    {
                        qh_fprintf_err_14058A1C0("qhull input error: missing facet area for option 'PFn'\n");
                    }
                    else
                    {
                        g_qh_14D410B68 = qh_strtod_ws(s, &s);
                        qh_option_140567220("PFacet-area-keep", NULL, &g_qh_14D410B68);
                        g_qh_14D410D28 = 1;
                    }
                    break;
                case 'M':
                    if (!qh_isdigit_1411BADD8(*s))
                    {
                        qh_fprintf_err_14058A1C0("qhull input error: missing merge count for option 'PMn'\n");
                    }
                    else
                    {
                        g_qh_14D410B64 = qh_strtol_ws(s, &s);
                        qh_option_140567220("PMerge-keep", &g_qh_14D410B64, NULL);
                    }
                    break;
                default:
                    s--;
                    qh_fprintf_err_14058A1C0("qhull warning: unknown 'P' print option %c, rest ignored\n", *s);
                    while (*++s && (*s < 9 || (*s > 13 && *s != 32)))
                        ;
                    break;
                }
            }
            break;
        case 'Q':
            num = -1;
            while (*s && !qh_isspace(*s))
            {
                const int subkey = *s++;
                constexpr int firstPrecisionOption = '0';
                const int optionIndex = IndexOps::ThroughSimd(subkey) - IndexOps::ThroughCarry(firstPrecisionOption);
                switch (optionIndex)
                {
                case 'B' - firstPrecisionOption:
                case 'b' - firstPrecisionOption:
                {
                    key = s[-1];
                    if (key == 'b' && *s == 'B')
                    {
                        s++;
                        r = 0.5;
                        g_qh_14D410CB4 = 1;
                        qh_option_140567220("QbBound-unit-box", NULL, &r);
                        break;
                    }
                    if (key == 'b' && *s == 'b')
                    {
                        s++;
                        g_qh_14D410CB8 = 1;
                        qh_option_140567220("Qbbound-last", NULL, NULL);
                        break;
                    }
                    int dim = qh_strtol_ws(s, &s);
                    double val = 0.0;
                    r = 0.0;
                    i = dim;
                    if (*s == ':')
                    {
                        s++;
                        val = qh_strtod_ws(s, &s);
                        r = val;
                        if (val == 0.0)
                        {
                            t = s;
                            while (*t && !qh_isspace(*t))
                            {
                                if (qh_toupper_1411BC5D8(*t++) == 'B' && dim == qh_strtol_ws(t, &t) && *t++ == ':' && qh_strtod_ws(t, &t) == 0.0)
                                {
                                    g_qh_14D410C78++;
                                    if (g_qh_14D410B54 >= 2)
                                        qh_fprintf_1401DBCB0(g_qh_14D4114A8, "qh_initflags: project dimension %d\n", dim);
                                    qh_option_140567220("Qb-project-dim", &i, NULL);
                                    num = dim;
                                    goto next_q;
                                }
                            }
                        }
                    }
                    if (num != dim || val != 0.0)
                    {
                        g_qh_14D410CB4 = 1;
                        if (key == 'b')
                        {
                            if (val == 0.0)
                                r = -0.5;
                            qh_option_140567220("Qbound-dim-low", &i, &r);
                        }
                        else
                        {
                            if (val == 0.0)
                                r = 0.5;
                            qh_option_140567220("QBound-dim-high", &i, &r);
                        }
                    }
                    else
                    {
                        num = -1;
                    }
                next_q:
                    break;
                }
                case 'c' - firstPrecisionOption:
                    qh_option_140567220("Qcoplanar-keep", NULL, NULL);
                    g_qh_14D410B5C = 1;
                    break;
                case 'f' - firstPrecisionOption:
                    qh_option_140567220("Qfurthest-outside", NULL, NULL);
                    g_qh_14D410B00 = 1;
                    break;
                case 'g' - firstPrecisionOption:
                    qh_option_140567220("Qgood-facets-only", NULL, NULL);
                    g_qh_14D410BB0 = 1;
                    break;
                case 'i' - firstPrecisionOption:
                    qh_option_140567220("Qinterior-keep", NULL, NULL);
                    g_qh_14D410B60 = 1;
                    break;
                case 'm' - firstPrecisionOption:
                    qh_option_140567220("Qmax-outside-only", NULL, NULL);
                    g_qh_14D410BB4 = 1;
                    break;
                case 'r' - firstPrecisionOption:
                    qh_option_140567220("Qrandom-outside", NULL, NULL);
                    g_qh_14D410CA0 = 1;
                    break;
                case 's' - firstPrecisionOption:
                    qh_option_140567220("Qsearch-initial-simplex", NULL, NULL);
                    g_qh_14D410AE0 = 1;
                    break;
                case 'u' - firstPrecisionOption:
                    qh_option_140567220("QupperDelaunay", NULL, NULL);
                    g_qh_14D410CF4 = 1;
                    break;
                case 'v' - firstPrecisionOption:
                    qh_option_140567220("Qvertex-neighbors-convex", NULL, NULL);
                    g_qh_14D410CD4 = 1;
                    break;
                case 'x' - firstPrecisionOption:
                    qh_option_140567220("Qxact-merge", NULL, NULL);
                    g_qh_14D410B78 = 1;
                    g_qh_14D410B80 = 1;
                    break;
                case 'z' - firstPrecisionOption:
                    qh_option_140567220("Qz-infinity-point", NULL, NULL);
                    g_qh_14D410AF8 = 1;
                    break;
                case '0' - firstPrecisionOption:
                    qh_option_140567220("Q0-no-premerge", NULL, NULL);
                    g_qh_14D410BAC = 1;
                    break;
                case '1' - firstPrecisionOption:
                    qh_option_140567220("Q1-no-angle-sort", NULL, NULL);
                    g_qh_14D410AE4 = 0;
                    goto check_digit_123;
                case '2' - firstPrecisionOption:
                    qh_option_140567220("Q2-no-merge-independent", NULL, NULL);
                    g_qh_14D410B7C = 0;
                    goto check_digit_123;
                case '3' - firstPrecisionOption:
                    qh_option_140567220("Q3-no-merge-vertices", NULL, NULL);
                    g_qh_14D410B98 = 0;
                check_digit_123:
                    if (qh_isdigit_1411BADD8(*s))
                        qh_fprintf_err_14058A1C0("qhull warning: can not follow '1', '2', or '3' with a digit.  '%c' skipped.\n", *s++);
                    break;
                case '4' - firstPrecisionOption:
                    qh_option_140567220("Q4-avoid-old-into-new", NULL, NULL);
                    g_qh_14D410AFC = 1;
                    break;
                case '5' - firstPrecisionOption:
                    qh_option_140567220("Q5-no-check-outer", NULL, NULL);
                    g_qh_14D410CC0 = 1;
                    break;
                case '6' - firstPrecisionOption:
                    qh_option_140567220("Q6-no-concave-merge", NULL, NULL);
                    g_qh_14D410CC4 = 1;
                    break;
                case '7' - firstPrecisionOption:
                    qh_option_140567220("Q7-no-breadth-first", NULL, NULL);
                    g_qh_14D410CFC = 1;
                    break;
                case '8' - firstPrecisionOption:
                    qh_option_140567220("Q8-no-near-inside", NULL, NULL);
                    g_qh_14D410BA8 = 1;
                    break;
                case '9' - firstPrecisionOption:
                    qh_option_140567220("Q9-pick-furthest", NULL, NULL);
                    g_qh_14D410BB8 = 1;
                    break;
                case 'G' - firstPrecisionOption:
                    i = qh_strtol_ws(s, &t);
                    if (g_qh_14D410B30)
                        qh_fprintf_err_14058A1C0("qhull warning: good point already defined for option 'QGn'.  Ignored\n");
                    else if (s == t)
                        qh_fprintf_err_14058A1C0("qhull warning: missing good point id for option 'QGn'.  Ignored\n");
                    else if (i < 0 || *s == '-')
                    {
                        g_qh_14D410B30 = i - 1;
                        qh_option_140567220("QGood-if-dont-see-point", &i, NULL);
                    }
                    else
                    {
                        g_qh_14D410B30 = i + 1;
                        qh_option_140567220("QGood-if-see-point", &i, NULL);
                    }
                    s = t;
                    break;
                case 'J' - firstPrecisionOption:
                    if (!qh_isdigit_1411BADD8(*s) && *s != '-')
                    {
                        g_qh_14D411560 = 0.0;
                    }
                    else
                    {
                        g_qh_14D411560 = qh_strtod_ws(s, &s);
                        qh_option_140567220("QJoggle", NULL, &g_qh_14D411560);
                    }
                    break;
                case 'R' - firstPrecisionOption:
                    if (!qh_isdigit_1411BADD8(*s) && *s != '-')
                    {
                        qh_fprintf_err_14058A1C0("qhull warning: missing random seed for option 'QRn'.  Ignored\n");
                    }
                    else
                    {
                        i = qh_strtol_ws(s, &s);
                        g_qh_14D410CB0 = i;
                        if (i > 0)
                            qh_option_140567220("QRotate-id", &i, NULL);
                        else if (i < -1)
                            qh_option_140567220("QRandom-seed", &i, NULL);
                    }
                    break;
                case 'V' - firstPrecisionOption:
                    i = qh_strtol_ws(s, &t);
                    if (g_qh_14D410B44)
                        qh_fprintf_err_14058A1C0("qhull warning: good vertex already defined for option 'QVn'.  Ignored\n");
                    else if (s == t)
                        qh_fprintf_err_14058A1C0("qhull warning: no good point id given for option 'QVn'.  Ignored\n");
                    else if (i < 0)
                    {
                        g_qh_14D410B44 = i - 1;
                        qh_option_140567220("QV-good-facets-not-point", &i, NULL);
                    }
                    else
                    {
                        qh_option_140567220("QV-good-facets-point", &i, NULL);
                        g_qh_14D410B44 = i + 1;
                    }
                    s = t;
                    break;
                default:
                    s--;
                    qh_fprintf_err_14058A1C0("qhull warning: unknown 'Q' qhull option %c, rest ignored\n", *s);
                    while (*++s && (*s < 9 || (*s > 13 && *s != 32)))
                        ;
                    break;
                }
            }
            break;
        case 'T':
            while (*s && !qh_isspace(*s))
            {
                if (qh_isdigit_1411BADD8(*s) || *s == '-')
                {
                    g_qh_14D410B54 = qh_strtol_ws(s, &s);
                }
                else
                {
                    switch (*s++)
                    {
                    case 'c':
                        qh_option_140567220("Tcheck-frequently", NULL, NULL);
                        g_qh_14D410B0C = 1;
                        break;
                    case 's':
                        qh_option_140567220("Tstatistics", NULL, NULL);
                        g_qh_14D410C68 = 1;
                        break;
                    case 'v':
                        qh_option_140567220("Tverify", NULL, NULL);
                        g_qh_14D410CF8 = 1;
                        break;
                    case 'z':
                        if (!g_qh_14D4114A0)
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: output file undefined (stdout).  Option 'Tz' ignored.\n");
                        }
                        else
                        {
                            qh_option_140567220("Tz-stdout", NULL, NULL);
                            g_qh_14D4114A8 = g_qh_14D4114A0;
                            g_qh_14D4116D0 = g_qh_14D4114A0;
                        }
                        break;
                    case 'C':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing point id for cone for trace option 'TCn'.  Ignored\n");
                        }
                        else
                        {
                            i = qh_strtol_ws(s, &s);
                            qh_option_140567220("TCone-stop", &i, NULL);
                            g_qh_14D410CCC = i + 1;
                        }
                        break;
                    case 'F':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing frequency count for trace option 'TFn'.  Ignored\n");
                        }
                        else
                        {
                            g_qh_14D410CA4 = qh_strtol_ws(s, &s);
                            qh_option_140567220("TFacet-log", &g_qh_14D410CA4, NULL);
                            g_qh_14D410CA8 = g_qh_14D410CA4 / 2;
                        }
                        break;
                    case 'O':
                    {
                        if (*s != ' ' || qh_isspace(s[1]) || s[1] == '"')
                        {
                            s++;
                            qh_fprintf_err_14058A1C0("qhull warning: option 'TO' mistyped.\nUse 'TO', one space, file name, and space or end-of-line.\nThe file name may be enclosed in single quotes.\nDo not use double quotes.  Option 'FO' ignored.\n");
                            break;
                        }
                        s++;
                        quoted = 0;
                        char* fn = filename;
                        if (*s == '\'')
                        {
                            quoted = 1;
                            s++;
                        }
                        while (*s)
                        {
                            if (fn - filename >= 498)
                            {
                                qh_fprintf_err_14058A1C0("qhull error: filename for 'TO' too long.\n");
                                qh_errexit_140588280(1, NULL, NULL);
                            }
                            if (quoted)
                            {
                                if (*s == '\'')
                                {
                                    s++;
                                    quoted = 0;
                                    break;
                                }
                            }
                            else if (qh_isspace(*s))
                            {
                                *fn = '\0';
                                goto to_fopen;
                            }
                            *fn++ = *s++;
                        }
                        *fn = '\0';
                        if (IndexOps::ThroughCarry(quoted))
                        {
                            qh_fprintf_err_14058A1C0("qhull error: missing end quote for option 'TO'.  Rest of line ignored.\n");
                            break;
                        }
                    to_fopen:
                        if (!qh_fopen_1411C3528(filename, "w", 0))
                        {
                            qh_fprintf_err_14058A1C0("qhull error: could not open file \"%s\".", filename);
                            qh_errexit_140588280(1, NULL, NULL);
                        }
                        qh_option_140567220("TOutput-file", NULL, NULL);
                        qh_append_option_str(filename, string);
                        break;
                    }
                    case 'P':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing point id for trace option 'TPn'.  Ignored\n");
                        }
                        else
                        {
                            g_qh_14D410CE0 = qh_strtol_ws(s, &s);
                            qh_option_140567220("Trace-point", &g_qh_14D410CE0, NULL);
                        }
                        break;
                    case 'M':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing merge id for trace option 'TMn'.  Ignored\n");
                        }
                        else
                        {
                            g_qh_14D410CF0 = qh_strtol_ws(s, &s);
                            qh_option_140567220("Trace-merge", &g_qh_14D410CF0, NULL);
                        }
                        break;
                    case 'R':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing rerun count for trace option 'TRn'.  Ignored\n");
                        }
                        else
                        {
                            g_qh_14D410CAC = qh_strtol_ws(s, &s);
                            qh_option_140567220("TRerun", &g_qh_14D410CAC, NULL);
                        }
                        break;
                    case 'V':
                        i = qh_strtol_ws(s, &t);
                        if (s == t)
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing furthest point id for trace option 'TVn'.  Ignored\n");
                        }
                        else if (i < 0)
                        {
                            g_qh_14D410CD0 = i - 1;
                            qh_option_140567220("TV-stop-before-point", &i, NULL);
                        }
                        else
                        {
                            g_qh_14D410CD0 = i + 1;
                            qh_option_140567220("TV-stop-after-point", &i, NULL);
                        }
                        s = t;
                        break;
                    case 'W':
                        if (!qh_isdigit_1411BADD8(*s))
                        {
                            qh_fprintf_err_14058A1C0("qhull warning: missing max width for trace option 'TWn'.  Ignored\n");
                        }
                        else
                        {
                            g_qh_14D410CE8 = qh_strtod_ws(s, &s);
                            qh_option_140567220("TWide-trace", NULL, &g_qh_14D410CE8);
                        }
                        break;
                    default:
                        s--;
                        qh_fprintf_err_14058A1C0("qhull warning: unknown 'T' trace option %c, rest ignored\n", *s);
                        while (*++s && (*s < 9 || (*s > 13 && *s != 32)))
                            ;
                        break;
                    }
                }
            }
            break;
        default:
            qh_fprintf_err_14058A1C0("qhull warning: unknown flag %c (%x)\n", s[-1], s[-1]);
            break;
        }
        if (s - 1 == prev_s && *s && !qh_isspace(*s))
        {
            qh_fprintf_err_14058A1C0("qhull warning: missing space after flag %c (%x); reserved for menu. Skipped.\n", *prev_s, *prev_s);
            while (*s && !qh_isspace(*s))
                s++;
        }
    }
    if (isgeom && !g_qh_14D410B2C && g_qh_14D410BF0[1])
        qh_fprintf_err_14058A1C0("qhull warning: additional output formats are not compatible with Geomview\n");
}
