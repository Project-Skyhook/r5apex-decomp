#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Matrix
{
    float rows[4][4];
};

struct View
{
    unsigned flags;
    byte pad[0x66480 - 4];
    Matrix matrices[5];
};

struct Setting
{
    byte pad[0x68];
    float bias;
};

extern "C" Setting* g_DepthBias_141F25D58;
}

// @decomp va=0x1405d9240 symbol=BuildDepthMatrices_1405D9240 status=cleaned name=BuildDepthMatrices subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildDepthMatrices_1405D9240(View* view)
{
    Matrix matrix;
    float bias = g_DepthBias_141F25D58->bias;
    for (int i = 0; i < 5; ++i)
    {
        if (view->flags & (1u << i))
        {
            matrix.rows[0][0] = 0.5f;
            matrix.rows[0][1] = 0;
            matrix.rows[0][2] = 0;
            matrix.rows[0][3] = 0.5f;
            matrix.rows[1][0] = 0;
            matrix.rows[1][1] = -0.5f;
            matrix.rows[1][2] = 0;
            matrix.rows[1][3] = 0.5f;
            matrix.rows[2][0] = 0;
            matrix.rows[2][1] = 0;
            matrix.rows[2][2] = 1;
            matrix.rows[2][3] = bias;
            matrix.rows[3][0] = 0;
            matrix.rows[3][1] = 0;
            matrix.rows[3][2] = 0;
            matrix.rows[3][3] = 1;

            _mm_storeu_ps(view->matrices[i].rows[0], _mm_loadu_ps(matrix.rows[0]));
            _mm_storeu_ps(view->matrices[i].rows[1], _mm_loadu_ps(matrix.rows[1]));
            _mm_storeu_ps(view->matrices[i].rows[2], _mm_loadu_ps(matrix.rows[2]));
            _mm_storeu_ps(view->matrices[i].rows[3], _mm_loadu_ps(matrix.rows[3]));
        }
    }
}
