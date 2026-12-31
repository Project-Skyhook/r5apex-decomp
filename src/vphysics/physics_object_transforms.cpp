// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/quaternion_derivative.h"
#include "mathlib/vmatrix.h"
#include <intrin.h>
#include <cstring>

namespace
{
template<int Mask>
static FORCEINLINE __m128 Permute(__m128 value)
{
    return _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(value), Mask));
}

static FORCEINLINE void StoreRow(float* row, __m128 a, __m128 b, __m128 c)
{
    __m128 pair = _mm_movelh_ps(b, a);
    pair = _mm_shuffle_ps(pair, a, 0xE6);
    __m128 tail = _mm_movehl_ps(c, pair);
    __m128 packed = _mm_shuffle_ps(pair, tail, 0x64);
    memcpy(row, &packed, sizeof(float) * 3);
}
}

static DECOMP_NOINLINE void QuaternionVectors_140436CE0(const float* rotation, float* row0, float* row1, float* row2)
{
    __m128 q = _mm_loadu_ps(rotation);
    __m128 doubled = _mm_mul_ps(q, _mm_set1_ps(2.0f));
    __m128 square = _mm_mul_ps(q, q);
    __m128 halfSum = _mm_add_ps(Permute<0xB1>(square), square);
    __m128 norm = _mm_add_ps(Permute<0x1B>(halfSum), halfSum);
    __m128 scale = _mm_div_ps(doubled, norm);
    __m128 x = _mm_mul_ps(Permute<0x00>(q), scale);
    __m128 y = _mm_mul_ps(Permute<0x55>(q), scale);
    __m128 z = _mm_mul_ps(Permute<0xAA>(q), scale);
    __m128 xx = Permute<0x00>(x);
    __m128 xy = Permute<0x55>(x);
    __m128 xz = Permute<0xAA>(x);
    __m128 xw = Permute<0xFF>(x);
    __m128 yy = Permute<0x55>(y);
    __m128 yz = Permute<0xAA>(y);
    __m128 yw = Permute<0xFF>(y);
    __m128 zz = Permute<0xAA>(z);
    __m128 zw = Permute<0xFF>(z);
    __m128 one = _mm_set1_ps(1.0f);

    StoreRow(row0, _mm_sub_ps(_mm_sub_ps(one, yy), zz), _mm_sub_ps(xy, zw), _mm_add_ps(yw, xz));
    StoreRow(row1, _mm_add_ps(zw, xy), _mm_sub_ps(_mm_sub_ps(one, xx), zz), _mm_sub_ps(yz, xw));
    if (row2)
        StoreRow(row2, _mm_sub_ps(xz, yw), _mm_add_ps(yz, xw), _mm_sub_ps(_mm_sub_ps(one, xx), yy));
}

static DECOMP_NOINLINE void dDQfromW_140F79AD0(const float* w, const float* q, float* __restrict dq)
{
    QuaternionDerivative(w, q, dq);
}

namespace
{
struct PositionSource
{
    byte pad[0x38];
    u8 flags;
    byte gap[0x47];
    const Vector* position;
};
struct PhysicsBody
{
    byte pad[0x90];
    Vector position;
    byte gap[0x34];
    PositionSource** source;
    int count;
    byte reserved[0xA4];
    float rotation[4];
    byte gap2[0x20];
    Vector velocity;
    u32 pad2;
    float angularVelocity[3];
};
struct PhysicsObject
{
    void* vtable;
    PhysicsBody* inner;
};

static_assert(offsetof(PhysicsBody, source) == 0xd0, "Position source offset");
static_assert(offsetof(PhysicsBody, rotation) == 0x180, "Rotation offset");
static_assert(offsetof(PhysicsBody, velocity) == 0x1b0, "Linear velocity offset");
static_assert(offsetof(PhysicsBody, angularVelocity) == 0x1c0, "Angular velocity offset");

extern "C" float g_InterpT0_165710400;
extern "C" float g_InterpT1_165710404;
extern "C" float g_InterpT2_165710410;
extern "C" float g_flPredCur_165DB1CA0;
extern "C" float g_flPredPrev_165DB1CA4;
extern "C" float g_flPredBase_165DB1CB0;
}

// Sample the position and orientation at the requested time offset.
static FORCEINLINE void PredictTransform(PhysicsBody* self, matrix3x4_t* out, float dt)
{
    const Vector* position = self->count && *self->source && ((*self->source)->flags & 4)
        ? (*self->source)->position : &self->position;
    float px = dt * self->velocity.x + position->x;
    float py = dt * self->velocity.y + position->y;
    float pz = dt * self->velocity.z + position->z;
    alignas(16) float q[4];
    dDQfromW_140F79AD0(self->angularVelocity, self->rotation, q);
    for (int i = 0; i < 4; ++i)
        q[i] = q[i] * dt + self->rotation[i];
    QuaternionVectors_140436CE0(q, out->m_flMatVal[0], out->m_flMatVal[1], out->m_flMatVal[2]);
    out->m_flMatVal[0][3] = px;
    out->m_flMatVal[1][3] = py;
    out->m_flMatVal[2][3] = pz;
}

static DECOMP_NOINLINE void GetTransform_140A88CF0(PhysicsBody* self, matrix3x4_t* out)
{
    float dt = g_InterpT0_165710400 - g_InterpT1_165710404 + g_InterpT2_165710410;
    PredictTransform(self, out, dt);
}

