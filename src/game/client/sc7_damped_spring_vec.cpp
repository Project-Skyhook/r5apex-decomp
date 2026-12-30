// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <math.h>
#include <xmmintrin.h>

struct CGlobalVarsBase_SC7
{
    u8 pad_00[0x30];
    float frametime;
};

extern "C" CGlobalVarsBase_SC7* g_Global_14171F448;
extern "C" float sub_1412014F0(float x);
extern "C" void sub_140433BC0(float* pos, float* vel, float damping, float disc, float dt);

// @decomp va=0x1408060d0 symbol=DampedSpringVector_1408060D0 status=cleaned name=sub_1408060d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void DampedSpringVector_1408060D0(Vector* pos, Vector* vel, const float* params)
{
    if (0.001f >= pos->x * pos->x + pos->y * pos->y + pos->z * pos->z &&
        0.001f >= vel->x * vel->x + vel->y * vel->y + vel->z * vel->z)
    {
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        vel->x = 0.0f;
        vel->y = 0.0f;
        vel->z = 0.0f;
        return;
    }

    float dt = g_Global_14171F448->frametime;
    {
        float k = params[0];
        float c = params[3];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->x;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->x) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->x = (bTerm + aTerm) * e;
            vel->x = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->x, &vel->x, c, disc, dt);
        }
        else
        {
            float p0 = pos->x;
            float c2 = c * 0.5f;
            float slope = c2 * p0 + vel->x;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->x = p * e;
            vel->x = (slope - p * c2) * e;
        }
    }
    {
        float k = params[1];
        float c = params[4];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->y;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->y) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->y = (bTerm + aTerm) * e;
            vel->y = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->y, &vel->y, c, disc, dt);
        }
        else
        {
            float c2 = c * 0.5f;
            float p0 = pos->y;
            float slope = p0 * c2 + vel->y;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->y = p * e;
            vel->y = (slope - p * c2) * e;
        }
    }
    {
        float k = params[2];
        float c = params[5];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->z;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->z) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->z = (bTerm + aTerm) * e;
            vel->z = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->z, &vel->z, c, disc, dt);
        }
        else
        {
            float c2 = c * 0.5f;
            float p0 = pos->z;
            float slope = p0 * c2 + vel->z;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->z = p * e;
            vel->z = (slope - p * c2) * e;
        }
    }
}
