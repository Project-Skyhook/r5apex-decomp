#include "mathlib/vector.h"

namespace
{
template<class T>
struct VectorCommand
{
    void* context;
    T* destination;
    T value;
};

static FORCEINLINE byte* AlignCommand(byte* cursor)
{
    const u32 padding = (0u - static_cast<u32>(reinterpret_cast<uintptr_t>(cursor))) & 7u;
    return cursor + padding;
}
}

// @decomp va=0x1407b5000 symbol=Apply_1407B5000 status=cleaned name=ApplyVector2DCommand subsys=client_entities
extern "C" byte* Apply_1407B5000(byte* cursor)
{
    cursor = AlignCommand(cursor);
    auto* command = reinterpret_cast<VectorCommand<Vector2D>*>(cursor);
    byte* next = cursor + sizeof(VectorCommand<Vector2D>);
    float x = command->value.x;
    float y = command->value.y;
    auto* destination = command->destination;
    destination->x = x;
    destination->y = y;
    return next;
}

// @decomp va=0x1407b5030 symbol=Apply_1407B5030 status=cleaned name=ApplyVectorCommand subsys=client_entities
extern "C" byte* Apply_1407B5030(byte* cursor)
{
    cursor = AlignCommand(cursor);
    auto* command = reinterpret_cast<VectorCommand<Vector>*>(cursor);
    byte* next = cursor + sizeof(VectorCommand<Vector>);
    float x = command->value.x;
    float z = command->value.z;
    float y = command->value.y;
    auto* destination = command->destination;
    destination->x = x;
    destination->y = y;
    destination->z = z;
    return next;
}

// @decomp va=0x1407b5060 symbol=Apply_1407B5060 status=cleaned name=ApplyVector4DCommand subsys=client_entities
extern "C" byte* Apply_1407B5060(byte* cursor)
{
    cursor = AlignCommand(cursor);
    auto* command = reinterpret_cast<VectorCommand<Vector4D>*>(cursor);
    byte* next = cursor + sizeof(VectorCommand<Vector4D>);
    float x = command->value.x;
    float w = command->value.w;
    float z = command->value.z;
    float y = command->value.y;
    auto* destination = command->destination;
    destination->x = x;
    destination->y = y;
    destination->z = z;
    destination->w = w;
    return next;
}
