// Gathers model LOD draw entries across body parts using skin remap indices and cached materials.
#include "tier0/platform.h"

namespace
{
struct Mesh { int material; byte pad[28]; int index; byte rest[56]; };
struct Model { byte pad[76]; int count, offset; byte rest[52]; };
struct Body { int name, count, base, offset; };
struct Header { byte pad[224]; int skinCount, families, skinOffset, count, offset; };
struct Strip { byte pad[48], data[36], flags, rest[43]; };
struct Group { int count; Strip* strips; };
struct Table { Group* groups; void* unknown; };
struct Material
{
    struct Methods { void* pad[18]; int (*Check)(Material*, int); }* methods;
};
struct Cache { void* unknown; Table* tables; byte pad[32]; Material** materials; };
struct Draw { Material* material; void* reserved; Strip* strip; byte* data; };
}

// @decomp va=0x140456430 symbol=GatherDraws_140456430 status=cleaned name=Model_GatherDraws subsys=engine_core
extern "C" unsigned GatherDraws_140456430(void*, Header* header, Cache* cache, int skin, int lod, int flag, Draw* output, unsigned capacity)
{
    unsigned count = 0;
    short* indices = (short*)((byte*)header + header->skinOffset) + skin * header->skinCount;
    Group* groups = cache->tables[lod].groups;
    Material** materials = cache->materials;
    for (int i = 0; i < header->count; ++i)
    {
        Body* body = (Body*)((byte*)header + header->offset) + i;
        Model* model = (Model*)((byte*)body + body->offset);
        for (int j = 0; j < model->count; ++j)
        {
            Mesh* mesh = (Mesh*)((byte*)model + model->offset) + j;
            Group& group = groups[mesh->index];
            Material* material = materials[indices[mesh->material]];
            if (material->methods->Check(material, flag))
            {
                for (int k = 0; k < group.count; ++k)
                {
                    Strip* strip = group.strips + k;
                    if (strip->flags & 16)
                        continue;
                    if (count == capacity)
                        goto done;
                    output[count].strip = strip;
                    output[count].data = strip->data;
                    output[count].material = material;
                    output[count].reserved = nullptr;
                    ++count;
                }
            }
        }
    }
done:
    return count;
}
