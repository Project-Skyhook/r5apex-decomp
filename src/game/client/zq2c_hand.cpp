#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace LeftHandIK
{
extern "C" const __m128 g_TranslationMask_14130D920;
struct Matrix
{
    float m[3][4];
    FORCEINLINE __m128 Row(int i) const
    {
        return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(m[i])));
    }

    static FORCEINLINE __m128 Transform(__m128 a, __m128 x, __m128 y, __m128 z, __m128 mask)
    {
        __m128 translation = _mm_and_ps(a, mask);
        __m128 p = _mm_mul_ps(_mm_shuffle_ps(a, a, 0), x);
        __m128 q = _mm_mul_ps(_mm_shuffle_ps(a, a, 0x55), y);
        __m128 r = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(r, q), p), translation);
    }

    FORCEINLINE void Concat(const Matrix &a, const Matrix &b)
    {
        __m128 mask = g_TranslationMask_14130D920;
        __m128 a0 = a.Row(0), a1 = a.Row(1), a2 = a.Row(2);
        __m128 b0 = b.Row(0), b1 = b.Row(1), b2 = b.Row(2);
        _mm_storeu_ps(m[0], Transform(a0, b0, b1, b2, mask));
        _mm_storeu_ps(m[1], Transform(a1, b0, b1, b2, mask));
        _mm_storeu_ps(m[2], Transform(a2, b0, b1, b2, mask));
    }
};

struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};

struct ViewModel
{
    byte pad[16];
    Renderable render;
    byte pad2[0x870-24];
    Matrix transform;
    byte pad3[0x10e0-0x8a0];
    void *studio;
    byte pad4[0x4c00-0x10e8];
    bool initialized;
    Matrix hand;
};
extern "C"
{
    void UpdateStudio_1407CA870(ViewModel*);
    int Find_1401D7070(void*, const char*);
    bool Attachment_1407E81D0(Renderable*, int, Matrix&);
    void UpdateOrigin_14061F810(ViewModel*);
    void Inverse_14042B730(const Matrix&, Matrix&);
}

// @decomp va=0x1406271b0 symbol=UpdateHandIK_1406271B0 status=cleaned name=C_BaseViewModel::vfunc_110 subsys=client_entities
extern "C" void UpdateHandIK_1406271B0(ViewModel *self)
{
    self->initialized = true;
    memset(&self->hand, 0, sizeof(self->hand));
    self->hand.m[0][0] = 1;
    self->hand.m[1][1] = 1;
    self->hand.m[2][2] = 1;
    if (!self->studio && self->render.vt->GetModel(&self->render))
        UpdateStudio_1407CA870(self);

    // Attachment indices are one-based. Zero leaves the identity transform in place.
    int attachment = 0;
    if (self->studio)
        attachment = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Find_1401D7070(self->studio, "l_hand_ik"))) + 1;

    Matrix hand;
    if (attachment > 0 && Attachment_1407E81D0(&self->render, attachment, hand))
    {
        UpdateOrigin_14061F810(self);
        Matrix inverse;
        Inverse_14042B730(self->transform, inverse);
        self->hand.Concat(inverse, hand);
    }
}
}
