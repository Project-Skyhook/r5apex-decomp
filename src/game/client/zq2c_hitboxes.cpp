#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec { float x,y,z; };
struct Matrix { float row[3][4]; };
struct HitboxSet { int name,count; };
struct Header { byte pad[0xb4]; int hitboxes; };
struct Studio { void* reserved; Header* header; };
struct Renderable
{
    struct Table
    {
        void* beforeOrigin[2];
        const Vec* (*Origin)(Renderable*);
        void* beforeModel[(0x58-0x18)/8];
        void* (*Model)(Renderable*);
        void* beforePrepare[(0x80-0x60)/8];
        bool (*Prepare)(Renderable*,void*,int,int,float);
    }* table;
};
struct Surface { byte pad[0x18]; void* material; byte padding[8]; };
struct Animating
{
    struct Table
    {
        void* beforeModel[2];
        void* (*Model)(Animating*);
    }* table;
    byte pad0[8];
    Renderable render;
    byte pad1[0x778-24];
    void* hitMaterial;
    byte pad2[0xb88-0x780];
    Surface* surfaces;
    byte pad3[0x1068-0xb90];
    const Matrix* bones;
    byte pad4[16];
    int count;
    byte pad5[0x10e0-0x1084];
    Studio* studio;
};
struct Hit
{
    __m128i origin;
    byte pad0[0xb8-16];
    void* model;
    byte pad1[0xd4-0xc0];
    short surface;
};
struct Trace
{
    byte pad0[0x90];
    __m128 origin;
    byte pad1[0xe0-0xa0];
    __m128i splatted[3];
    byte pad2[0x2d8-0x110];
    Hit* hit;
};
extern "C"
{
    void UpdateStudio_1407CA870(Animating*);
    void TraceHitboxes_1401D5BF0(Trace*,Studio*,const HitboxSet*,const Matrix**,void*);
    bool HasValidTrace_1405F5580(Animating*);
}
static FORCEINLINE void SetOrigin(Trace* trace,Hit* hit,__m128 origin)
{
    const __m128i packed = _mm_castps_si128(origin);
    const __m128i x = _mm_shuffle_epi32(packed,0x00);
    const __m128i y = _mm_shuffle_epi32(packed,0x55);
    const __m128i z = _mm_shuffle_epi32(packed,0xaa);
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[0]),_mm_castsi128_ps(x));
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[1]),_mm_castsi128_ps(y));
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[2]),_mm_castsi128_ps(z));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&trace->origin),packed);
    _mm_storeu_si128(&hit->origin,packed);
}
}

// @decomp va=0x1405f9600 symbol=TraceAnimatingHitboxes_1405F9600 status=cleaned name=TraceAnimatingHitboxes subsys=client_entities
extern "C" bool TraceAnimatingHitboxes_1405F9600(Animating* self,Trace* trace)
{
    if (!self->studio && self->render.table->Model(&self->render))
        UpdateStudio_1407CA870(self);
    auto* studio = self->studio;
    auto* header = studio->header;
    auto* hitboxes = reinterpret_cast<const HitboxSet*>(reinterpret_cast<byte*>(header)+header->hitboxes);
    if (!hitboxes || !hitboxes->count)
        return false;
    const Matrix* bones[256];
    if (self->render.table->Prepare(&self->render,nullptr,-1,0x100,0.0f))
    {
        for (int i = 0; i < self->count; ++i)
            bones[i] = &self->bones[i];
    }
    auto* model = self->table->Model(self);
    const __m128 original = _mm_loadu_ps(reinterpret_cast<const float*>(&trace->origin));
    const Vec* origin = self->render.table->Origin(&self->render);
    const auto shift = _mm_movelh_ps(_mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(origin))),_mm_load_ss(&origin->z));
    SetOrigin(trace,trace->hit,_mm_sub_ps(original,shift));
    TraceHitboxes_1401D5BF0(trace,studio,hitboxes,bones,model);
    SetOrigin(trace,trace->hit,original);
    if (HasValidTrace_1405F5580(self) && trace->hit->model == model)
    {
        if (void* material = self->surfaces[trace->hit->surface].material)
            self->hitMaterial = material;
    }
    return true;
}
