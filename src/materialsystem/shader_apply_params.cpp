#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Description { u16 type, offset, flags; };
struct Value { byte header[16]; const char* name; };
struct Params { Description* descs; byte* base; };
struct Shader
{
    struct Methods
    {
        void* pad00[1];
        int (*Count)(Shader*);
        Value* (*Get)(Shader*, int);
        void* pad18[3];
        void (*Finish)(Shader*, Params*, byte*, void*);
    }* methods;
};
extern "C" void Apply_1403DC470(Description*, Description*, byte*, const char*, Value*);
}

// @decomp va=0x1403dfb40 symbol=Shader_ApplyParams status=cleaned name=Shader_ApplyParams subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_ApplyParams(void*, Shader* shader, Params* params, byte* skip, void* context)
{
    size_t count = shader->methods->Count(shader);
    for (size_t i = 0; i < count; ++i)
    {
        if (!skip[i])
        {
            u64 shaderLateBits;
            _addcarry_u64(0, reinterpret_cast<u64>(shader), 0, &shaderLateBits);
            shader = reinterpret_cast<Shader*>(shaderLateBits);
            auto* value = shader->methods->Get(shader, int(i));
            auto* desc = &params->descs[int(i)];
            params = reinterpret_cast<Params*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(params))));
            Apply_1403DC470(params->descs, desc, params->base + desc->offset, value->name, value);
        }
    }
    shader->methods->Finish(shader, params, skip, context);
}
