// Source Engine codecs/miles script VM: unpacks tagged runtime values from script storage.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Type
{
    int kind;
    int reserved;
    union
    {
        Type* definition;
        struct { int count, element; };
    };
};

struct Value
{
    union
    {
        struct { u64 tag; union { u64 bits; int integer; float number; }; };
        struct { unsigned type; int x, y, z; };
    };
};

struct Object
{
    char pad[0x48];
    Value slots[1];
};

extern "C" int GetFieldCount_140B2D190(Type*);
extern "C" void UnpackStruct_141067100(void*, Type*, Object*, int, const char*, int, int*);
}

// @decomp va=0x141066e30 symbol=Miles_UnpackValue_141066E30 status=cleaned name=Miles_UnpackValue subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_UnpackValue_141066E30(void* state, Type* type, Object* obj, int index, const char* src, int size, int* used)
{
    _addcarry_u32(0, index, 0, (unsigned*)&index);
    _addcarry_u64(0, u64(obj), 0, (u64*)&obj);
    switch (type->kind)
    {
    case 0:
    {
        Value& value = obj->slots[index];
        switch (type->count)
        {
        case 0x40000:
            value.type = 0x40000;
            value.x = reinterpret_cast<const int*>(src)[0];
            value.y = reinterpret_cast<const int*>(src)[1];
            value.z = reinterpret_cast<const int*>(src)[2];
            *used = 12;
            return;
        case 0x1000008:
            value.type = 0x1000008;
            value.integer = *src;
            *used = 1;
            return;
        case 0x5000002:
        {
            int number = *reinterpret_cast<const int*>(src);
            value.bits = 0;
            value.tag = 0x5000002;
            value.integer = number;
            *used = 4;
            return;
        }
        case 0x5000004:
        {
            float number = *reinterpret_cast<const float*>(src);
            value.bits = 0;
            value.number = number;
            value.tag = 0x5000004;
            *used = 4;
            return;
        }
        }
        return;
    }
    case 1:
    {
        int bytes;
        int stride = GetFieldCount_140B2D190(type + type->element);
        *used = 0;
        for (int i = 0; i < type->count; ++i)
        {
            Miles_UnpackValue_141066E30(state, type + type->element, obj, index, src, size, &bytes);
            *used += bytes;
            src += bytes;
            index += stride;
            size -= bytes;
        }
        return;
    }
    case 2:
        UnpackStruct_141067100(state, type->definition, obj, index, src, size, used);
        return;
    case 4:
        if (*src)
        {
            int bytes;
            Miles_UnpackValue_141066E30(state, type + type->count, obj, index, src + 1, size - 1, &bytes);
            *used = bytes + 1;
        }
        else
        {
            Value& value = obj->slots[index];
            value.tag = 0x1000001;
            value.bits = 0;
            *used = 1;
        }
        return;
    }
}
