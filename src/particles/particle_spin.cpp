#include "tier0/platform.h"
#include <immintrin.h>

namespace ParticleSpin
{
struct Collection
{
    u8 reserved[0x30];
    float time[4];
    u8 gap[0x1c];
    int count;
    float dt;
    u8 pad[0x1c4];
    float* data[25];
    size_t strides[25];
};
static_assert(offsetof(Collection, data) == 0x228 && offsetof(Collection, strides) == 0x2f0, "Particle collection layout");

template<size_t Offset>
struct Operator
{
    u8 base[Offset];
    void (*update)(Operator*, Collection*, float, void*);
};
}
using namespace ParticleSpin;

// @decomp va=0x140ad4fd0 symbol=Particle_SpinUpdate_AD4FD0 status=cleaned name=C_OP_SpinUpdate::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_SpinUpdate_AD4FD0(void*, Collection* particles, float strength)
{
    // Attributes are stored in groups of four particles, including the padded tail.
    size_t creationStride = particles->strides[8] / 4;
    const __m128* creation = reinterpret_cast<__m128*>(particles->data[8]);
    size_t speedStride = particles->strides[5] / 4;
    const __m128* speed = reinterpret_cast<__m128*>(particles->data[5]);
    size_t angleStride = particles->strides[4] / 4;
    __m128* angle = reinterpret_cast<__m128*>(particles->data[4]);
    const __m128 dt = _mm_set1_ps(particles->dt);
    const __m128 time = _mm_loadu_ps(particles->time);
    const __m128 scale = _mm_set1_ps(strength);
    int count = particles->count;
    for (int i = 0; i < count; i += 4)
    {
        __m128 age = _mm_sub_ps(time, *creation);
        __m128 elapsed = _mm_mul_ps(_mm_min_ps(dt, age), scale);
        __m128 delta = _mm_mul_ps(elapsed, *speed);
        _mm_storeu_ps(reinterpret_cast<float*>(angle), _mm_add_ps(delta, *angle));
        angle += angleStride;
        speed += speedStride;
        creation += creationStride;
    }
}

// @decomp va=0x140acf410 symbol=Particle_FadeOut_ACF410 status=cleaned name=C_OP_FadeOut::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_FadeOut_ACF410(Operator<0xa8>* self, Collection* particles, float strength, void* context)
{
    self->update(self, particles, strength, context);
}

// @decomp va=0x140acfbc0 symbol=Particle_GraphVector_ACFBC0 status=cleaned name=C_OP_GraphVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_GraphVector_ACFBC0(Operator<0x3e0>* self, Collection* particles, float strength, void* context)
{
    self->update(self, particles, strength, context);
}

// @decomp va=0x140acfd80 symbol=Particle_GraphScalar_ACFD80 status=cleaned name=C_OP_GraphScalar::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_GraphScalar_ACFD80(Operator<0x220>* self, Collection* particles, float strength, void* context)
{
    self->update(self, particles, strength, context);
}
