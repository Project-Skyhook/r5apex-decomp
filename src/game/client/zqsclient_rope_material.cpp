// @decomp-flags /fp:precise /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Material
{
    struct Table
    {
        void* beforeAddRef[12];
        void (*AddRef)(Material*);
        void (*Release)(Material*);
        void* beforeFormat[(0xf0-0x70)/8];
        u64 (*GetFormat)(Material*);
        void* beforeCheck[(0x160-0xf8)/8];
        bool (*NeedsFormatCheck)(Material*);
    }* table;
};
struct Materials
{
    struct Table {
        void* reserved[0x338/8];
        Material* (*Find)(Materials*,const char*,void*,int,bool,void*);
    }* table;
};
struct Vec { float x,y,z; };
struct Bounds
{
    byte pad0[0x10];
    Vec minimum,maximum;
    byte pad1[0x44-0x28];
    float radius;
};
struct Rope
{
    byte pad0[0x458];
    Bounds bounds;
    byte pad1[0xb50-0x4a0];
    unsigned flags;
    byte pad2[0xb80-0xb54];
    int count;
    byte pad3[0xdd8-0xb84];
    int requestedCount;
    byte pad4[0xe58-0xddc];
    Material* material;
};
extern "C"
{
    extern Materials* g_Materials_14D40B378;
    void UpdateBounds_1407F12F0(Bounds*);
    void UpdateRopeState_1408865C0(Rope*);
    void FinishRopeInit_1406C3880(Rope*);
}
}

// @decomp va=0x1406c3ae0 symbol=InitRopeMaterial_1406C3AE0 status=matched name=InitRopeMaterial subsys=client_entities
extern "C" void InitRopeMaterial_1406C3AE0(Rope* self,const char* name)
{
    auto* materials = g_Materials_14D40B378;
    self->material = materials->table->Find(materials,name,nullptr,10,true,nullptr);
    self->material->table->AddRef(self->material);
    if (self->material->table->NeedsFormatCheck(self->material))
    {
        if (self->material->table->GetFormat(self->material) == 0x2000101)
            goto materialReady;
        self->material->table->GetFormat(self->material);
        self->material->table->GetFormat(self->material);
    }

    {
        self->material->table->Release(self->material);
        materials = g_Materials_14D40B378;
        Material* material;
        if ((_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 10)) & 1))
            material = materials->table->Find(materials,"cable/zipline",nullptr,10,true,nullptr);
        else
            material = materials->table->Find(materials,"cable/cable",nullptr,10,true,nullptr);
        self->material = material;
        material->table->AddRef(material);
    }

materialReady:
    int count = self->requestedCount;
    if (count < 2)
        count = 2;
    else if (count > 15)
        count = 15;
    self->requestedCount = count;
    self->count = count;

    Bounds& bounds = self->bounds;
    if (-10.0f != bounds.minimum.x || -10.0f != bounds.minimum.y || -10.0f != bounds.minimum.z ||
        10.0f != bounds.maximum.x || 10.0f != bounds.maximum.y || 10.0f != bounds.maximum.z)
    {
        auto& minimum = static_cast<volatile Vec&>(bounds.minimum);
        auto& maximum = static_cast<volatile Vec&>(bounds.maximum);
        minimum.x = -10.0f;
        minimum.y = -10.0f;
        minimum.z = -10.0f;
        maximum.x = 10.0f;
        maximum.y = 10.0f;
        maximum.z = 10.0f;
        bounds.radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(1200.0f))) * 0.5f;
        UpdateBounds_1407F12F0(&bounds);
    }
    UpdateRopeState_1408865C0(self);
    FinishRopeInit_1406C3880(self);
}
