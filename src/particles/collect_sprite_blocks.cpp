// @decomp-flags /fp:precise
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>

extern "C" {
extern const __m128 g_fl4Zero_14130D870;
extern const __m128 g_fl4One_14130D930;
extern const __m128 g_fl4Half_14131ADE0;
extern const __m128 g_fl4Four_14131ADF0;
extern const __m128 g_fl4RoundBias_14130D1D0;
}

namespace ParticleSprites
{
struct Vec3 { float x, y, z; };
struct FourVectors { __m128 x, y, z; };
struct SpriteCollectParams { uint8_t pad_00[0x28]; float radiusScale; float alphaScale; uint8_t applyScale; };
struct SpriteParticles
{
    uint8_t pad_00[0x30];
    __m128 curTime;
    uint8_t pad_40[0x1C];
    int particleCount;
    uint8_t pad_60[0x1C8];
    uint8_t *attrPtr[25];
    size_t attrStride[25];
};
#pragma pack(push, 4)
struct SpriteBlockBase {
    int indices[4];
    __m128 posX, posY, posZ, radius, r, g, b, alpha, age, seq, rot, attr12;
};
#pragma pack(pop)
static_assert(sizeof(SpriteBlockBase) == 0xD0, "Sprite block stride");
static_assert(offsetof(SpriteParticles, attrStride) == 0x2F0, "Particle attribute strides");

// The renderer submits nonempty runs with four lanes of storage per block.
// Constant attributes have a zero stride. Only live lanes publish an index pointer.

static __forceinline void CollectSprites_Base(
    uint8_t *rawBlocks, int **outPtrs, Vec3 cam, Vec3 ctx,
    const SpriteCollectParams *params, const SpriteParticles *p, uint8_t applyScale)
{
    const size_t posStride = p->attrStride[0] / 12;
    const FourVectors *pos = (const FourVectors *)p->attrPtr[0];
    const __m128 fl4_255 = _mm_set1_ps(255.0f);
    const FourVectors *color = (const FourVectors *)p->attrPtr[6];
    const size_t colorStride = p->attrStride[6] / 12;
    const __m128 curTime = p->curTime;
    const size_t tintStride = p->attrStride[23] >> 2;
    const __m128 *tint = (const __m128 *)p->attrPtr[23];
    const size_t radStride = p->attrStride[7] >> 2;
    const __m128 *rad = (const __m128 *)p->attrPtr[7];
    const size_t radScaleStride = p->attrStride[16] >> 2;
    const __m128 *radScale = (const __m128 *)p->attrPtr[16];
    const size_t alphaStride = p->attrStride[3] >> 2;
    const __m128 *alpha = (const __m128 *)p->attrPtr[3];
    const size_t rotStride = p->attrStride[4] >> 2;
    const __m128 fl4_256 = _mm_set1_ps(256.0f);
    const __m128 *rot = (const __m128 *)p->attrPtr[4];
    const size_t attr12Stride = p->attrStride[12] >> 2;
    const __m128 *attr12 = (const __m128 *)p->attrPtr[12];
    const size_t seqStride = p->attrStride[9] >> 2;
    const __m128 *seq = (const __m128 *)p->attrPtr[9];
    const size_t seq2Stride = p->attrStride[13] >> 2;
    const __m128 *seq2 = (const __m128 *)p->attrPtr[13];
    const size_t ctStride = p->attrStride[8] >> 2;
    const __m128 *ct = (const __m128 *)p->attrPtr[8];
    const __m128 radiusMult = _mm_set1_ps(params->radiusScale);
    const __m128 alphaMult = _mm_set1_ps(params->alphaScale);
    applyScale = params->applyScale;
    int rem = p->particleCount;
    SpriteBlockBase *blocks = (SpriteBlockBase *)rawBlocks;

    do {
        outPtrs[0] = &blocks->indices[0];
        if (--rem > 0) outPtrs[1] = &blocks->indices[1];
        if (--rem > 0) outPtrs[2] = &blocks->indices[2];
        if (--rem > 0) outPtrs[3] = &blocks->indices[3];
        --rem;
        __m128 rsVal = *radScale;
        __m128 r = _mm_mul_ps(rsVal, *rad);
        __m128 a = *alpha;
        if (applyScale) {
            r = _mm_max_ps(g_fl4Zero_14130D870, _mm_min_ps(g_fl4One_14130D930, _mm_mul_ps(r, radiusMult)));
            a = _mm_mul_ps(a, alphaMult);
        }
        __m128 t = *tint;
        __m128 py = pos->y;
        __m128 px = pos->x;
        __m128 pz = pos->z;
        __m128 age = _mm_sub_ps(curTime, *ct);
        __m128 rPacked = _mm_add_ps(_mm_mul_ps(r, fl4_255), g_fl4RoundBias_14130D1D0);
        blocks->posX = px;
        blocks->posY = py;
        blocks->posZ = pz;
        _mm_storeu_ps((float *)&blocks->radius, rPacked);
        _mm_storeu_ps((float *)&blocks->r, _mm_add_ps(
            _mm_mul_ps(_mm_mul_ps(_mm_sqrt_ps(_mm_min_ps(_mm_mul_ps(color->x, t),
                g_fl4Four_14131ADF0)), g_fl4Half_14131ADE0), fl4_255), g_fl4RoundBias_14130D1D0));
        _mm_storeu_ps((float *)&blocks->g, _mm_add_ps(
            _mm_mul_ps(_mm_mul_ps(_mm_sqrt_ps(_mm_min_ps(_mm_mul_ps(color->y, t),
                g_fl4Four_14131ADF0)), g_fl4Half_14131ADE0), fl4_255), g_fl4RoundBias_14130D1D0));
        __m128 bVal = _mm_add_ps(
            _mm_mul_ps(_mm_mul_ps(_mm_sqrt_ps(_mm_min_ps(_mm_mul_ps(color->z, t),
                g_fl4Four_14131ADF0)), g_fl4Half_14131ADE0), fl4_255), g_fl4RoundBias_14130D1D0);
        _mm_storeu_ps((float *)&blocks->alpha, a);
        _mm_storeu_ps((float *)&blocks->age, age);
        _mm_storeu_ps((float *)&blocks->b, bVal);
        _mm_storeu_ps((float *)&blocks->rot, *rot);
        _mm_storeu_ps((float *)&blocks->attr12, *attr12);
        __m128 sVal = seq2Stride ? _mm_add_ps(_mm_mul_ps(*seq2, fl4_256), *seq) : *seq;
        outPtrs += 4;
        _mm_storeu_ps((float *)&blocks->seq, _mm_add_ps(sVal, g_fl4RoundBias_14130D1D0));
        pos += posStride;
        rad += radStride;
        radScale += radScaleStride;
        alpha += alphaStride;
        color += colorStride;
        tint += tintStride;
        attr12 += attr12Stride;
        rot += rotStride;
        seq += seqStride;
        seq2 += seq2Stride;
        ct += ctStride;
        ++blocks;
    } while (rem > 0);
}

// @decomp va=0x140b09910 symbol=CollectSpriteBlocks_140B09910 status=cleaned name=CollectSpriteBlocks subsys=particles
extern "C" void CollectSpriteBlocks_140B09910(
    uint8_t *blocks, int **indices, Vec3 camera, Vec3 context,
    const SpriteCollectParams *params, const SpriteParticles *particles, uint8_t applyScale)
{
    CollectSprites_Base(blocks, indices, camera, context, params, particles, applyScale);
}

}
