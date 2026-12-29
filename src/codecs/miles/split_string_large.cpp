// Source Engine codecs/miles script runtime: splits strings by delimiter tokens.
#include <cstring>
#include "tier0/platform.h"


namespace
{
struct Object
{
    u8 reserved[0x30];
    int length;
    u8 pad[12];
    u8 gap[8];
    const char* Text() const { return reinterpret_cast<const char*>(this) + 0x40; }
    int count;
    u8 unused[4];
    int size, used;
};
struct Value { int type, extra; Object* object; };
struct Shared
{
    u8 reserved[0x4430];
    int allocator;
    u8 pad[12];
    char* buffer;
    int capacity;
};
struct VM { u8 reserved[0x58]; Value* args; Shared* shared; };
extern "C" int OtherSize_1410615D0(VM*, int);
extern "C" int Error_1410651E0(VM*, const char*);
extern "C" const char EmptyDelimiter_1415B5C68[];
extern "C" char* Resize_14108D990(char*, int, int, int);
extern "C" char* Token_1411BC25C(char*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE int Size(VM* vm, const Value& value)
{
    switch (value.type)
    {
    case 0x8000010:
    case 0x8000400: return value.object->length;
    case 0x8000040: return value.object->size;
    case 0xa000020: return value.object->used;
    case 0xa000080: return value.object->count;
    default: return OtherSize_1410615D0(vm, value.type);
    }
}
}

// @decomp va=0x141060010 symbol=Miles_SplitString_141060010 status=cleaned name=Miles_SplitString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SplitString_141060010(VM* vm)
{
    const char* text = vm->args[1].object->Text();
    const char* delimiters = vm->args[2].object->Text();
    if (!Size(vm, vm->args[2]))
        return Error_1410651E0(vm, EmptyDelimiter_1415B5C68);

    int length = Size(vm, vm->args[1]) + 1;
    Shared* shared = vm->shared;
    if (length > 0 && shared->capacity < length)
    {
        int capacity = length + (length >> 1);
        shared->buffer = Resize_14108D990(shared->buffer, shared->capacity, capacity, shared->allocator);
        shared->capacity = capacity;
    }
    char* buffer = shared->buffer;
    std::memcpy(buffer, text, length);
    char* token = Token_1411BC25C(buffer, delimiters);
    NewArray_141062040(vm, 0);
    while (token)
    {
        PushString_141061A50(vm, token, -1);
        Append_1410621F0(vm, -2);
        token = Token_1411BC25C(nullptr, delimiters);
    }
    return 1;
}
