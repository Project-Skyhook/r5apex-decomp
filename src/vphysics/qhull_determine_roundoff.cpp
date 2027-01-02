// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <math.h>
extern "C" __declspec(noalias) double HullSqrt_1411CE2F8(double) noexcept;

struct Centrum { double pre, post; };

extern "C"
{
    void Option_140567220(const char*, int*, double*);
    double Roundoff_14055E9F0(int, double, double);
    void QHullPrint_14058a1c0(const char*, ...);
    __declspec(noreturn) void QHullError_140588280(int, void*, void*);
    extern int qh_hull_dim_14D410D30, qh_userRound_14D410CBC, qh_random_14D410C80;
    extern int qh_exact_14D410B78, qh_pre_14D410BC0, qh_post_14D410BBC, qh_merging_14D410B80;
    extern int qh_coplanar_14D410B5C, qh_interior_14D410B60, qh_keep_14D410D2C, qh_userWidth_14D410AE8;
    extern int qh_best_14D410B00, qh_force_14D410B2C;
    extern double qh_width_14D4111C8, qh_sum_14D4111C0, qh_MAXabs_coord_14D4111B0, qh_round_14D4111A8;
    extern double qh_randomFactor_14D410C88, qh_min_14D4111D8, qh_min_14D4111D0, qh_norm_14D4111E0, qh_normcoord_14D4111E8;
    extern double qh_angle_14D411190, qh_cospre_14D410B10, qh_cospost_14D410B18;
    extern Centrum qh_centrum_14D410B88;
    extern double qh_merge_14D411210, qh_near_14D411208, qh_joggle_14D411560;
    extern double qh_visible_14D410BA0, qh_coplane_14D410B70, qh_outside_14D410AF0, qh_wide_14D411220;
    extern double qh_maxplane_14D411578, qh_minplane_14D411580;
}

