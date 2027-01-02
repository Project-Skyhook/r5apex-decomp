// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Material;
struct Context;
struct Mesh;

struct MeshDesc
{
    u64 format;
    unsigned vertexSize;
    byte reserved[8];
    unsigned count;
};

struct ParticleBuilder
{
    byte reserved[8];
    unsigned count;
    unsigned initialCount;
    Mesh* mesh;
    Material* material;
    float scale;
};

struct ParticleIterator
{
    ParticleBuilder* builder;
    bool sorted;
    float minKey;
    float maxKey;
    float keys[2048];
    int count;
    void* particle;
    bool started;
    float lastKey;
};

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x3f0 / 8];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};

struct Binding;
struct MaterialOwner
{
    byte reserved[0xe0];
    MaterialSystem* materials;
};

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

struct MaterialSlot
{
    Material** material;
    Particle particles;
};

struct DrawPacket
{
    Binding* binding;
    MaterialSlot* material;
    ParticleIterator iterator;
};

struct ParticleEffect
{
    struct Methods
    {
        void* reserved[4];
        void (*Render)(ParticleEffect*, void*, DrawPacket*);
    }* methods;
};

struct Binding
{
    byte reserved[0x98];
    u16 particleCount;
    byte reserved9a[6];
    ParticleEffect* effect;
    MaterialOwner* materialOwner;
};

struct Context
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Context*);
        void* reserved10[(0x98 - 0x10) / 8];
        void (*Bind)(Context*, Material*, MaterialOwner*);
        void* reserveda0[(0x2a0 - 0xa0) / 8];
        Mesh* (*BeginMesh)(Context*, MeshDesc*, int);
        void (*EndMesh)(Context*, unsigned);
        void* reserved2b0[(0x300 - 0x2b0) / 8];
        void (*DrawMesh)(Context*, MeshDesc*, int);
    }* methods;
};

struct RenderContextRef
{
    Context* context;

    FORCEINLINE explicit RenderContextRef(MaterialSystem* system)
        : context(system->methods->GetRenderContext(system)) {}

    FORCEINLINE ~RenderContextRef()
    {
        if (context)
            context->methods->Release(context);
    }
};

extern "C" u32 g_ParticlesDrawn_168592CFC;
extern "C" void Error_140464C60(const char*, ...);

// Sort by depth using the range recorded during rendering.
static DECOMP_NOINLINE void SortParticles_14072D810(void*, MaterialSlot* material, const float* keys, int count, float minKey, float maxKey)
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

// @decomp va=0x14072d470 symbol=DrawMaterialParticles_14072D470 status=cleaned name=CLegacyParticleEffectBinding::DrawMaterialParticles subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned DrawMaterialParticles_14072D470(Binding* self, void* renderArgs, bool sort, MaterialSlot* material, float scale)
{
    RenderContextRef render(self->materialOwner->materials);
    MeshDesc desc;
    desc.count = 0;
    ParticleBuilder builder;
    builder.material = nullptr;
    builder.mesh = nullptr;
    {
        RenderContextRef inner(self->materialOwner->materials);
        auto* context = inner.context;
        context->methods->Bind(context, *material->material, self->materialOwner);
        desc.format = 0x2000111;
        desc.vertexSize = 0x24;
        builder.mesh = context->methods->BeginMesh(context, &desc, 0);
        if (!builder.mesh)
        {
            return 0;
        }
        builder.material = *material->material;
        builder.initialCount = desc.count;
        builder.scale = scale;
        builder.count = 0;
    }

    const u16 particleCount = self->particleCount;
    if (particleCount > 2048)
        Error_140464C60("CLegacyParticleEffectBinding::DrawMaterialParticles: too many particles (%d should be less than %d)",
                        static_cast<int>(particleCount), 2048);

    DrawPacket packet;
    ParticleIterator& iterator = packet.iterator;
    iterator.lastKey = 0.0f;
    iterator.minKey = 1.0e24f;
    iterator.maxKey = -1.0e24f;
    iterator.particle = nullptr;
    iterator.started = false;
    iterator.count = 0;
    packet.binding = self;
    packet.material = material;
    iterator.builder = &builder;
    iterator.sorted = sort;
    self->effect->methods->Render(self->effect, renderArgs, &packet);

    g_ParticlesDrawn_168592CFC += self->particleCount;
    if (sort)
        SortParticles_14072D810(self, material, iterator.keys, iterator.count, iterator.minKey, iterator.maxKey);

    desc.count = builder.count;
    auto* context = render.context;
    context->methods->EndMesh(context, desc.count);
    if (desc.count > 0u)
        context->methods->DrawMesh(context, &desc, 0);
    return self->particleCount;
}
