#include "tier0/platform.h"

namespace
{
struct Color { float r, g, b, a; };
struct Settings
{
    byte pad[0x38];
    Color color;
    byte rest[0xf0];
    int modes[3], active;
};
struct Header { byte pad[0xa0]; int bones; };
struct Model { Settings* settings; void *bones, *cache; Header* header; };
#pragma pack(push, 1)
struct Strip
{
    int count, first;
    byte pad[8];
    short bones;
    byte rest[17];
};
#pragma pack(pop)
struct Batch
{
    byte pad[48], data[32];
    int count;
    byte flags;
    Strip* strips;
    void* reserved;
    int* triangles;
    byte rest[16];
};
struct Group { int count; Batch* batches; };
struct Material
{
    struct Methods { void* pad[38]; bool (*Ready)(Material*); }* methods;
};
struct Context
{
    struct Methods
    {
        void* pad[76];
        void (*SetBones)(Context*, int);
        void* gap[27];
        void (*Draw)(Context*, Batch*, void*, byte*, int, int, Color*, int);
        void* rest[36];
        bool (*Bind)(Context*, void*, void*, u16, bool);
    }* methods;
};
}

static FORCEINLINE int DrawBatch(Model* model, Context* ctx, Batch* batch, void*, u16 id, bool flag, Color& color)
{
    if (model->header->bones == 1)
        ctx->methods->SetBones(ctx, 0);
    else if (!ctx->methods->Bind(ctx, model->bones, model->cache, id, flag))
        return 0;
    int triangles = 0;
    for (int j = 0; j < batch->count; ++j)
    {
        Strip* strip = &batch->strips[j];
        if (model->header->bones > 1)
            ctx->methods->SetBones(ctx, strip->bones);
        ctx->methods->Draw(ctx, batch, nullptr, batch->data, strip->first, strip->count, &color, 2);
        triangles += batch->triangles[j];
    }
    return triangles;
}

// @decomp va=0x140452690 symbol=DrawGroup_140452690 status=cleaned name=sub_140452690 subsys=engine_core
extern "C" int DrawGroup_140452690(Model* model, Context* ctx, void* data, Group* group, Material* material, u16 id, bool flag)
{
    void* drawData = data;
    if (material && !material->methods->Ready(material))
        return 0;
    Settings* settings = model->settings;
    int mode = settings->modes[settings->active];
    Color color;
    if (unsigned(mode - 2) > 3)
        color = settings->color;
    else
        color = Color{1,1,1,1};
    int total = 0;
    for (int i = 0; i < group->count; ++i)
    {
        Batch* batch = &group->batches[i];
        if (batch->flags & 16)
            continue;
        total += DrawBatch(model, ctx, batch, drawData, id, flag, color);
    }
    return total;
}