// @decomp va=0x14055e2f0 symbol=DetermineRoundoff_14055E2F0 status=cleaned name=qh_detroundoff subsys=physics
extern "C" DECOMP_NOINLINE void DetermineRoundoff_14055E2F0()
{
    Option_140567220("_max-width", nullptr, &qh_width_14D4111C8);
    if (!qh_userRound_14D410CBC)
    {
        qh_round_14D4111A8 = Roundoff_14055E9F0(qh_hull_dim_14D410D30, qh_MAXabs_coord_14D4111B0, qh_sum_14D4111C0);
        if (qh_random_14D410C80)
            qh_round_14D4111A8 += qh_randomFactor_14D410C88 * qh_MAXabs_coord_14D4111B0;
        Option_140567220("Error-roundoff", nullptr, &qh_round_14D4111A8);
    }
    qh_min_14D4111D8 = qh_MAXabs_coord_14D4111B0 * DBL_MIN;
    qh_min_14D4111D0 = DBL_MIN;
    qh_norm_14D4111E0 = HullSqrt_1411CE2F8(qh_hull_dim_14D410D30 * DBL_MIN);
    qh_normcoord_14D4111E8 = qh_norm_14D4111E0 * qh_MAXabs_coord_14D4111B0;
    qh_angle_14D411190 = qh_hull_dim_14D410D30 * 1.01 * DBL_EPSILON;
    if (qh_random_14D410C80)
        qh_angle_14D411190 += qh_randomFactor_14D410C88;
    if (qh_cospre_14D410B10 < DBL_MAX/2)
    {
        qh_cospre_14D410B10 -= qh_angle_14D411190;
        if (qh_random_14D410C80)
            Option_140567220("Angle-premerge-with-random", nullptr, &qh_cospre_14D410B10);
    }
    if (qh_cospost_14D410B18 < DBL_MAX/2)
    {
        qh_cospost_14D410B18 -= qh_angle_14D411190;
        if (qh_random_14D410C80)
            Option_140567220("Angle-postmerge-with-random", nullptr, &qh_cospost_14D410B18);
    }

    qh_centrum_14D410B88.pre += 2.0 * qh_round_14D4111A8;
    qh_centrum_14D410B88.post += 2.0 * qh_round_14D4111A8;
    if (qh_random_14D410C80 && (qh_exact_14D410B78 || qh_pre_14D410BC0))
        Option_140567220("Centrum-premerge-with-random", nullptr, &qh_centrum_14D410B88.pre);
    if (qh_random_14D410C80 && qh_post_14D410BBC)
        Option_140567220("Centrum-postmerge-with-random", nullptr, &qh_centrum_14D410B88.post);

    double cosine = qh_cospre_14D410B10 < 1.0 ? qh_cospre_14D410B10 : 1.0;
    cosine = qh_cospost_14D410B18 < cosine ? qh_cospost_14D410B18 : cosine;
    qh_merge_14D411210 = HullSqrt_1411CE2F8(1.0 - cosine*cosine) * (HullSqrt_1411CE2F8(double(qh_hull_dim_14D410D30))*qh_width_14D4111C8) + qh_round_14D4111A8;
    double limit = qh_hull_dim_14D410D30*qh_centrum_14D410B88.pre + qh_round_14D4111A8;
    if (limit > qh_merge_14D411210)
        qh_merge_14D411210 = limit;
    limit = qh_hull_dim_14D410D30*qh_centrum_14D410B88.post + qh_round_14D4111A8;
    if (limit > qh_merge_14D411210)
        qh_merge_14D411210 = limit;

    double distance = qh_merge_14D411210;
    if (qh_merging_14D410B80)
    {
        Option_140567220("_one-merge", nullptr, &qh_merge_14D411210);
        distance = qh_merge_14D411210;
    }

    qh_near_14D411208 = 5 * distance;
    double joggle = qh_joggle_14D411560;
    if (joggle < DBL_MAX/2 && (qh_coplanar_14D410B5C || qh_interior_14D410B60))
    {
        qh_keep_14D410D2C = 1;
        limit = HullSqrt_1411CE2F8(double(qh_hull_dim_14D410D30)) * joggle + qh_round_14D4111A8;
        limit += limit;
        if (limit > qh_near_14D411208)
            qh_near_14D411208 = limit;
    }
    if (qh_keep_14D410D2C)
    {
        Option_140567220("_near-inside", nullptr, &qh_near_14D411208);
        joggle = qh_joggle_14D411560;
    }

    if (joggle < qh_round_14D4111A8)
    {
        QHullPrint_14058a1c0("qhull error: the joggle for 'QJn', %.2g, is below roundoff for distance computations, %.2g\n", joggle, qh_round_14D4111A8);
        QHullError_140588280(1, nullptr, nullptr);
    }
    if (qh_visible_14D410BA0 > DBL_MAX/2)
    {
        qh_visible_14D410BA0 = qh_merging_14D410B80 ? (qh_hull_dim_14D410D30 > 3 ? 3*qh_centrum_14D410B88.pre : qh_centrum_14D410B88.pre) : qh_round_14D4111A8;
        if (qh_userWidth_14D410AE8 && qh_visible_14D410BA0 > qh_outside_14D410AF0)
            qh_visible_14D410BA0 = qh_outside_14D410AF0;
        Option_140567220("Visible-distance", nullptr, &qh_visible_14D410BA0);
    }
    if (qh_coplane_14D410B70 > DBL_MAX/2)
    {
        qh_coplane_14D410B70 = qh_visible_14D410BA0;
        Option_140567220("U-coplanar-distance", nullptr, &qh_coplane_14D410B70);
    }
    if (!qh_userWidth_14D410AE8)
    {
        qh_outside_14D410AF0 = 2*qh_visible_14D410BA0;
        if (qh_cospre_14D410B10 < DBL_MAX/2)
        {
            limit = (1 - qh_cospre_14D410B10)*qh_MAXabs_coord_14D4111B0;
            if (limit > qh_outside_14D410AF0)
                qh_outside_14D410AF0 = limit;
        }
        Option_140567220("Width-outside", nullptr, &qh_outside_14D410AF0);
    }
    qh_wide_14D411220 = qh_outside_14D410AF0;
    if (6*qh_coplane_14D410B70 > qh_wide_14D411220)
        qh_wide_14D411220 = 6*qh_coplane_14D410B70;
    if (6*qh_visible_14D410BA0 > qh_wide_14D411220)
        qh_wide_14D411220 = 6*qh_visible_14D410BA0;
    Option_140567220("_wide-facet", nullptr, &qh_wide_14D411220);
    if (qh_visible_14D410BA0 > qh_outside_14D410AF0 + 3*DBL_EPSILON && !qh_best_14D410B00 && !qh_force_14D410B2C)
        QHullPrint_14058a1c0("qhull input warning: minimum visibility V%.2g is greater than \nminimum outside W%.2g.  Flipped facets are likely.\n", qh_visible_14D410BA0, qh_outside_14D410AF0);
    qh_maxplane_14D411578 = qh_round_14D4111A8;
    qh_minplane_14D411580 = -qh_round_14D4111A8;
}
