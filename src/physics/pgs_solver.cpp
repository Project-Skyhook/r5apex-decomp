// @decomp-flags /fp:precise
// Physics: Projected Gauss-Seidel constraint velocity solver.
#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

namespace PgsSolver_140AA0470
{

struct ConstraintRow
{
    // Linear and angular Jacobians for bodies A and B.
    float J1l[3];
    int bodyA;
    float J1a[3];
    int bodyB;
    float J2l[3];
    int groupLen;
    float J2a[3];
    int findex;
    // Inverse mass times the transposed Jacobian, with row limits and bias.
    float iMJ1l[3];
    float hi;
    float iMJ1a[3];
    float lo;
    float iMJ2l[3];
    float rhs;
    float iMJ2a[3];
    float cfm;
};

struct SolverCtx
{
    u8 pad00[0x08];
    int numContacts;
    u8 pad0c[0x14];
    int numRows;
    u8 pad24[0x14];
    ConstraintRow* rows;
    float* lambda;
    u8 pad48[0x28];
    float* vels;
    u8 pad78[0x28];
    int iterations;
};

static_assert(sizeof(ConstraintRow) == 0x80, "Constraint row stride");
static_assert(offsetof(SolverCtx, vels) == 0x70, "Solver velocity buffer");
static_assert(offsetof(SolverCtx, iterations) == 0xa0, "Solver iteration count");

static FORCEINLINE float AbsF(float x)
{
    return (float)fabs((double)x);
}

static FORCEINLINE void StoreV(SolverCtx* ctx, int off, float x, float y, float z, float wx, float wy, float wz)
{
    float* v = ctx->vels + off;
    v[0] = x; v[1] = y; v[2] = z;
    v[4] = wx; v[5] = wy; v[6] = wz;
}

// Keep the body velocities in registers across the rows of a group.
#define PGS_APPLY_A(row, _dLam) \
    vAx += _dLam * (row)->iMJ1l[0]; \
    vAy += _dLam * (row)->iMJ1l[1]; \
    vAz += _dLam * (row)->iMJ1l[2]; \
    wAx += _dLam * (row)->iMJ1a[0]; \
    wAy += _dLam * (row)->iMJ1a[1]; \
    wAz += _dLam * (row)->iMJ1a[2];

#define PGS_APPLY_B(row, _dLam) \
    vBx += _dLam * (row)->iMJ2l[0]; \
    vBy += _dLam * (row)->iMJ2l[1]; \
    vBz += _dLam * (row)->iMJ2l[2]; \
    wBx += _dLam * (row)->iMJ2a[0]; \
    wBy += _dLam * (row)->iMJ2a[1]; \
    wBz += _dLam * (row)->iMJ2a[2];

#define SOLVE_ROW_FRIC_2B(row, lam, idx, nl_val) do { \
    float _oldLam = (lam)[idx]; \
    float _delta = (row)->rhs - _oldLam * (row)->cfm; \
    float _h = AbsF((nl_val) * (row)->hi); \
    float _s1 = ((vAy * (row)->J1l[1] + vAx * (row)->J1l[0]) + vAz * (row)->J1l[2]) \
        + wAx * (row)->J1a[0] + wAy * (row)->J1a[1] + wAz * (row)->J1a[2]; \
    float _s2 = ((vBy * (row)->J2l[1] + vBx * (row)->J2l[0]) + vBz * (row)->J2l[2]) \
        + wBx * (row)->J2a[0] + wBy * (row)->J2a[1] + wBz * (row)->J2a[2]; \
    _delta = _delta - _s1 - _s2 + _oldLam; \
    float _cv = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_delta), _mm_set_ss(-_h))); \
    float _newLam = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(_cv), _mm_set_ss(_h))); \
    float _dLam = _newLam - _oldLam; \
    (lam)[idx] = _newLam; \
    PGS_APPLY_A(row, _dLam) \
    PGS_APPLY_B(row, _dLam) \
} while (0)

#define SOLVE_ROW_FRIC_1B(row, lam, idx, nl_val) do { \
    float _oldLam = (lam)[idx]; \
    float _delta = (row)->rhs - _oldLam * (row)->cfm; \
    float _h = AbsF((nl_val) * (row)->hi); \
    float _s1 = ((vAy * (row)->J1l[1] + vAx * (row)->J1l[0]) + vAz * (row)->J1l[2]) \
        + wAx * (row)->J1a[0] + wAy * (row)->J1a[1] + wAz * (row)->J1a[2]; \
    _delta = _delta - _s1 + _oldLam; \
    float _cv = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_delta), _mm_set_ss(-_h))); \
    float _newLam = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(_cv), _mm_set_ss(_h))); \
    float _dLam = _newLam - _oldLam; \
    (lam)[idx] = _newLam; \
    PGS_APPLY_A(row, _dLam) \
} while (0)

