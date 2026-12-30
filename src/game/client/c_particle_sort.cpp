// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ParticleSort
{
struct Particle
{
    Particle* prev;
    Particle* next;
    byte data[24];

    FORCEINLINE Particle()
    {
        next = this;
        prev = this;
    }

    FORCEINLINE void Unlink()
    {
        prev->next = next;
        next->prev = prev;
    }

    FORCEINLINE void InsertAfter(Particle* head)
    {
        prev = head;
        next = head->next;
        prev->next = this;
        next->prev = this;
    }
};

struct Material
{
    void* material;
    Particle particles;
};

// @decomp va=0x14072d810 symbol=SortParticles_14072D810 status=cleaned name=SortParticles subsys=client_entities
extern "C" DECOMP_NOINLINE void SortParticles_14072D810(void*, Material* material, const float* keys, int count, float minKey, float maxKey)
{
    constexpr int bucketCount = 32;
    Particle buckets[bucketCount];
    Particle* head = &material->particles;
    int index = 0;
    for (Particle* p = head->next; p != head;)
    {
        Particle* next = p->next;
        if (index >= count)
            break;
        p->Unlink();
        float fraction = maxKey == minKey ? 0.f : (keys[index] - minKey) / (maxKey - minKey);
        int bucket = bucketCount - 1 - int(fraction * 31.9999f);
        p->InsertAfter(&buckets[bucket]);
        ++index;
        p = next;
    }

    for (int i = 0; i < bucketCount; ++i)
    {
        Particle* bucket = &buckets[i];
        for (Particle* p = bucket->next; p != bucket;)
        {
            Particle* next = p->next;
            p->InsertAfter(head);
            p = next;
        }
    }
}
}
