// Source Engine: Invokes the proxy callback for a decoded vector property.
#include "tier0/platform.h"

#include <xmmintrin.h>

namespace
{
struct Property
{
    byte pad[0x58];
    int flags;
};

struct VectorValue
{
    float x, y, z;
};

struct DecodeContext
{
    float previous[4];
    byte reserved[16];
    VectorValue value;
    byte pad[12];
    struct Proxy
    {
        byte reserved[0x48];
        void (*apply)(DecodeContext*, void*, VectorValue*);
    }* proxy;
    byte storage[16];
    void* object;
    VectorValue* output;
    Property* property;
    void* reader;
};

extern "C" float DecodeFloat_1402167B0(DecodeContext*, Property*, void*);
extern "C" void ReadNormal_14047B860(void*, VectorValue*);

FORCEINLINE void Decode(DecodeContext* context, Property* property, void* reader, VectorValue* out)
{
    if (!(property->flags & 0x20))
    {
        __m128 previous = _mm_loadu_ps(context->previous);
        context->previous[0] = previous.m128_f32[0];
        out->x = DecodeFloat_1402167B0(context, property, reader);
        context->previous[0] = previous.m128_f32[1];
        out->y = DecodeFloat_1402167B0(context, property, reader);
        context->previous[0] = previous.m128_f32[2];
        out->z = DecodeFloat_1402167B0(context, property, reader);
    }
    else
        ReadNormal_14047B860(reader, out);
}
}

// @decomp va=0x140217270 symbol=DecodeVectorProxy_140217270 status=cleaned name=DecodeVectorProxy subsys=engine_core

extern "C" DECOMP_NOINLINE void DecodeVectorProxy_140217270(DecodeContext* context)
{
    Decode(context, context->property, context->reader, &context->value);
    if (context->proxy && context->proxy->apply)
        context->proxy->apply(context, context->object, context->output);
    else
        *context->output = context->value;
}
