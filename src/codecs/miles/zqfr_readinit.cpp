// Parse nested script initializers for arrays and structures.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Object
{
    virtual void Unused();
    virtual void Release();
    unsigned refs;
    byte pad[0x2c];
    u64 hash;
    char text[1];
};
struct Raw
{
    int tag;
    int detail;
    union { Object* object; int number; float real; };
};

struct Value : Raw
{
    FORCEINLINE Value()
    {
        tag = 0x1000001;
        detail = 0;
        object = nullptr;
    }
    FORCEINLINE Value(const Raw& other)
    {
        *static_cast<Raw*>(this) = other;
        if (tag & 0x8000000)
            ++object->refs;
    }
    FORCEINLINE ~Value()
    {
        if (tag & 0x8000000)
        {
            Object* old = object;
            if (--old->refs == 0)
                old->Release();
        }
    }
    FORCEINLINE void Assign(const Raw& other)
    {
        if (other.tag & 0x8000000)
            ++other.object->refs;
        if (tag & 0x8000000)
        {
            Object* old = object;
            *static_cast<Raw*>(this) = other;
            if (--old->refs == 0)
                old->Release();
        }
        else
            *static_cast<Raw*>(this) = other;
    }
    FORCEINLINE u64 Hash() const
    {
        switch (tag)
        {
        case 0x1000008:
        case 0x5000002: return number;
        case 0x5000004: return int(real);
        case 0x8000010:
        case 0x8000400: return object->hash;
        default: return (intptr_t(object) >> 3) ^ detail;
        }
    }
};
struct Entry
{
    Raw value;
    Raw key;
    int next;
};
struct Table
{
    byte pad[0x48];
    Entry* entries;
    int capacity;

    FORCEINLINE Entry* Find(const Value& key)
    {
        if (key.tag == 0x1000001)
            return nullptr;
        int i = int(key.Hash() & (capacity - 1));
        Entry* found = nullptr;
        do
        {
            Entry* item = entries + i;
            if (item->key.object == key.object && item->key.tag == key.tag && item->key.detail == key.detail)
            {
                found = item;
                break;
            }
            i = item->next;
        } while (i != -1);
        return found;
    }
    FORCEINLINE bool Lookup(const Value& key, Value& result)
    {
        Entry* item = Find(key);
        if (!item)
            return false;
        result.Assign(item->value);
        return true;
    }
};
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[0x18];
    int line, column;
    u8 gap[8];
    const char* text;
    u8 pad[0x340];
    struct VM { u8 pad[0x60]; u8* shared; }* vm;
};

extern "C" __declspec(noalias) int NextToken_14108B7B0(void*);
extern "C" const char* CurrentName_141069130(Parser*, char*);
extern "C" const char* TokenName_141069040(Parser*, int, char*);
extern "C" const char UnexpectedToken_1415B6818[];
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);

static FORCEINLINE void Expect(Parser* parser, int token)
{
    if (parser->token != token)
    {
        char actual[128], expected[128];
        Error_141068FB0(parser, UnexpectedToken_1415B6818,
                        TokenName_141069040(parser, token, expected),
                        CurrentName_141069130(parser, actual));
    }
    parser->token = NextToken_14108B7B0(parser->lexer);
}


struct Identifier { Raw name; int line, column; };
struct Type;
struct Field { Type* type; u64 data; };
struct Definition
{
    byte reserved[0x48];
    Object* name;
    byte pad[8];
    Field* fields;
    byte gap[16];
    Table* table;
};
struct Type
{
    int kind, flags;
    union
    {
        Definition* definition;
        struct { int count, offset; };
    };
};

static FORCEINLINE bool Aggregate(Type* type)
{
    switch (type->kind)
    {
    case 1:
    case 2: return true;
    default: return false;
    }
}
extern "C" Raw* Intern_141086AA0(void*, Raw*, const char*, int);
extern "C" void Scalar_1410767C0(Parser*, bool);
extern "C" __declspec(noreturn) void NameError_141069010(Parser*, Identifier*, const char*, ...);
extern "C" const char ExpectedName_1415B6830[];
extern "C" const char MissingField_1415B7440[];

static FORCEINLINE void ReadName(Parser* parser, Identifier& id)
{
    if (parser->token != 0x102 && parser->token != 0x136)
    {
        char actual[128];
        Error_141068FB0(parser, ExpectedName_1415B6830, CurrentName_141069130(parser, actual));
    }
    Raw name;
    id.name = *Intern_141086AA0(parser->arena, &name, parser->text, -1);
    id.line = parser->line;
    id.column = parser->column;
    parser->token = NextToken_14108B7B0(parser->lexer);
}
}

// @decomp va=0x14106da50 symbol=ReadInitializer_14106DA50 status=cleaned name=SQCompiler::ReadInitializer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void ReadInitializer_14106DA50(Parser* parser, Type* type)
{
    while (!Aggregate(type))
    {
        if (type->kind != 3)
        {
            Scalar_1410767C0(parser, true);
            return;
        }
        type += type->count;
    }

    switch (type->kind)
    {
    case 2:
        Expect(parser, '{');
        while (parser->token != '}')
        {
            if (parser->token == 0x138)
            {
                parser->token = NextToken_14108B7B0(parser->lexer);
                break;
            }
            Identifier id;
            ReadName(parser, id);
            Value result;
            if (!type->definition->table->Lookup(id.name, result))
            {
                Object* owner = type->definition->name;
                const char* message = MissingField_1415B7440;
                _ReadWriteBarrier();
                _addcarry_u64(0, u64(message), 0, (u64*)&message);
                Object* fieldName = id.name.object;
                NameError_141069010(parser, &id, message, owner->text, fieldName->text);
            }
            Field* field = type->definition->fields + unsigned(result.number);
            Expect(parser, '=');
            ReadInitializer_14106DA50(parser, field->type);
            if (parser->token == ',')
                parser->token = NextToken_14108B7B0(parser->lexer);
        }
        Expect(parser, '}');
        break;
    case 1:
        Expect(parser, '[');
        if (!type->count)
        {
            if (parser->token == 0x138)
                parser->token = NextToken_14108B7B0(parser->lexer);
            Expect(parser, ']');
            return;
        }
        for (int i = 0; ; ++i)
        {
            if (parser->token == 0x138)
            {
                parser->token = NextToken_14108B7B0(parser->lexer);
                break;
            }
            ReadInitializer_14106DA50(parser, type + type->offset);
            if (i == type->count - 1)
            {
                if (parser->token == ',')
                    parser->token = NextToken_14108B7B0(parser->lexer);
                break;
            }
            Expect(parser, ',');
        }
        Expect(parser, ']');
        break;
    }
}

