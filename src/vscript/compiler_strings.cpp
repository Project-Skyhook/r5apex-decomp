#include "vscript/script_numeric.h"

namespace SQCompilerStrings
{
using ScriptNumeric::RefCounted;

struct Value
{
    u32 type, flags;
    union { RefCounted* object; int integer; };
};
static_assert(sizeof(Value) == sizeof(ScriptNumeric::Value), "Compiler value size");

struct StringPool
{
    byte reserved[0x4048];
    void* strings;
};
struct String : RefCounted
{
    byte reserved[0x18];
    StringPool* owner;
};
struct Compiler
{
    byte reserved[0x4460];
    void* literals;
    byte pad[0x4510 - 0x4468];
    StringPool* shared;
};

extern "C" String* InternScriptString_140B34C60(void*, const char*, int);
extern "C" void Insert_140B37490(void*, const Value*, const Value*);

struct Temporary : Value
{
    FORCEINLINE ~Temporary()
    {
        if ((type & 0x08000000) && --object->refs == 0)
            object->Release();
    }
};

// @decomp va=0x141086aa0 symbol=Intern_141086AA0 status=cleaned name=InternLiteral subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Value* Intern_141086AA0(Compiler* compiler, Value* result, const char* text, int length)
{
    StringPool* shared = compiler->shared;
    String* str = InternScriptString_140B34C60(shared->strings, text, length);
    str->owner = shared;
    Temporary key;
    key.type = 0x08000010;
    key.flags = 0;
    key.object = str;
    ++str->refs;
    {
        // Keep the string alive in the literal table for the duration of compilation.
        Temporary value;
        value.type = 0x05000002;
        value.flags = 0;
        value.object = nullptr;
        value.integer = 1;
        Insert_140B37490(compiler->literals, &key, &value);
    }
    *result = key;
    return result;
}
}
