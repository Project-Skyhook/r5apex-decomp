// Queries model material pointers filtered by skin, bodygroup, and optional LOD level.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Material;
struct Mesh
{
    int material;
    byte pad[88];
};
struct Model
{
    byte pad[76];
    int count, offset;
    byte rest[52];
};
struct Part
{
    int name, count, base, offset;
};
struct Header
{
    byte pad[224];
    int skinCount, families, skins, partCount, parts;
    FORCEINLINE Part* GetPart(int index)
    {
        if (index >= partCount || index < 0)
            index = 0;
        return reinterpret_cast<Part*>(reinterpret_cast<byte*>(this) + parts) + index;
    }
};
struct Group
{
    int count;
    byte pad[12];
};
struct Level
{
    Group* groups;
    byte pad[8];
};
struct Detail
{
    void* pad;
    Level* levels;
};
struct Materials
{
    Material** list;
};
struct Models
{
    struct Methods
    {
        void* pad[13];
        Header* (*Get)(Models*, u16, bool);
        void* pad2[4];
        Detail* (*GetDetail)(Models*, u16);
        void* reserve;
        Materials* (*GetMaterials)(Models*, u16);
    }* methods;
};
extern "C" Models* g_Models_14D40B328;
}

// @decomp va=0x140457440 symbol=GetMaterials_140457440 status=cleaned name=Model_GetMaterials subsys=engine_core
extern "C" int GetMaterials_140457440(void*, u16 handle, int skin, int body, int lod, int limit, Material** out)
{
    int count = 0;
    Materials* materials = g_Models_14D40B328->methods->GetMaterials(g_Models_14D40B328, handle);
    if (!materials)
        return 0;
    Level* level = nullptr;
    if (lod >= 0)
    {
        Detail* detail = g_Models_14D40B328->methods->GetDetail(g_Models_14D40B328, handle);
        if (!detail)
            return 0;
        level = &detail->levels[lod];
    }
    Header* header = g_Models_14D40B328->methods->Get(g_Models_14D40B328, handle, false);
    Material** list = materials->list;
    if (skin >= header->families || skin < 0)
        skin = 0;
    short* table = reinterpret_cast<short*>(reinterpret_cast<byte*>(header) + header->skins) + skin * header->skinCount;
    for (int i = 0; i < header->partCount; ++i)
    {
        Part* part = header->GetPart(i);
        int index = (body / part->base) % part->count;
        Model* model = reinterpret_cast<Model*>(reinterpret_cast<byte*>(part) + part->offset) + index;
        for (int j = 0; j < model->count; ++j)
        {
            if (lod >= 0 && level->groups[j].count <= 0)
                continue;
            Mesh* mesh = reinterpret_cast<Mesh*>(reinterpret_cast<byte*>(model) + model->offset) + j;
            Material* material = list[table[mesh->material]];
            int n = 0;
            for (; n < count; ++n)
                if (out[n] == material)
                    break;
            if (n < count)
                continue;
            out[count++] = material;
            if (count >= limit)
                return count;
        }
    }
    return count;
}
