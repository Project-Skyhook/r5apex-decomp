#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct Node
{
    int op, value, child, next;
};
struct Match { const char* begin; int length; };
struct Regex
{
    const char* end;
    const char* begin;
    void* context;
    int start;
    Node* nodes;
    byte pad[8];
    int count;
    Match* matches;
    int captures;
};
struct Instance
{
    byte reserved[0x50];
    Regex* regex;
};
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
extern "C" const char* Match_14105EF90(Regex*, Node*, const char*, Node*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void PushMatch_141060380(VM*, const char*, const char*, const char*);

static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text)
{
    if (arg->type != 0x08000010)
    {
        Value type;
        type.tag = 0x1000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}
}

// @decomp va=0x141060730 symbol=RegexCapture_141060730 status=cleaned name=RegexCapture subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int RegexCapture_141060730(VM* vm)
{
    Regex* regex = nullptr;
    if (!(vm->args->type & 0x408000))
        Miles_RaiseError_1410651E0(vm, "the object is not a class instance");
    else
        regex = reinterpret_cast<Instance*>(vm->args->object)->regex;
    int start = 0;
    // The VM reports a type error before assigning the output pointer on invalid input.
    const char* text;
    StringArgument(vm, &vm->args[1], &text);

    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) > 2)
    {
        Value& arg = vm->args[2];
        if (arg.type & 0x4000000)
            start = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    }

    const char* p = text + start;
    const char* end = p + strlen(p);
    int index = regex->start;
    if (p >= end)
        goto done;
    regex->begin = p;
    regex->end = end;
    do
    {
        const char* cursor = p;
        while (index != -1)
        {
            regex->captures = 0;
            cursor = Match_14105EF90(regex, regex->nodes + index, cursor, nullptr);
            if (!cursor)
                break;
            index = regex->nodes[index].next;
        }
        ++p;
        if (cursor)
        {
            int count = regex->count;
            NewArray_141062040(vm, 0);
            Match result;
            for (int i = 0; i < count; ++i)
            {
                if (i >= 0 && i < regex->count)
                    result = regex->matches[i];
                if (result.length > 0)
                    PushMatch_141060380(vm, text, result.begin, result.begin + result.length);
                else
                    PushMatch_141060380(vm, text, text, text);
                Append_1410621F0(vm, -2);
            }
            return 1;
        }
    } while (p != end);
done:
    return 0;
}

