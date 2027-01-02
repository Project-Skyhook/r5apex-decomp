// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include <csetjmp>
#include <cstdarg>

namespace
{
using ScriptNumeric::RefCounted;
using ScriptNumeric::Value;

struct Parser;
struct Shared;
struct String;
struct FunctionDeclaration;
struct StringTable;
struct VM;
using ParserError = void (*)(Parser*, const char*, va_list);
using CompileError = void (*)(VM*, const char*, const char*, int, int);

constexpr u32 kNull = 0x01000001;
constexpr u32 kInteger = 0x05000002;
constexpr u32 kString = 0x08000010;
constexpr u32 kUnimplementedFunction = 0x08080000;
constexpr u32 kReference = 0x08000000;

struct String : RefCounted
{
    byte pad[24];
    Shared* owner;
    byte tail[16];
    char chars[1];
};

struct FunctionDeclaration
{
    byte pad[56];
    int line;
    byte reserved[12];
    String* name;
    byte tail[25];
    bool implemented;
};
struct TableNode
{
    Value value, key;
    TableNode* next;
};
struct Table
{
    byte pad[72];
    TableNode* nodes;
    int capacity;
};

struct TableSet
{
    Value values[7];
};
struct TableSetVector
{
    int context;
    TableSet* storage;
    u32 count, capacity;
};
struct FileTables
{
    TableSet* set;
    RefCounted* tables[7];

};
struct Shared
{
    byte pad[16456];
    StringTable* strings;
    byte beforeGlobals[208];
    Table* globals;
    byte beforeLocals[56];
    Table* locals;
    TableSetVector fileTables;
    FileTables current;
    byte beforeTypeTable[168];
    void* typeTable;
    byte beforeError[264];
    bool error;
    CompileError errorCallback;
    FORCEINLINE void Clear()
    {
        current.set = nullptr;
        current.tables[0] = nullptr;
        current.tables[1] = nullptr;
        current.tables[2] = nullptr;
        current.tables[3] = nullptr;
        current.tables[4] = nullptr;
        current.tables[5] = nullptr;
        current.tables[6] = nullptr;
    }

};
struct VM
{
    byte pad[96];
    Shared* shared;
    byte beforeError[136];
    Value error;
};
struct FunctionState
{
    byte pad[17512];
    Value functionName, source;
    int line;
    byte beforeShared[132];
    Shared* shared;
    byte beforeExpression[24];
    void* expression;
    int expressionSize;
    byte tail[36];
};
struct Lexer
{
    byte pad[24];
    int line, column;
    byte remainder[384];
};
struct Parser
{
    int stateFlags, token;
    FunctionState* state;
    Value source;
    Lexer lexer;
    bool reportError;
    byte beforeIf[11];
    int ifDepth;
    byte beforeError[160];
    const char* errorText;
    byte beforeJump[8];
    jmp_buf errorJump;
    int globalCount, reserved;
    bool globalizeAll, foundGlobal, beforeFunctions;
    bool typedMode, defaultTypes;
    byte reservedFlags[2];
    bool typeOnly;
    VM* vm;

    FORCEINLINE void Next();
};

static_assert(offsetof(String, owner) == 40 && offsetof(String, chars) == 64, "String layout");
static_assert(offsetof(FunctionDeclaration, name) == 72 && offsetof(FunctionDeclaration, implemented) == 105, "Function declaration layout");
static_assert(sizeof(TableNode) == 40 && offsetof(Table, capacity) == 80, "Table layout");
static_assert(offsetof(TableSetVector, count) == 16, "File table vector layout");
static_assert(offsetof(Shared, globals) == 16672 && offsetof(Shared, current) == 16768, "Shared table layout");
static_assert(offsetof(Shared, typeTable) == 17000 && offsetof(Shared, errorCallback) == 17280, "Shared error layout");
static_assert(offsetof(VM, error) == 240, "VM error layout");
static_assert(sizeof(FunctionState) == 0x4560 && offsetof(FunctionState, expressionSize) == 17720, "Function state layout");
static_assert(offsetof(Parser, lexer) == 32 && offsetof(Parser, reportError) == 448, "Parser lexer layout");
static_assert(offsetof(Parser, ifDepth) == 460 && offsetof(Parser, errorText) == 624, "Parser error layout");
static_assert(offsetof(Parser, errorJump) == 640 && offsetof(Parser, vm) == 912, "Parser layout");

extern "C" FunctionState* InitFuncState_141084270(FunctionState*, Shared*, FunctionState*, ParserError, Parser*, Lexer*, int);
extern "C" void DestroyFuncState_141087830(FunctionState*);
extern "C" __declspec(noreturn) void Miles_DispatchScriptError_141068FA0(Parser*, const char*, va_list);
extern "C" String* Intern_140B34C60(StringTable*, const char*, int);
extern "C" TableSet* SQVec70_PushBackGS2(TableSetVector*, const TableSet&);
extern "C" void SQObjBlock7_DtorGS(TableSet*);
extern "C" void SQSharedState_InitExtra_140B2FBF0(Shared*, TableSet*);
extern "C" void Insert_140B37490(Table*, const Value&, const Value&);
extern "C" int NextToken_14108B7B0(Lexer*);
extern "C" void PreparseDeclaration_14106A890(Parser*, bool, bool);
extern "C" void HandlePreprocessor_1410791A0(Parser*);
extern "C" void Miles_ParseStaticAssert_141076510(Parser*);
extern "C" void* SQCompiler_HandleStructToken(Parser*, bool);
extern "C" const char* CurrentName_141069130(Parser*, char*);
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);

