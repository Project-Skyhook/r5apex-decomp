#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Value
{
    u32 type, flags;
    union { int integer; float number; const char* string; };
};
struct Shared
{
    byte pad[0x4430];
    int context;
    byte gap[12];
    char* scratch;
    int capacity;
};
struct VM
{
    byte pad[0x54];
    u32 base;
    Value* frame;
    Shared* shared;
    byte gap[16];
    u32 top;
    byte gap2[12];
    Value* stack;
};
extern "C" int Miles_GetStackValueSize_141063A80(VM*, int);
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Miles_ParseFormat_14105F7A0(VM*, char*, const char*, int, int*);
extern "C" int FormatText_1401DBD00(char*, const char*, ...);
extern "C" void* SQ_Realloc(void*, u32, u32, int);
extern "C" __declspec(noalias) bool GetTypedValue_141061510(VM*, int, u32, Value**);

static FORCEINLINE char* Scratch(Shared* s, int size)
{
    if (size > 0 && s->capacity < size)
    {
        int capacity = size + (size >> 1);
        s->scratch = static_cast<char*>(SQ_Realloc(s->scratch, s->capacity, capacity, s->context));
        s->capacity = capacity;
    }
    return s->scratch;
}
static FORCEINLINE const Value& Get(VM* vm, int index)
{
    return index >= 0 ? vm->frame[index - 1] : vm->stack[vm->top + index];
}
}

// @decomp va=0x14105f950 symbol=Format_14105F950 status=matched name=sqstd_format subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int Format_14105F950(VM* vm, int size, int newline, int* length, char** result)
{
    const char* text = vm->frame[1].string + 0x40;
    size = Miles_GetStackValueSize_141063A80(vm, 2) + 3;
    char* dest = Scratch(vm->shared, size);
    int i = 0;
    int out = 0;
    int width;
    _ReadWriteBarrier();
    width = 0;
    int arg = 3;

    // The string lookup finishes before the new scratch size is needed.
    union ScratchSlot { Value* value; int size; };
    int integer;
    float number;
    const char* string;

    while (text[i])
    {
        if (text[i] != '%')
        {
            dest[out++] = text[i++];
            continue;
        }
        if (text[i + 1] == '%')
        {
            dest[out++] = '%';
            i += 2;
            continue;
        }
        if (arg > int(vm->top - vm->base))
            return Miles_RaiseError_1410651E0(vm, "not enough parameters for the given format string");
        char fmt[24];
        i = Miles_ParseFormat_14105F7A0(vm, fmt, text, i + 1, &width);
        if (i < 0)
            return -1;
        ScratchSlot slot;
        int type, extra;
        switch (text[i])
        {
        case 's':
        {
            slot.value = nullptr;
            if (!GetTypedValue_141061510(vm, arg, 0x08000010, &slot.value))
                return Miles_RaiseError_1410651E0(vm, "string expected for the specified format");
            string = slot.value->string + 0x40;
            extra = Miles_GetStackValueSize_141063A80(vm, arg) + 1 + width;
            type = 's';
            break;
        }
        case 'c': case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
        {
            const Value& value = Get(vm, arg);
            if (!(value.type & 0x04000000))
                return Miles_RaiseError_1410651E0(vm, "integer expected for the specified format");
            integer = value.type == 0x05000004 ? int(value.number) : value.integer;
            type = 'i';
            extra = 101 + width;
            break;
        }
        case 'f': case 'g': case 'e': case 'G': case 'E':
        {
            const Value& value = Get(vm, arg);
            if (!(value.type & 0x04000000))
                return Miles_RaiseError_1410651E0(vm, "float expected for the specified format");
            number = value.type == 0x05000002 ? float(value.integer) : value.number;
            type = 'f';
            extra = 101 + width;
            break;
        }
        default:
            return Miles_RaiseError_1410651E0(vm, "invalid format");
        }
        ++i;
        size += extra + 1;
        slot.size = size;
        dest = Scratch(vm->shared, slot.size);
        switch (type)
        {
        case 's': out += FormatText_1401DBD00(dest + out, fmt, string); break;
        case 'i': out += FormatText_1401DBD00(dest + out, fmt, integer); break;
        case 'f': out += FormatText_1401DBD00(dest + out, fmt, number); break;
        }
        size = slot.size;
        ++arg;
    }
    if (newline && (!out || dest[out - 1] != '\n'))
        dest[out++] = '\n';
    *length = out;
    dest[out] = 0;
    *result = dest;
    return 0;
}
