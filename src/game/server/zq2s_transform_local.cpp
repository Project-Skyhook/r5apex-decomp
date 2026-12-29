// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ParentTransform
{
struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float m[3][4]; };
struct Entry { byte* entity; u32 serial; byte reserved[36]; };

extern Entry slots_14241F1A8[];

// Conversion callee stubs for link-time register allocation.
static DECOMP_NOINLINE void QuaternionMatrix_14042E410(const Quaternion& src, Matrix& out)
{
    out.m[0][0] = src.x;
}
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const Matrix& src, Vector& out)
{
    out.x = src.m[0][0];
}

extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern void AngleQuaternion_14042EB10(const Vector&, Quaternion&);
extern Matrix* ParentToWorld_140D01240(byte*, Matrix*);
extern void CalcAbsPosition_140D00790(byte*);
extern void Invert_14042B730(const Matrix&, Matrix&);

static FORCEINLINE void Copy(Matrix& out, const Matrix& in)
{
    _mm_storeu_ps(out.m[0], _mm_loadu_ps(in.m[0]));
    _mm_storeu_ps(out.m[1], _mm_loadu_ps(in.m[1]));
    _mm_storeu_ps(out.m[2], _mm_loadu_ps(in.m[2]));
}

static FORCEINLINE void Transform(byte* entity, Matrix& temp)
{
    u32 parent = *reinterpret_cast<u32*>(entity + 0x310);
    if (parent != ~0u)
    {
        Entry* slots = slots_14241F1A8;
        u64 index;
        _addcarry_u64(0, u16(parent), 0, &index);
        Entry& e = slots[index];
        if (e.serial == (parent >> 16) && e.entity)
            return Copy(temp, *ParentToWorld_140D01240(entity, &temp));
    }
    if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    Copy(temp, *reinterpret_cast<Matrix*>(entity + 0x400));
}

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}
using namespace ParentTransform;

// @decomp va=0x140e395d0 symbol=TransformToLocal_140E395D0 status=cleaned name=TransformToLocal subsys=server_and_world
extern "C" DECOMP_NOINLINE void TransformToLocal_140E395D0(byte* entity, Vector& origin, Quaternion& rotation)
{
    if (!entity)
        return;
    Vector temp;
    Vector& __restrict angles = temp;
    Matrix output, parent, local;
    QuaternionMatrix_14042E410(rotation, output);
    MatrixAngles_14042AAA0(output, angles);
    u64 first;
    _addcarry_u64(0, u64(&angles), 0, &first);
    AngleMatrix_14042CFC0(*reinterpret_cast<Vector*>(first), local);
    local.m[0][3] = origin.x;
    local.m[1][3] = origin.y;
    local.m[2][3] = origin.z;
    Transform(entity, parent);
    Invert_14042B730(parent, output);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(output.m[0]);
    __m128 j = LoadRow(output.m[1]);
    __m128 k = LoadRow(output.m[2]);
    __m128 a = LoadRow(local.m[0]);
    __m128 b = LoadRow(local.m[1]);
    __m128 c = LoadRow(local.m[2]);
    _mm_storeu_ps(output.m[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(output.m[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(output.m[2], MultiplyRow(k, a, b, c, mask));
    origin.x = output.m[0][3];
    origin.y = output.m[1][3];
    origin.z = output.m[2][3];
    MatrixAngles_14042AAA0(output, angles);
    u64 second;
    _addcarry_u64(0, u64(&angles), 0, &second);
    AngleQuaternion_14042EB10(*reinterpret_cast<Vector*>(second), rotation);
}

extern "C" __declspec(dllexport) void KeepTransformMath(Quaternion& quat, Matrix& mat, Vector& angles)
{
    QuaternionMatrix_14042E410(quat, mat);
    MatrixAngles_14042AAA0(mat, angles);
    AngleMatrix_14042CFC0(angles, mat);
    AngleQuaternion_14042EB10(angles, quat);
}
