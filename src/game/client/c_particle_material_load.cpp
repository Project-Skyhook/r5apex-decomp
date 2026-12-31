#include "client_particle_manager.h"

using namespace ClientParticles;

// @decomp va=0x140732710 symbol=ParticleMaterial_Load_140732710 status=cleaned name=ParticleMaterial_Load subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleMaterial_Load_140732710(Manager* self, MaterialEntry* entry)
{
    if (entry->material)
        return;
    const char* name = nullptr;
    Tree* tree = &self->tree;
    for (int i = First(tree); i != 0xffff; i = Next(tree, i))
    {
        if (self->tree.nodes[u16(i)].entry == entry)
        {
            name = self->tree.nodes[u16(i)].key;
            break;
        }
    }
    Material* material = self->system->methods->Find(self->system, name, 0, 5, true, nullptr);
    entry->material = material;
    if (material)
    {
        material->methods->AddRef(material);
        ScopedContext context(self->system);
        context.Bind(material, self);
        Material* base = material->methods->GetBase(material);
        if (base != material)
        {
            if (!*entry->base)
            {
                *entry->base = base;
                base->methods->AddRef(base);
            }
        }
        else
            *entry->base = material;
    }
}
