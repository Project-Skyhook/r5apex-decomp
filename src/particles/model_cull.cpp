#include <intrin.h>
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct ModelCull
{
    byte base[0x70];
    int point;
    bool boundingBox, invert;
    char hitboxSet[1];
};

struct InitialModelCull
{
    byte base[0x78];
    int point;
    bool boundingBox, invert;
    char hitboxSet[1];
};

struct ControlPoint
{
    byte reserved[0x40];
    void* object;
    byte pad[16];
    int hitboxes, previous;
    byte trailing[16];
};

struct Collection
{
    byte reserved[0x5C];
    int active;
    byte pad[0x14C - 0x60];
    int count;
    ControlPoint* points;
    byte storage[0x228 - 0x158];
    float* positions;
    float* lifeTimes;
    byte attributes[0x2F0 - 0x238];
    size_t stride;
    size_t lifeStride;
    byte extra[0x72C - 0x300];
    int killCount;
    u32* killList;

    ControlPoint& GetPoint(int n)
    {
        int last = count - 1;
        return points[(n >= last ? last : n) < 0 ? 0 : (n < last ? n : last)];
    }
};

struct Query
{
    struct Methods
    {
        void* slots[19];
        bool (*IsInside)(Query*, Collection*, int, const Vector&, bool, const char*);
    }* methods;
};

struct Manager
{
    byte reserved[0x1A0];
    Query* query;
};

extern "C" Manager* g_ParticleManager_14D4E6D68;
extern "C" void UpdateHitboxes_140B1C5A0(Collection*, int, const char*);
}

// @decomp va=0x140adbbe0 symbol=ModelCull_Operate_140ADBBE0 status=cleaned name=C_OP_ModelCull::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void ModelCull_Operate_140ADBBE0(ModelCull* op, Collection* particles)
{
    if (!particles->GetPoint(op->point).object)
        return;
    UpdateHitboxes_140B1C5A0(particles, op->point, op->hitboxSet);
    int n = op->point;
    int last = particles->count - 1;
    int index = (n >= last ? last : n) < 0 ? 0 : (n < last ? n : last);
    if (!particles->points[index].hitboxes || particles->points[index].previous != particles->points[index].hitboxes)
        return;
    for (int i = 0; i < particles->active; ++i)
    {
        const float* ptr = particles->positions + (i / 4) * particles->stride + (i & 3);
        Vector pos = { ptr[0], ptr[4], ptr[8] };
        Query* q = g_ParticleManager_14D4E6D68->query;
        bool inside = q->methods->IsInside(q, particles, op->point, pos, op->boundingBox, op->hitboxSet);
        if (inside)
        {
            if (op->invert)
                continue;
        }
        else if (!op->invert)
            continue;

        particles->killList[particles->killCount] = i & 0xFFFFFF;
        ++particles->killCount;
    }
}

// @decomp va=0x140abee20 symbol=ModelCull_InitParticles_140ABEE20 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ModelCull_InitParticles_140ABEE20(InitialModelCull* op, Collection* particles, int first, int count)
{
    UpdateHitboxes_140B1C5A0(particles, op->point, op->hitboxSet);
    int n = op->point;
    int last = _mm_cvtsi128_si32(_mm_cvtsi32_si128(particles->count - 1));
    int index = (n >= last ? last : n) < 0 ? 0 : (n < last ? n : last);
    int hits = particles->points[index].hitboxes;
    if (!hits || particles->points[index].previous != hits)
        return;

    for (int i = first; count--; ++i)
    {
        const float* ptr = particles->positions + (i / 4) * particles->stride + (i & 3);
        float* life = particles->lifeTimes + (i / 4) * particles->lifeStride + (i & 3);
        Vector pos = { ptr[0], ptr[4], ptr[8] };
        Query* q = g_ParticleManager_14D4E6D68->query;
        bool inside = q->methods->IsInside(q, particles, op->point, pos, op->boundingBox, op->hitboxSet);
        if (inside)
        {
            if (op->invert)
                continue;
        }
        else if (!op->invert)
            continue;

        *life = -1.0f;
    }
}
