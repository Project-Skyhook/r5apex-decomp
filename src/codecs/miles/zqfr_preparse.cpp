// Preparse functions, constants, variables and typedefs in a script.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>

namespace
{
struct Type { int kind; byte data[12]; };
struct Shared
{
    byte pad[0x4004];
    bool frozen;
    Type* defaultType;
    byte gap[0x130];
    void* globals;
    byte reserved[0x68];
    void* locals;
    byte space[0x50];
    Type* types;
};
struct Parser
{
    int state, token;
    byte pad[0x18];
    byte lexer[0x14];
    int previous;
    byte gap[0x348];
    int globalCount, reserved;
    bool globalizeAll, found, flag;
    struct VM { byte data[0x60]; Shared* shared; }* vm;

    FORCEINLINE void Next();
};
struct Object
{
    virtual void Unused();
    virtual void Release();
    unsigned refs;
};
struct Value
{
    u32 tag, pad;
    union { Object* object; int number; };
    FORCEINLINE Value() : tag(0x1000001), pad(0), object(nullptr) {}
    FORCEINLINE Value(const Value& other)
    {
        _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&other));
        if (tag & 0x8000000)
            ++other.object->refs;
    }
    FORCEINLINE Value(int n) : tag(0x5000002), pad(0), object(nullptr) { number = n; }
    FORCEINLINE void Drop()
    {
        if ((tag & 0x8000000) && --object->refs == 0)
            object->Release();
    }
};
struct Binding : Value
{
    FORCEINLINE ~Binding()
    {
        if (tag & 0x8000000)
        {
            Object* obj = object;
            if (--obj->refs == 0)
                obj->Release();
        }
    }
};
struct Identifier
{
    union { Value name; };
    int line, column;
    FORCEINLINE Identifier() {}
};

extern "C" int NextToken_14108B7B0(void*);
FORCEINLINE void Parser::Next() { token = NextToken_14108B7B0(lexer); }
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);
extern "C" Type* OptionalType_14106D940(Parser*, bool, bool, bool);
extern "C" void ParseTyped_141076820(Parser*, Type*, bool, bool, bool);
extern "C" void ParseNamed_141076E20(Parser*, bool, bool);
extern "C" bool UnnamedStruct_140B2D1F0(Type*);
extern "C" void ParseFunction_14106B740(Parser*, Type*, bool, bool, bool);
extern "C" void ParseConst_14106ECB0(Parser*, bool, bool, bool);
extern "C" void ExpectIdentifier_141069280(Parser*, Identifier*);
extern "C" Type* ReadType_14106C9A0(Parser*, Type**, int*, bool, bool, bool, bool);
extern "C" Type* Resolve_140B351F0(Shared*, Type*);
extern "C" void CheckName_14106AF10(Parser*, Identifier*);
extern "C" void Bind_14106ACB0(Parser*, Identifier*, bool, Value*);
extern "C" void Insert_140B37490(void*, const Value&, const Value&);
extern "C" void ParseVariable_14106C170(Parser*, Type*, bool, bool);

static FORCEINLINE void MapType(Parser* parser, Identifier& id, Type* type, bool global)
{
    Value name(id.name);
    u64 delta;
    _subborrow_u64(0, u64(type), u64(parser->vm->shared->types), &delta);
    // The identifier storage is free once the name has been retained.
    Value& index = *new (&id) Value(int(__int64(delta) >> 4));
    Shared* table = parser->vm->shared;
    _addcarry_u64(0, u64(table), 0, (u64*)&table);
    Insert_140B37490(global ? table->globals : table->locals, name, index);
    index.Drop();
    name.Drop();
}
}

// @decomp va=0x14106a890 symbol=PreparseDeclaration_14106A890 status=cleaned name=SQCompiler::PreparseFunctionConstOrGlobalVar subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void PreparseDeclaration_14106A890(Parser* parser, bool global, bool skip)
{
    int token = parser->token;
    if (token == 0x144 || token == 0x143)
        parser->Next();
    Type* type = nullptr;
    if (!((parser->token == 0x166 || parser->token == 0x11d) && global && parser->previous != 0x144) &&
        parser->token != 0x174)
        type = OptionalType_14106D940(parser, global, true, skip);
    if (token == 0x144)
    {
        if (!type)
            type = parser->vm->shared->defaultType;
        ParseTyped_141076820(parser, type, global, false, skip);
    }
    else if (token == 0x143)
        ParseNamed_141076E20(parser, global, skip);
    else if (parser->token == 0x11d)
    {
        if (!type)
            type = parser->vm->shared->defaultType;
        else if (global)
            Error_141068FB0(parser, "Global function declarations should not be given a return type");
        if (UnnamedStruct_140B2D1F0(type))
            Error_141068FB0(parser, "Cannot use unnamed structs as function return types");
        if (global && parser->globalizeAll)
            Error_141068FB0(parser, "Global function declarations aren't allowed with globalize_all_functions");
        parser->found = true;
        if (global)
            ++parser->globalCount;
        else
            parser->flag = false;
        parser->Next();
        ParseFunction_14106B740(parser, type, global || parser->globalizeAll, global, skip);
    }
    else if (parser->token == 0x166)
    {
        parser->Next();
        ParseConst_14106ECB0(parser, true, true, skip);
    }
    else if (parser->token == 0x174)
    {
        parser->Next();
        Identifier id;
        ExpectIdentifier_141069280(parser, &id);
        Type types[64];
        Type* cursor = types;
        int count = 64;
        Type* raw = ReadType_14106C9A0(parser, &cursor, &count, true, global, false, false);
        type = Resolve_140B351F0(parser->vm->shared, raw);
        if (type->kind == 3)
            Error_141068FB0(parser, "Typedefs may not be references; remove &");
        if (!skip && !parser->vm->shared->frozen)
        {
            Binding value;
            CheckName_14106AF10(parser, &id);
            Bind_14106ACB0(parser, &id, true, &value);
            if (global)
                MapType(parser, id, type, true);
            else
                MapType(parser, id, type, false);
        }
    }
    else
    {
        if (!type)
            type = parser->vm->shared->defaultType;
        ParseVariable_14106C170(parser, type, !global, skip);
    }
}

