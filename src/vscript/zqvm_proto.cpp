// Squirrel VM: restores serialized function prototype metadata and native bindings.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

};


struct Type
{
    u64 key;
    void* data;
};
union TypeRef
{
    int index;
    Type* ptr;
};
struct Parameter
{
    Object name;
    TypeRef type;
    byte info[16];
};
struct Local
{
    u64 info;
    Object name;
    Object value;
    TypeRef type;
};
struct Proto;
struct State
{
    byte pad[0x4208];
    Type* types;
    byte reserved[0x78];
    Proto* first;
};
template<class T>
struct Array
{
    int count;
    T* data;
};
struct Proto
{
    void* methods;
    u32 refs;
    byte info[28];
    Proto* next;
    Proto* prev;
    State* owner;
    Proto* self;
    Object sourceName;
    Object name;
    TypeRef returnType;
    Object description;
    byte header[12];
    int parameterCount;
    Parameter* parameters;
    byte code[16];
    Array<Object> literals;
    Array<Object> outerValues;
    Array<Object> functions;
    Array<TypeRef> types;
    Array<Local> locals;
    Array<Object> defaults;
    Array<u64> nativeRefs;
};
struct Native
{
    u64 id;
    u64 value;
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_ProtoMethods_14241D5F8;
extern "C" Native g_Natives_169689A60[];
extern "C" void RestoreBase_141094030(Proto*, Proto*, const Object**, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const Object**, int);
extern "C" void SQFunctionProto_LinkPointers(Proto*);

static FORCEINLINE Type* ResolveType(TypeRef value)
{
    return g_State_1660AB2E8->types + value.index;
}
static FORCEINLINE u64 ResolveNative(u64 id)
{
    if (!id)
        return 0;
    u32 slot = u32(id) & 8191;
    u32 idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot));
    if (g_Natives_169689A60[slot].id != id)
    {
        u32 key;
        _addcarry_u32(0, u32(id), 0, &key);
        do
        {
            slot = u32(++key) & 8191;
            _addcarry_u32(0, slot, 0, &idx);
        } while (g_Natives_169689A60[slot].id != id);
    }
    return g_Natives_169689A60[idx].value;
}
}

// @decomp va=0x141094a00 symbol=RestoreProto_141094A00 status=cleaned name=RestoreProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreProto_141094A00(Proto* proto, Proto* source, const Object** cursor, int context)
{
    RestoreBase_141094030(proto, source, cursor, context);
    proto->methods = g_ProtoMethods_14241D5F8;
    proto->next = nullptr;
    proto->prev = nullptr;
    proto->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    proto->next = state->first;
    if (state->first)
        state->first->prev = proto;
    state->first = proto;
    RestoreObject_141097690(&proto->sourceName, &source->sourceName, cursor, context);
    RestoreObject_141097690(&proto->name, &source->name, cursor, context);
    proto->returnType.ptr = ResolveType(source->returnType);
    RestoreObject_141097690(&proto->description, &source->description, cursor, context);
    proto->self = proto;
    SQFunctionProto_LinkPointers(source);
    SQFunctionProto_LinkPointers(proto);

    for (int i = 0; i < source->parameterCount; ++i)
    {
        Parameter& src = source->parameters[i];
        Parameter& param = proto->parameters[i];
        RestoreObject_141097690(&param.name, &src.name, cursor, context);
        param.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->literals.count; ++i)
        RestoreObject_141097690(proto->literals.data + i, source->literals.data + i, cursor, context);
    for (int i = 0; i < source->outerValues.count; ++i)
        RestoreObject_141097690(proto->outerValues.data + i, source->outerValues.data + i, cursor, context);
    for (int i = 0; i < source->functions.count; ++i)
        RestoreObject_141097690(proto->functions.data + i, source->functions.data + i, cursor, context);
    for (int i = 0; i < source->locals.count; ++i)
    {
        Local& src = source->locals.data[i];
        Local& local = proto->locals.data[i];
        RestoreObject_141097690(&local.name, &src.name, cursor, context);
        RestoreObject_141097690(&local.value, &src.value, cursor, context);
        local.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->defaults.count; ++i)
        RestoreObject_141097690(proto->defaults.data + i, source->defaults.data + i, cursor, context);
    for (int i = 0; i < source->types.count; ++i)
        proto->types.data[i].ptr = ResolveType(source->types.data[i]);
    for (int i = 0; i < source->nativeRefs.count; ++i)
    {
        u64& value = proto->nativeRefs.data[i];
        u64 id = source->nativeRefs.data[i];
        if ((id & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
            value = ResolveNative(id);
    }
    --proto->refs;
}