#define SOLVE_ROW_1B(row, lam, idx, lo_expr, hi_expr, out_nl) do { \
    float _oldLam = (lam)[idx]; \
    float _delta = (row)->rhs - _oldLam * (row)->cfm; \
    float _s1 = ((vAy * (row)->J1l[1] + vAx * (row)->J1l[0]) + vAz * (row)->J1l[2]) \
        + wAx * (row)->J1a[0] + wAy * (row)->J1a[1] + wAz * (row)->J1a[2]; \
    _delta = _delta - _s1 + _oldLam; \
    float _cv = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_delta), _mm_set_ss(lo_expr))); \
    float _newLam = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(_cv), _mm_set_ss(hi_expr))); \
    float _dLam = _newLam - _oldLam; \
    (lam)[idx] = _newLam; \
    PGS_APPLY_A(row, _dLam) \
    out_nl = _newLam; \
} while (0)

#define SOLVE_ROW_FINDEX_1B(row, ctx, idx) do { \
    float* _lam = (ctx)->lambda; \
    float _hi, _lo, _tmp_nl; \
    int _fi = (row)->findex; \
    if (_fi >= 0) { \
        _hi = AbsF(_lam[_fi] * (row)->hi); \
        _lo = -_hi; \
    } else { \
        _hi = (row)->hi; \
        _lo = (row)->lo; \
    } \
    SOLVE_ROW_1B(row, _lam, idx, _lo, _hi, _tmp_nl); \
} while (0)

#define SOLVE_ROW(row, lam, idx, lo_expr, hi_expr, out_nl) do { \
    float _oldLam = (lam)[idx]; \
    float _delta = (row)->rhs - _oldLam * (row)->cfm; \
    float _s1 = ((vAy * (row)->J1l[1] + vAx * (row)->J1l[0]) + vAz * (row)->J1l[2]) \
        + wAx * (row)->J1a[0] + wAy * (row)->J1a[1] + wAz * (row)->J1a[2]; \
    float _s2 = ((vBy * (row)->J2l[1] + vBx * (row)->J2l[0]) + vBz * (row)->J2l[2]) \
        + wBx * (row)->J2a[0] + wBy * (row)->J2a[1] + wBz * (row)->J2a[2]; \
    _delta = _delta - _s1 - _s2 + _oldLam; \
    float _cv = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_delta), _mm_set_ss(lo_expr))); \
    float _newLam = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(_cv), _mm_set_ss(hi_expr))); \
    float _dLam = _newLam - _oldLam; \
    (lam)[idx] = _newLam; \
    PGS_APPLY_A(row, _dLam) \
    PGS_APPLY_B(row, _dLam) \
    out_nl = _newLam; \
} while (0)

#define SOLVE_ROW_FINDEX(row, ctx, idx, lower) do { \
    float* _lam = (ctx)->lambda; \
    float _hi, _lo, _tmp_nl; \
    int _fi = (row)->findex; \
    if (_fi >= 0) { \
        _hi = AbsF(_lam[_fi] * (row)->hi); \
        _lo = -_hi; \
    } else { \
        _hi = (row)->hi; \
        _lo = (lower); \
    } \
    SOLVE_ROW(row, _lam, idx, _lo, _hi, _tmp_nl); \
} while (0)

} // namespace PgsSolver_140AA0470

