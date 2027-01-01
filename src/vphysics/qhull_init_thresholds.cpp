// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <math.h>
#include <float.h>

namespace HullThreshold
{
extern "C"
{
    extern int inputDim_14D410D34, hullDim_14D410D30, delaunay_14D410B20, project_14D410C74,
        projectDelaunay_14D410C78;
    extern int goodThreshold_14D410B40, split_14D410CC8;
    extern double *upper_14D411170,
        *lower_14D411178, *volatile upperBound_14D411180, *volatile lowerBound_14D411188;
    extern void* errors_14D4114A8;
    long qh_strtol_1411ADE3C(const char* s, char** endp, int base);
    double qh_strtod_1411B2848(const char* s, char** endp);
    int qh_isdigit_1411BADD8(int c);
    int Print_1401DBCB0(void*, const char*, ...);
}
#define qh_isspace(c) (((c) >= 9 && (c) <= 13) || (c) == 32)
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

// @decomp va=0x140566d00 symbol=HullThresholds_140566D00 status=cleaned name=qh_initthresholds subsys=physics
extern "C" DECOMP_NOINLINE void HullThresholds_140566D00(char* command)
{
    char* s = command;
    // The hull builder supplies ASCII options and allocates bounds for every projected axis.
    int dim = inputDim_14D410D34;
    if (delaunay_14D410B20 && (project_14D410C74 || projectDelaunay_14D410C78))
        ++dim;
    while (*s)
    {
        if (*s == '-')
            ++s;
        if (*s == 'P')
        {
            ++s;
            while (*s)
            {
                char key = *s++;
                int code = key;
                if (qh_isspace(key))
                    break;
                if (key != 'd' && key != 'D')
                    continue;
                if (!qh_isdigit_1411BADD8(*s))
                {
                    Print_1401DBCB0(
                        errors_14D4114A8,
                        "qhull warning: no dimension given for Print option '%c' at: %s.  Ignored\n", code,
                        s - 1);
                    continue;
                }
                int k = qh_strtol_ws(s, &s);
                if (k >= hullDim_14D410D30)
                {
                    Print_1401DBCB0(errors_14D4114A8,
                                    "qhull warning: dimension %d for Print option '%c' is >= %d.  Ignored\n", k,
                                    code, hullDim_14D410D30);
                    continue;
                }
                double value;
                if (*s == ':')
                {
                    ++s;
                    value = qh_strtod_ws(s, &s);
                    if (fabs(value) > 1)
                    {
                        Print_1401DBCB0(
                            errors_14D4114A8,
                            "qhull warning: value %2.4g for Print option %c is > +1 or < -1.  Ignored\n", value,
                            code);
                        continue;
                    }
                }
                else
                    value = 0;
                if (key == 'd')
                    lower_14D411178[k] = value;
                else
                    upper_14D411170[k] = value;
            }
        }
        else if (*s == 'Q')
        {
            ++s;
            while (*s)
            {
                char key = *s++;
                int code = key;
                if (qh_isspace(key))
                    break;
                if (key == 'b')
                {
                    if (*s == 'B')
                    {
                        ++s;
                        for (int k = dim; k--;)
                        {
                            lowerBound_14D411188[k] = -.5;
                            upperBound_14D411180[k] = .5;
                        }
                        continue;
                    }
                    if (*s == 'b')
                    {
                        ++s;
                        continue;
                    }
                }
                else if (key != 'B')
                    continue;
                if (!qh_isdigit_1411BADD8(*s))
                {
                    Print_1401DBCB0(errors_14D4114A8,
                                    "qhull warning: no dimension given for Qhull option %c.  Ignored\n", code);
                    continue;
                }
                int k = qh_strtol_ws(s, &s);
                if (k >= dim)
                {
                    Print_1401DBCB0(errors_14D4114A8,
                                    "qhull warning: dimension %d for Qhull option %c is >= %d.  Ignored\n", k,
                                    code, dim);
                    continue;
                }
                double value;
                if (*s == ':')
                {
                    ++s;
                    value = qh_strtod_ws(s, &s);
                }
                else
                    value = key == 'b' ? -.5 : .5;
                if (key == 'b')
                    PointerOps::ThroughCarry(lowerBound_14D411188)[k] = value;
                else
                    PointerOps::ThroughCarry(upperBound_14D411180)[k] = value;
            }
        }
        else
            while (*s && !qh_isspace(*s))
                ++s;
        while (qh_isspace(*s))
            ++s;
    }
    // A two-sided threshold selects split output over the one-sided good-facet filter.
    for (int i = hullDim_14D410D30; i--;)
    {
        if (lower_14D411178[i] > -DBL_MAX / 2)
        {
            goodThreshold_14D410B40 = 1;
            if (upper_14D411170[i] < DBL_MAX / 2)
            {
                split_14D410CC8 = 1;
                goodThreshold_14D410B40 = 0;
                break;
            }
        }
        else if (upper_14D411170[i] < DBL_MAX / 2)
            goodThreshold_14D410B40 = 1;
    }
}
} // namespace HullThreshold