static DECOMP_NOINLINE void PhysObj_GetPredMatrix_140F63450(PhysicsBody* self, matrix3x4_t* out)
{
    float dt = g_flPredCur_165DB1CA0 - g_flPredPrev_165DB1CA4 + g_flPredBase_165DB1CB0;
    PredictTransform(self, out, dt);
}

template<bool predicted>
static FORCEINLINE void WorldToLocal(PhysicsObject* self, Vector* out, const Vector* in)
{
    matrix3x4_t mat;
    if (predicted)
        PhysObj_GetPredMatrix_140F63450(self->inner, &mat);
    else
        GetTransform_140A88CF0(self->inner, &mat);
    const Vector v = *in;
    const Vector translation{mat.m_flMatVal[0][3], mat.m_flMatVal[1][3], mat.m_flMatVal[2][3]};
    const Vector input = v.Sub(translation);
    out->x = input.Dot(Vector{mat.m_flMatVal[0][0], mat.m_flMatVal[1][0], mat.m_flMatVal[2][0]});
    out->y = input.Dot(Vector{mat.m_flMatVal[0][1], mat.m_flMatVal[1][1], mat.m_flMatVal[2][1]});
    out->z = input.Dot(Vector{mat.m_flMatVal[0][2], mat.m_flMatVal[1][2], mat.m_flMatVal[2][2]});
}

// @decomp va=0x140a6f4e0 symbol=CPhysicsObject_WorldToLocal status=cleaned name=CPhysicsObject::WorldToLocal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysicsObject_WorldToLocal(PhysicsObject* self, Vector* out, const Vector* in)
{
    WorldToLocal<false>(self, out, in);
}

// @decomp va=0x140f519e0 symbol=PredictedObject_WorldToLocal status=cleaned name=PredictedObject::WorldToLocal subsys=particles
extern "C" DECOMP_NOINLINE void PredictedObject_WorldToLocal(PhysicsObject* self, Vector* out, const Vector* in)
{
    WorldToLocal<true>(self, out, in);
}

// @decomp va=0x140a6f5b0 symbol=CPhysicsObject_LocalToWorld status=cleaned name=CPhysicsObject::LocalToWorld subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysicsObject_LocalToWorld(PhysicsObject* self, Vector* out, const Vector* in)
{
    [&]() -> void
    {
        matrix3x4_t mat;
        GetTransform_140A88CF0(self->inner, &mat);
        out->x = (mat.m_flMatVal[0][1] * in->y + mat.m_flMatVal[0][0] * in->x) + mat.m_flMatVal[0][2] * in->z + mat.m_flMatVal[0][3];
        out->y = (mat.m_flMatVal[1][1] * in->y + mat.m_flMatVal[1][0] * in->x) + mat.m_flMatVal[1][2] * in->z + mat.m_flMatVal[1][3];
        out->z = (mat.m_flMatVal[2][1] * in->y + mat.m_flMatVal[2][0] * in->x) + mat.m_flMatVal[2][2] * in->z + mat.m_flMatVal[2][3];
    }();
}

// @decomp va=0x140f51ab0 symbol=PredictedObject_LocalToWorld status=cleaned name=PredictedObject::LocalToWorld subsys=particles
extern "C" DECOMP_NOINLINE void PredictedObject_LocalToWorld(PhysicsObject* self, Vector* out, const Vector* in)
{
    [&]() -> void
    {
        matrix3x4_t mat;
        PhysObj_GetPredMatrix_140F63450(self->inner, &mat);
        out->x = (mat.m_flMatVal[0][1] * in->y + mat.m_flMatVal[0][0] * in->x) + mat.m_flMatVal[0][2] * in->z + mat.m_flMatVal[0][3];
        out->y = (mat.m_flMatVal[1][1] * in->y + mat.m_flMatVal[1][0] * in->x) + mat.m_flMatVal[1][2] * in->z + mat.m_flMatVal[1][3];
        out->z = (mat.m_flMatVal[2][1] * in->y + mat.m_flMatVal[2][0] * in->x) + mat.m_flMatVal[2][2] * in->z + mat.m_flMatVal[2][3];
    }();
}

template<bool predicted>
static FORCEINLINE void WorldToLocalVector(PhysicsObject* self, Vector* out, const Vector* in)
{
    matrix3x4_t mat;
    if (predicted)
        PhysObj_GetPredMatrix_140F63450(self->inner, &mat);
    else
        GetTransform_140A88CF0(self->inner, &mat);
    const Vector v = *in;
    const Vector& input = v;
    const float x = input.x * mat.m_flMatVal[0][0] + input.y * mat.m_flMatVal[1][0] + input.z * mat.m_flMatVal[2][0];
    const float y = input.x * mat.m_flMatVal[0][1] + input.y * mat.m_flMatVal[1][1] + input.z * mat.m_flMatVal[2][1];
    const float z = input.x * mat.m_flMatVal[0][2] + input.y * mat.m_flMatVal[1][2] + input.z * mat.m_flMatVal[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

// @decomp va=0x140a6f680 symbol=CPhysicsObject_WorldToLocalVector status=cleaned name=CPhysicsObject::WorldToLocalVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysicsObject_WorldToLocalVector(PhysicsObject* self, Vector* out, const Vector* in)
{
    WorldToLocalVector<false>(self, out, in);
}

// @decomp va=0x140f51b80 symbol=PredictedObject_WorldToLocalVector status=cleaned name=PredictedObject::WorldToLocalVector subsys=particles
extern "C" DECOMP_NOINLINE void PredictedObject_WorldToLocalVector(PhysicsObject* self, Vector* out, const Vector* in)
{
    WorldToLocalVector<true>(self, out, in);
}