// @decomp va=0x140aa0470 symbol=Phys_SolveConstraints_140AA0470 status=cleaned name=sub_140aa0470 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Phys_SolveConstraints_140AA0470(
    PgsSolver_140AA0470::SolverCtx* ctx,
    int iterationCount,
    int totalRows)
{
    using namespace PgsSolver_140AA0470;
    // The solver uses the iteration count stored in the context.
    iterationCount = ctx->iterations;
    int numNonContact = ctx->numRows - 3 * ctx->numContacts;
    for (int iter = 0; iter < iterationCount; ++iter)
    {
        ConstraintRow* row = ctx->rows;
        int i = 0;
        int cur = 0;
        // Independent rows before the grouped constraints.
        while (cur < numNonContact && row->groupLen == 0)
        {
            int oA = row->bodyA * 8;
            float* v = ctx->vels;
            float vAx = _mm_cvtss_f32(_mm_load_ss(&v[oA])), vAy = v[oA + 1], vAz = v[oA + 2];
            float wAx = v[oA + 4], wAy = v[oA + 5], wAz = v[oA + 6];
            if (row->bodyB >= 0)
            {
                int oB = row->bodyB * 8;
                float vBx = _mm_cvtss_f32(_mm_load_ss(&v[oB])), vBy = v[oB + 1], vBz = v[oB + 2];
                float wBx = v[oB + 4], wBy = v[oB + 5], wBz = v[oB + 6];
                SOLVE_ROW_FINDEX(row, ctx, cur, _mm_load_ss(&row->lo).m128_f32[0]);
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
                StoreV(ctx, oB, vBx, vBy, vBz, wBx, wBy, wBz);
            }
            else
            {
                SOLVE_ROW_FINDEX_1B(row, ctx, cur);
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
            }
            ++i;
            ++cur;
            ++row;
        }

        while (cur < numNonContact)
        {
            int oA = row->bodyA * 8;
            int n = row->groupLen;
            float* v = ctx->vels;
            float vAx = v[oA + 0], vAy = v[oA + 1], vAz = v[oA + 2];
            float wAx = v[oA + 4], wAy = v[oA + 5], wAz = v[oA + 6];
            if (row->bodyB >= 0)
            {
                int oB = row->bodyB * 8;
                float vBx = v[oB + 0], vBy = v[oB + 1], vBz = v[oB + 2];
                float wBx = v[oB + 4], wBy = v[oB + 5], wBz = v[oB + 6];
                if (n > 0)
                {
                    i += n;
                    do {
                        SOLVE_ROW_FINDEX(row, ctx, cur, row->lo);
                        ++cur;
                        ++row;
                    } while (--n > 0);
                }
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
                StoreV(ctx, oB, vBx, vBy, vBz, wBx, wBy, wBz);
            }
            else
            {
                if (n > 0)
                {
                    i += n;
                    do {
                        SOLVE_ROW_FINDEX_1B(row, ctx, cur);
                        ++cur;
                        ++row;
                    } while (--n > 0);
                }
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
            }
        }

        while (i < totalRows && row->groupLen == 0)
        {
            int oA = row->bodyA * 8;
            float* v = ctx->vels;
            float vAx = _mm_cvtss_f32(_mm_load_ss(&v[oA])), vAy = v[oA + 1], vAz = v[oA + 2];
            float wAx = v[oA + 4], wAy = v[oA + 5], wAz = v[oA + 6];
            if (row->bodyB >= 0)
            {
                int oB = row->bodyB * 8;
                float vBx = _mm_cvtss_f32(_mm_load_ss(&v[oB])), vBy = v[oB + 1], vBz = v[oB + 2];
                float wBx = v[oB + 4], wBy = v[oB + 5], wBz = v[oB + 6];
                SOLVE_ROW_FINDEX(row, ctx, i, _mm_load_ss(&row->lo).m128_f32[0]);
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
                StoreV(ctx, oB, vBx, vBy, vBz, wBx, wBy, wBz);
            }
            else
            {
                SOLVE_ROW_FINDEX_1B(row, ctx, i);
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
            }
            ++i;
            ++row;
        }

        // Contact groups contain a normal row and two friction rows per contact.
        while (i < totalRows)
        {
            int oA = row->bodyA * 8;
            int n = row->groupLen;
            float* v = ctx->vels;
            float vAx = v[oA + 0], vAy = v[oA + 1], vAz = v[oA + 2];
            float wAx = v[oA + 4], wAy = v[oA + 5], wAz = v[oA + 6];
            if (row->bodyB >= 0)
            {
                int oB = row->bodyB * 8;
                float vBx = v[oB + 0], vBy = v[oB + 1], vBz = v[oB + 2];
                float wBx = v[oB + 4], wBy = v[oB + 5], wBz = v[oB + 6];
                for (int j = 0; j < n; j += 3)
                {
                    float nl;
                    SOLVE_ROW(row, ctx->lambda, i, row->lo, row->hi, nl);
                    ++row;
                    SOLVE_ROW_FRIC_2B(row, ctx->lambda, i + 1, nl);
                    ++row;
                    SOLVE_ROW_FRIC_2B(row, ctx->lambda, i + 2, nl);
                    ++row;
                    i += 3;
                }
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
                StoreV(ctx, oB, vBx, vBy, vBz, wBx, wBy, wBz);
            }
            else
            {
                for (int j = 0; j < n; j += 3)
                {
                    float nl;
                    SOLVE_ROW_1B(row, ctx->lambda, i, row->lo, row->hi, nl);
                    ++row;
                    SOLVE_ROW_FRIC_1B(row, ctx->lambda, i + 1, nl);
                    ++row;
                    SOLVE_ROW_FRIC_1B(row, ctx->lambda, i + 2, nl);
                    ++row;
                    i += 3;
                }
                StoreV(ctx, oA, vAx, vAy, vAz, wAx, wAy, wAz);
            }
        }
    }
}

#undef PGS_APPLY_A
#undef PGS_APPLY_B
#undef SOLVE_ROW_FRIC_2B
#undef SOLVE_ROW_FRIC_1B
#undef SOLVE_ROW_1B
#undef SOLVE_ROW_FINDEX_1B
#undef SOLVE_ROW
#undef SOLVE_ROW_FINDEX
