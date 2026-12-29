#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct String
{
    byte reserved[48];
    int length;
    byte pad[12];
    char text[1];
};
struct __declspec(align(16)) Input
{
    int type;
    int x;
    union { int integer; float number; String* str; struct { int y, z; }; };
};
struct Handle
{
    Value value;
    int refs;
};
#pragma pack(push, 4)
struct Output
{
    union
    {
        float number;
        int integer;
        bool flag;
        char* string;
        Handle* handle;
        int vector[3];
    };
    u16 flags;
    short type;
};
#pragma pack(pop)
struct Heap;
struct Methods
{
    void* unused;
    void* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
static FORCEINLINE void* Allocate(size_t size)
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    return Heap_14D40B538->methods->allocate(Heap_14D40B538, size);
}
}

// @decomp va=0x1410598c0 symbol=Miles_ToVariant_1410598C0 status=matched name=sub_1410598c0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_ToVariant_1410598C0(Input* input, Output* out)
{
    switch (input->type)
    {
    case 0x1000001:
        out->type = 0;
        break;
    case 0x1000008:
    {
        bool flag = input->integer != 0;
        out->type = 6;
        out->flag = flag;
        break;
    }
    case 0x40000:
        out->type = 3;
        out->vector[0] = input->x;
        out->vector[1] = input->y;
        out->vector[2] = input->z;
        break;
    case 0x5000002:
    {
        int n = input->integer;
        out->type = 5;
        out->integer = n;
        break;
    }
    case 0x5000004:
    {
        float n = input->number;
        out->type = 1;
        out->number = n;
        break;
    }
    case 0x8000010:
    {
        int length = input->str->length + 1;
        out->type = 34;
        out->string = static_cast<char*>(Allocate(length));
        memcpy(out->string, input->str->text, length);
        out->flags |= 1;
        break;
    }
    default:
    {
        out->type = 35;
        Handle* handle = static_cast<Handle*>(Allocate(sizeof(Handle)));
        handle->refs = 0;
        _ReadWriteBarrier();
        struct Packed { __m128 v; };
        *reinterpret_cast<__unaligned Packed*>(&handle->value) = *reinterpret_cast<const Packed*>(input);
        out->flags |= 1;
        out->handle = handle;
        break;
    }
    }
    return true;
}
