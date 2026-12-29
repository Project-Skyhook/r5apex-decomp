// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>

extern "C" float sub_1411C57C0(float base, float exp);

struct StudioSeqList
{
    u8 pad0[0x100];
    u32 count;
};

struct BoneArray
{
    u8 pad0[0x8];
    u8* base;       // +0x08
    u8* model;      // +0x10
};

struct BonePos
{
    float x, y, z;
};

static __declspec(noinline) float QuaternionNormalize_Impl(float* q)
{
    float z = q[2];
    float w = q[3];
    float y = q[1];
    float x = q[0];
    float lenSq = ((x * x + y * y) + z * z) + w * w;
    if (lenSq == 0.0f)
        return lenSq;
    float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lenSq)));
    float invLen = 1.0f / len;
    q[3] = w * invLen;
    q[2] = invLen * q[2];
    q[1] = invLen * q[1];
    q[0] = invLen * q[0];
    return len;
}

// @decomp va=0x1401d41e0 symbol=ScaleBonePose status=cleaned name=sub_1401d41e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ScaleBonePose(BoneArray* studio, float* q, BonePos* pos, BonePos* scale, u32 seqIdx, float weight, const u8* boneList)
{
    u32 i = 0;
    u8* seq;
    u8* vModel = studio->model;
    if (!vModel)
    {
        u8* hdr = studio->base;
        u32 idx = (seqIdx < *reinterpret_cast<u32*>(hdr + 192)) ? seqIdx : 0;
        seq = hdr + 208LL * (int)idx + *reinterpret_cast<int*>(hdr + 196);
    }
    else
    {
        u8* seqTable = *reinterpret_cast<u8**>(vModel + 8);
        seq = *reinterpret_cast<u8**>(seqTable + 24LL * (int)seqIdx + 8);
    }

    float invWeight = 1.0f - weight;
    u32 count = *reinterpret_cast<const u32*>(boneList + 256);
    if (*reinterpret_cast<u32*>(seq + 12) & 0x20000)
    {
        if (count)
        {
            float w = 1.0f - invWeight;
            do
            {
                u8 bone = boneList[i];
                float* quat = q + 4 * bone;
                volatile float* vq = quat;
                vq[0] = vq[0] * w;
                vq[1] = vq[1] * w;
                quat[2] = quat[2] * w;
                float qw = quat[3];
                quat[3] = (qw < 0.0f) ? (qw * w - invWeight) : (qw * w + invWeight);
                QuaternionNormalize_Impl(quat);
                volatile float* vp = &pos[bone].x;
                vp[0] = weight * vp[0];
                vp[1] = weight * vp[1];
                pos[bone].z = weight * pos[bone].z;
                if (scale[bone].x != 1.0f)
                    scale[bone].x = sub_1411C57C0(scale[bone].x, weight);
                if (scale[bone].y != 1.0f)
                    scale[bone].y = sub_1411C57C0(scale[bone].y, weight);
                if (scale[bone].z != 1.0f)
                    scale[bone].z = sub_1411C57C0(scale[bone].z, weight);
                ++i;
            } while (i != count);
        }
    }
    else if (count)
    {
        float w = 1.0f - invWeight;
        do
        {
            u8 bone = boneList[i];
            float* quat = q + 4 * bone;
            volatile float* vq = quat;
            vq[0] = vq[0] * w;
            vq[1] = vq[1] * w;
            quat[2] = quat[2] * w;
            float qw = quat[3];
            quat[3] = (qw < 0.0f) ? (qw * w - invWeight) : (qw * w + invWeight);
            QuaternionNormalize_Impl(quat);
            volatile float* vp = &pos[bone].x;
            vp[0] = weight * vp[0];
            vp[1] = weight * vp[1];
            pos[bone].z = weight * pos[bone].z;
            ++i;
        } while (i != count);
    }
}
