#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include "vphysics/qhull_state.h"
#include <float.h>
#include <math.h>

namespace HullInitialization
{
struct HullSet;
struct BoundPair
{
    double* upper;
    double* lower;
};
struct alignas(16) RotationStorage
{
    double* values;
    double** rows;
};

extern "C"
{
    extern int qh_setsize_14D4114C0;
    extern HullSet *g_qhOtherPoints_14D4115F0, *qh_deletedVertices_14D4115F8, *qh_coplanarSet_14D411670;
    extern double* qh_buffer_14D411200;
    extern BoundPair qh_thresholds_14D411170, qh_bounds_14D411180;
    extern RotationStorage qh_scratch_14D411600;
    extern int qh_input_14D410D34, qh_count_14D410D38, qh_free_14D410D48;
    extern double* qh_points_14D410D40;
    extern int qh_DELAUNAY_14D410B20, qh_PROJECTinput_14D410C74, qh_PROJECTdelaunay_14D410C78;
    extern int qh_ROTATErandom_14D410CB0, qh_SCALEinput_14D410CB4;
    extern char qh_command_14D410D5C[];
    extern int g_qhullSeed_14171D11C;
    extern double qh_minNorm_14D411AA8;

    void InitQHullGlobals_1405659B0(double*, int, int, int);
    void InitQHullMemory_140566770();
    HullSet* qh_setnew_impl(int);
    void* qh_memalloc(int);
    void InitQHullThresholds_140566D00(char*);
    void qh_projectinput();
    void* QHull_DupPairs(const void*, int, int);
    void qh_scalepoints_140560BC0(double*, int, int, const double*, const double*);
    double HullSqrt_1411CE2F8(double);
    void qh_printmatrix(QHullFile*, const char*, double**, int, int);
}

static FORCEINLINE void MakeRandomMatrix(int dimension, double** rows, double* values)
{
    constexpr int modulus = 2147483647;
    if (dimension > 0)
    {
        int seed;
        u64 row = IndexOps::ThroughSimd(unsigned(dimension));

        do
        {
            seed = IndexOps::ThroughSimd(g_qhullSeed_14171D11C);
            *rows++ = values;
            u64 col = IndexOps::ThroughSimd(unsigned(dimension));
            do
            {
                const u32 product = 16807u * static_cast<u32>(seed);
                const u32 quotient = static_cast<u32>(seed / 127773);
                seed = static_cast<int>(product - 2147483647u * quotient);
                const int adjusted = int(u32(seed) + modulus);
                seed = seed <= 0 ? adjusted : seed;
                *values++ = (static_cast<double>(seed) + static_cast<double>(seed)) / modulus - 1.0;
            } while (--col);
            g_qhullSeed_14171D11C = seed;
        } while (--row);
    }
    // Reserve the last row for the transformed point before writing it back.
    *rows = values;
}

static FORCEINLINE void PreserveLiftedCoordinate(int dimension)
{
    const ptrdiff_t last = dimension - 1;
    ptrdiff_t i = 0;
    for (; i < last; ++i)
    {
        qh_scratch_14D411600.rows[i][last] = 0.0;
        qh_scratch_14D411600.rows[last][i] = 0.0;
    }
    qh_scratch_14D411600.rows[last][last] = 1.0;
}

static FORCEINLINE void RotatePoints(double* points, int count, double** rows, int dimension)
{
    double* input = nullptr;
    if (qh_IStracing_14D410B54 >= 1)
        qh_printmatrix(qh_ferr_14D4114A8, "qh_rotatepoints: rotate points by", rows, dimension, dimension);
    ptrdiff_t width = dimension;
    if (!count)
        return;
    double* scratch = PointerOps::ThroughSimd(rows)[width];
    do
    {
        --count;
        double* output = scratch;

        for (ptrdiff_t row = 0; row < dimension; ++row)
        {
            const double* matrix = rows[row];
            input = points;
            double value = 0.0;
            for (int col = dimension; col; --col)
                value += *matrix++ * *input++;
            *output++ = value;
        }
        for (int col = dimension; col; --col)
            *--input = *--output;
        points += width;
    } while (count);
}

// @decomp va=0x140562600 symbol=InitQHullAndRotate_140562600 status=cleaned name=InitQHullAndRotate subsys=physics
extern "C" DECOMP_NOINLINE void InitQHullAndRotate_140562600(double* points, int count, int dimension,
                                                             int ownsPoints)
{
    InitQHullGlobals_1405659B0(points, count, dimension, ownsPoints);
    int allocLimit = qhmem_LASTsize_14D411690;
    if (!allocLimit)
    {
        InitQHullMemory_140566770();
        allocLimit = qhmem_LASTsize_14D411690;
    }
    int setSize = static_cast<int>(static_cast<u64>(static_cast<s64>(allocLimit) - 16) >> 3);
    qh_setsize_14D4114C0 = setSize;
    if (setSize <= 0 || setSize > allocLimit)
    {
        setSize = 8;
        qh_setsize_14D4114C0 = setSize;
    }
    g_qhOtherPoints_14D4115F0 = qh_setnew_impl(setSize);
    qh_deletedVertices_14D4115F8 = qh_setnew_impl(qh_setsize_14D4114C0);
    qh_coplanarSet_14D411670 = qh_setnew_impl(qh_setsize_14D4114C0);

    qh_buffer_14D411200 = static_cast<double*>(qh_memalloc(static_cast<int>(8u * qh_hull_dim_14D410D30)));
    qh_thresholds_14D411170.lower =
        static_cast<double*>(qh_memalloc(static_cast<int>(8u * qh_input_14D410D34 + 8)));
    qh_thresholds_14D411170.upper =
        static_cast<double*>(qh_memalloc(static_cast<int>(8u * qh_input_14D410D34 + 8)));
    qh_bounds_14D411180.lower =
        static_cast<double*>(qh_memalloc(static_cast<int>(8u * qh_input_14D410D34 + 8)));
    qh_bounds_14D411180.upper =
        static_cast<double*>(qh_memalloc(static_cast<int>(8u * qh_input_14D410D34 + 8)));
    for (ptrdiff_t i = static_cast<ptrdiff_t>(qh_input_14D410D34 + 1); i;)
    {
        --i;
        qh_thresholds_14D411170.lower[i] = -DBL_MAX;
        qh_thresholds_14D411170.upper[i] = DBL_MAX;
        qh_bounds_14D411180.lower[i] = -DBL_MAX;
        qh_bounds_14D411180.upper[i] = DBL_MAX;
    }

    const u32 matrixSize = qh_hull_dim_14D410D30;
    qh_scratch_14D411600.values =
        static_cast<double*>(qh_memalloc(static_cast<int>(8u * matrixSize * (matrixSize + 1))));
    qh_scratch_14D411600.rows =
        static_cast<double**>(qh_memalloc(static_cast<int>(8u * qh_hull_dim_14D410D30 + 8)));
    InitQHullThresholds_140566D00(qh_command_14D410D5C);
    if (qh_PROJECTdelaunay_14D410C78 || (qh_DELAUNAY_14D410B20 && qh_PROJECTinput_14D410C74))
        qh_projectinput();

    if (qh_SCALEinput_14D410CB4)
    {
        if (!qh_free_14D410D48)
        {
            qh_points_14D410D40 = static_cast<double*>(
                QHull_DupPairs(qh_points_14D410D40, qh_count_14D410D38, qh_hull_dim_14D410D30));
            qh_free_14D410D48 = 1;
        }
        qh_scalepoints_140560BC0(qh_points_14D410D40, qh_count_14D410D38, qh_hull_dim_14D410D30,
                                 qh_bounds_14D411180.lower, qh_bounds_14D411180.upper);
    }

    if (qh_ROTATErandom_14D410CB0 >= 0)
    {
        MakeRandomMatrix(qh_hull_dim_14D410D30, qh_scratch_14D411600.rows, qh_scratch_14D411600.values);
        if (qh_DELAUNAY_14D410B20)
            PreserveLiftedCoordinate(qh_hull_dim_14D410D30);

        // Normalize each row and subtract its projection from the remaining rows.
        int dim = qh_hull_dim_14D410D30;
        double** rotation = qh_scratch_14D411600.rows;
        ptrdiff_t row = 0, width = dim;
        if (IndexOps::ThroughCarry(dim) > 0)
        {
            do
            {
                double* cursor = rotation[row];
                double squared = 0.0;
                for (int col = dim; col; --col)
                {
                    const double value = *cursor++;
                    squared += value * value;
                }
                const double norm = HullSqrt_1411CE2F8(squared);
                if (qh_minNorm_14D411AA8 > norm)
                    qh_minNorm_14D411AA8 = norm;
                if (norm == 0.0)
                    break;
                for (int col = dim; col; --col)
                    *--cursor /= norm;

                for (ptrdiff_t otherRow = row + 1; otherRow < dim; ++otherRow)
                {
                    double* other = rotation[otherRow];
                    double dot = 0.0;
                    for (int col = dim; col; --col)
                    {
                        const double value = *cursor++;
                        dot += value * *other++;
                    }
                    for (int col = dim; col; --col)
                        *--other -= dot * *--cursor;
                }

                ++row;
            } while (row + 1 <= width);
            rotation = qh_scratch_14D411600.rows;
            dim = qh_hull_dim_14D410D30;
        }

        if (!qh_free_14D410D48)
        {
            qh_points_14D410D40 =
                static_cast<double*>(QHull_DupPairs(qh_points_14D410D40, qh_count_14D410D38, dim));
            qh_free_14D410D48 = 1;
            dim = qh_hull_dim_14D410D30;
        }
        RotatePoints(qh_points_14D410D40, qh_count_14D410D38, rotation, dim);
    }
}

} // namespace HullInitialization