FORCEINLINE void Parser::Next()
{
    token = NextToken_14108B7B0(&lexer);
}
FORCEINLINE void Release(RefCounted* object)
{
    _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
    if (!object->refs)
        object->Release();
}
FORCEINLINE void Retain(const Value& value)
{
    if (value.type & kReference)
        ++value.object->refs;
}
FORCEINLINE void Drop(const Value& value)
{
    if (value.type & kReference)
    {
        auto* old = value.object;
        if (!(old->refs += 0xffffffffu))
            value.object->Release();
    }
}
FORCEINLINE void Directives(Parser* parser)
{
    for (int token = parser->token; token >= 352 && token <= 356; token = parser->token)
        HandlePreprocessor_1410791A0(parser);
}
}

// @decomp va=0x14106a050 symbol=SQCompiler_Preparse_14106A050 status=cleaned name=SQCompiler::Preparse subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQCompiler_Preparse_14106A050(Parser* parser, int context)
{
    parser->typedMode = true;
    parser->defaultTypes = true;
    VM* vm = parser->vm;
    parser->ifDepth = 0;
    parser->reserved = 0;
    parser->typeOnly = false;

    FunctionState function;
    InitFuncState_141084270(&function, vm->shared, nullptr,
        Miles_DispatchScriptError_141068FA0, parser, &parser->lexer, context);

    Shared* shared = parser->vm->shared;
    String* main = Intern_140B34C60(shared->strings, "main", -1);
    Value mainName;
    mainName.tag = kString;
    mainName.object = main;
    main->owner = shared;
    main->refs += 2;
    ScriptNumeric::ReplaceSlot(function.functionName, mainName);
    Release(main);
    parser->state = &function;
    Retain(parser->source);
    ScriptNumeric::ReplaceSlot(function.source, parser->source);
    parser->state->line = 0;

    // The compiler reports errors by jumping back to this scope.
    if (setjmp(parser->errorJump) == 0)
    {
        Shared* shared = parser->vm->shared;
        TableSet tables{};
        tables.values[0].tag = kNull;
        tables.values[0].object = nullptr;
        tables.values[1].tag = kNull;
        tables.values[1].object = nullptr;
        tables.values[2].tag = kNull;
        tables.values[2].object = nullptr;
        tables.values[3].tag = kNull;
        tables.values[3].object = nullptr;
        tables.values[4].tag = kNull;
        tables.values[4].object = nullptr;
        tables.values[5].tag = kNull;
        tables.values[5].object = nullptr;
        tables.values[6].tag = kNull;
        tables.values[6].object = nullptr;
        shared->current.set = SQVec70_PushBackGS2(&shared->fileTables, tables);
        SQObjBlock7_DtorGS(&tables);
        SQSharedState_InitExtra_140B2FBF0(shared, shared->current.set);

        int index = static_cast<int>(shared->fileTables.count - 1);
        Table* locals = shared->locals;
        Value fileIndex;
        fileIndex.object = nullptr;
        fileIndex.integer = index;
        fileIndex.tag = kInteger;
        Insert_140B37490(locals, parser->source, fileIndex);
        Drop(fileIndex);

        TableSet* record = shared->current.set;
        shared->current.tables[0] = record->values[3].object;
        shared->current.tables[1] = record->values[2].object;
        shared->current.tables[2] = record->values[0].object;
        shared->current.tables[3] = record->values[1].object;
        shared->current.tables[4] = record->values[4].object;
        shared->current.tables[5] = record->values[5].object;
        shared->current.tables[6] = record->values[6].object;

        FunctionState* state = parser->state;
        parser->globalCount = 0;
        parser->foundGlobal = false;
        parser->beforeFunctions = true;
        parser->globalizeAll = false;
        state->expression = state->shared->typeTable;
        state->expressionSize = 0;

        parser->Next();
        Directives(parser);
        if (parser->token == 376)
        {
            parser->typedMode = false;
            parser->Next();
            Directives(parser);
        }

        for (int token = parser->token; token > 0; token = parser->token)
        {
            switch (token)
            {
            case 357:
                parser->Next();
                if (!parser->beforeFunctions)
                    Error_141068FB0(parser, "globalize_all_functions must be before all other functions");
                if (parser->foundGlobal)
                    Error_141068FB0(parser, "Global function declarations aren't allowed with globalize_all_functions");
                parser->globalizeAll = true;
                break;
            case 351:
                if (!parser->beforeFunctions)
                    Error_141068FB0(parser, "Global declarations must be before all other functions");
                parser->Next();
                PreparseDeclaration_14106A890(parser, true, false);
                break;
            case 258: case 285: case 323: case 324:
            case 359: case 360: case 361: case 362: case 363:
            case 364: case 365: case 366: case 367: case 368:
            case 372: case 374:
                PreparseDeclaration_14106A890(parser, false, false);
                break;
            case 123:
            {
                const int openingLine = parser->lexer.line;
                parser->Next();
                int depth = 1;
                do
                {
                    if (parser->token == 123)
                        ++depth;
                    else if (parser->token == 125)
                        --depth;
                    parser->Next();
                } while (depth > 0 && parser->token > 0);
                if (depth > 0)
                    Error_141068FB0(parser, "Mismatched \"%c\" starting on line %i", '{', openingLine);
                break;
            }
            case 358:
                SQCompiler_HandleStructToken(parser, false);
                break;
            case 330:
                Miles_ParseStaticAssert_141076510(parser);
                break;
            case 352: case 353: case 354: case 355: case 356:
                HandlePreprocessor_1410791A0(parser);
                break;
            case 376:
                Error_141068FB0(parser, "\"untyped\" must be the first keyword in the file");
            default:
                char tokenName[128];
                Error_141068FB0(parser, "Only functions, consts, or global variables are allowed at file scope (found %s)",
                               CurrentName_141069130(parser, tokenName));
            }
        }

        if (parser->globalCount > 0)
        {
            int i = 0;
            Table* globals = parser->vm->shared->globals;
            const int capacity = globals->capacity;
            if (capacity > 0)
            {
                TableNode* node = globals->nodes;
                for (; i < capacity; ++i, ++node)
                {
                    if (node->value.type == kUnimplementedFunction)
                    {
                        auto* declaration = reinterpret_cast<FunctionDeclaration*>(node->value.object);
                        if (!declaration->implemented)
                        {
                            parser->lexer.line = declaration->line;
                            parser->lexer.column = 0;
                            auto* current = reinterpret_cast<FunctionDeclaration*>(node->value.object);
                            Error_141068FB0(parser, "Global function \"%s\" was not implemented in the same file",
                                           current->name->chars);
                        }
                    }
                }
            }
        }
        if (parser->ifDepth)
            Error_141068FB0(parser, "Unmatched #IF in this file");

        parser->vm->shared->Clear();
        DestroyFuncState_141087830(&function);
        return true;
    }

    parser->vm->shared->error = true;
    parser->vm->shared->Clear();
    if (parser->reportError)
    {
        VM* vm = parser->vm;
        CompileError callback = vm->shared->errorCallback;
        if (callback)
        {
            const char* source = parser->source.type == kString
                ? static_cast<String*>(parser->source.object)->chars : "unknown";
            callback(vm, parser->errorText, source, parser->lexer.line, parser->lexer.column);
        }
    }
    Shared* errors = parser->vm->shared;
    String* text = Intern_140B34C60(errors->strings, parser->errorText, -1);
    Value error;
    error.tag = kString;
    error.object = text;
    text->owner = errors;
    ++error.object->refs;
    Value& slot = parser->vm->error;
    ++text->refs;
    if (slot.type & kReference)
    {
        auto* old = slot.object;
        slot = error;
        if (!(old->refs += 0xffffffffu))
            old->Release();
    }
    else
        slot = error;
    if (!(text->refs += 0xffffffffu))
        text->Release();
    DestroyFuncState_141087830(&function);
    return false;
}
