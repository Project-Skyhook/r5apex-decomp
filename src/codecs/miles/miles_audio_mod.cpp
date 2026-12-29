// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_clear.h"
#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"
#include <new>

// --- Merged from zqfr_audio_tree.cpp ---
namespace src_m0 {
// Miles audio: purges nodes and frees storage for a CUtlRBTree.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

using namespace UtlTree;
extern "C" RBNode<u16, 24>* TreeLinks_14105B150(CUtlRBTree<u16, 24>*, u16);
}
// @decomp va=0x14105aeb0 symbol=Miles_PurgeTree_14105AEB0 status=cleaned name=Miles_PurgeTree subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_PurgeTree_14105AEB0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_14105B150>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_m0

// --- Merged from zqfr_capture.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zqfr_checkname.cpp ---
namespace src_m2 {
// Reject declarations that reuse existing constant, struct or typedef names.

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
struct Shared
{
    byte pad[0x4130];
    Table* globalStructs;
    void* reserved;
    Table* globalTypes;
    byte gap[0x60];
    Table* localStructs;
    Table* localTypes;
};
struct Parser
{
    u64 state;
    void* arena;
    byte pad[0x380];
    struct VM { byte gap[0x60]; Shared* shared; }* vm;
};
struct Identifier { Raw name; int line, column; };
extern "C" bool GetConstant_141085AE0(void*, Identifier*, Value*, int*);
extern "C" bool GetType_140B373C0(Table*, const Raw&, Value&);
extern "C" __declspec(noreturn) void NameError_141069010(Parser*, Identifier*, const char*, ...);

static FORCEINLINE bool HasType(Parser* parser, Identifier* id, Value& value, bool global)
{
    // Retain the name object until the type lookup completes.
    __m128 data = _mm_loadu_ps((float*)&id->name);
    unsigned held = _mm_cvtsi128_si32(_mm_castps_si128(data));
    Raw key;
    _mm_storeu_ps((float*)&key, data);
    _addcarry_u32(0, held, 0, &held);
    _ReadWriteBarrier();
    Object* object = key.object;
    held &= 0x8000000;
    _addcarry_u32(0, held, 0, &held);
    if (held)
        ++object->refs;
    Shared* shared = parser->vm->shared;
    _addcarry_u64(0, u64(shared), 0, (u64*)&shared);
    Table* types = global ? shared->globalTypes : shared->localTypes;
    bool found = GetType_140B373C0(types, key, value);
    if (held && --object->refs == 0)
        object->Release();
    return found;
}
}

// @decomp va=0x14106af10 symbol=CheckName_14106AF10 status=cleaned name=SQCompiler::CheckName subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CheckName_14106AF10(Parser* parser, Identifier* id)
{
    Value value;
    int slot;
    if (GetConstant_141085AE0(parser->arena, id, &value, &slot))
        NameError_141069010(parser, id, "Constant \"%s\" already exists", id->name.object->text);
    if (parser->vm->shared->globalStructs->Lookup(id->name, value))
        NameError_141069010(parser, id, "Struct \"%s\" already exists", id->name.object->text);
    if (parser->vm->shared->localStructs->Lookup(id->name, value))
        NameError_141069010(parser, id, "Struct \"%s\" already exists", id->name.object->text);
    if (HasType(parser, id, value, true))
        NameError_141069010(parser, id, "Typedef \"%s\" already exists", id->name.object->text);
    if (HasType(parser, id, value, false))
        NameError_141069010(parser, id, "Typedef \"%s\" already exists", id->name.object->text);
}
} // namespace src_m2

// --- Merged from zqfr_dispatch.cpp ---
namespace src_m3 {
// Dispatch and clear a script callback list.

using namespace ScriptNumeric;
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

namespace
{
extern "C" void Unlink_140B34440(void*, Value*);
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

template<bool inner = false>
static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = vm->top - 1;
    vm->top = index;
    u64 address;
    if (inner)
        address = u64(&vm->stack[index]);
    else
        _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

}

struct Callbacks { byte pad[0x60]; Value list; };
extern "C" int Next_141065D70(VM*);
extern "C" bool Call_1410A2540(VM*, Value&, int, u32, Value&, int, u32);
extern "C" const Value Empty_14131FFC0;

// @decomp va=0x14104bae0 symbol=DispatchCallbacks_14104BAE0 status=cleaned name=DispatchCallbacks subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void DispatchCallbacks_14104BAE0(VM* vm, void** current, Callbacks* callbacks)
{
    Value& list = callbacks->list;
    if (list.type == 0x1000001)
        return;
    void* saved = *current;
    *current = nullptr;
    PushObject(vm, list);
    if (list.type & 0x8000000)
        Unlink_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, &list);
    list = Empty_14131FFC0;
    PushNull(vm);
    while (Next_141065D70(vm) >= 0)
    {
        const Value& root = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm) + 0xe0);
        u32 i = vm->top++;
        Value& slot = vm->stack[i];
        if (root.type & 0x08000000)
            ++root.object->refs;
        ReplaceSlot(slot, root);
        Value result;
        result.tag = 0x1000001;
        result.object = nullptr;
        Value& fn = vm->stack[vm->top - 2];
        if (fn.type == 0x1000001 ||
            !Call_1410A2540(vm, fn, 1, vm->top - 1, result, 1, fn.type) ||
            !*reinterpret_cast<int*>(reinterpret_cast<byte*>(vm) + 0x134))
            Pop(vm);
        if ((result.type & 0x8000000) && !--result.object->refs)
            result.object->Release();
        // Drop the current key and callback.
        for (size_t count = 2; count; --count)
            Pop<true>(vm);
    }
    // Drop the list and iterator.
    for (size_t count = 2; count; --count)
        Pop(vm);
    *current = saved;
}
} // namespace src_m3

// --- Merged from zqfr_entity_queries.cpp ---
namespace src_m4 {
// Squirrel VM bindings for querying entity pairs, positions, and named values.

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_1423A29D0;

template<class Method>
static FORCEINLINE int QueryPair(VM* vm, Method method)
{
    const Value& param = vm->args[4];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[3].stringObject;
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(vm->args, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, other, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_14103FDC0(void*, void*, const char*, float);

// @decomp va=0x141044a90 symbol=SQ_QueryPair_141044A90 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_141044A90(VM* vm)
{
    return QueryPair(vm, EntityMethod_14103FDC0);
}

extern "C" float EntityMethod_141040B80(void*, void*, const char*, float);

// @decomp va=0x1410451a0 symbol=SQ_QueryPair_1410451A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1410451A0(VM* vm)
{
    return QueryPair(vm, EntityMethod_141040B80);
}

extern "C" float EntityMethod_1410408D0(void*, void*, const char*, float);

// @decomp va=0x1410452a0 symbol=SQ_QueryPair_1410452A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1410452A0(VM* vm)
{
    return QueryPair(vm, EntityMethod_1410408D0);
}

template<class Method>
static FORCEINLINE int QueryIndexed(VM* vm, Method method)
{
    const Value& param = vm->args[3];
    int value = param.type == 0x05000002 ? param.integer : int(param.number);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141041160(void*, const char*, int);

// @decomp va=0x141044fe0 symbol=SQ_QueryIndexed_141044FE0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryIndexed_141044FE0(VM* vm)
{
    return QueryIndexed(vm, EntityMethod_141041160);
}

extern "C" float EntityMethod_141040DC0(void*, const char*, int);

// @decomp va=0x1410450c0 symbol=SQ_QueryIndexed_1410450C0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryIndexed_1410450C0(VM* vm)
{
    return QueryIndexed(vm, EntityMethod_141040DC0);
}

template<class Method>
static FORCEINLINE int QueryScaled(VM* vm, Method method)
{
    const Value& param = vm->args[3];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141040660(void*, const char*, float);

// @decomp va=0x1410453a0 symbol=SQ_QueryScaled_1410453A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryScaled_1410453A0(VM* vm)
{
    return QueryScaled(vm, EntityMethod_141040660);
}

template<class Method>
static FORCEINLINE int QueryNamed(VM* vm, Method method)
{

    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141040420(void*, const char*);

// @decomp va=0x141045480 symbol=SQ_QueryNamed_141045480 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryNamed_141045480(VM* vm)
{
    return QueryNamed(vm, EntityMethod_141040420);
}

template<class Method>
static FORCEINLINE int QueryPosition(VM* vm, Method method)
{
    Value arg = vm->args[3];
    const char* name = vm->args[4].stringObject;
    void* entity = CastType(vm, &arg, &g_entityTag_1423A29D0);
    const Value& param = vm->args[1];
    int value = param.type == 0x05000002 ? param.integer : int(param.number);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(value, reinterpret_cast<const u8*>(&vm->args[2]) + 4, entity, name + 0x40);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141041BF0(int, const void*, void*, const char*);

// @decomp va=0x141044e20 symbol=SQ_QueryPosition_141044E20 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPosition_141044E20(VM* vm)
{
    return QueryPosition(vm, EntityMethod_141041BF0);
}

extern "C" float EntityMethod_141041930(int, const void*, void*, const char*);

// @decomp va=0x141044f00 symbol=SQ_QueryPosition_141044F00 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPosition_141044F00(VM* vm)
{
    return QueryPosition(vm, EntityMethod_141041930);
}
} // namespace src_m4

// --- Merged from zqfr_foreach.cpp ---
namespace src_m5 {
// Parse a foreach statement with an optional index variable.

namespace
{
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
struct Node
{
    int type;
    u8 reserved[36];
    int indexSlot, op;
    Node* first;
    Node* second;
};

extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* ParseExpression_141070DE0(Parser*);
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

extern "C" Node* Statement_14106FC50(Parser*);
struct Type { int kind, pad, tag; };
struct Record { u8 bytes[16]; };
extern "C" Type* ReadType_14106C9A0(Parser*, Record**, int*, int, bool, bool, bool);
extern "C" Type* Resolve_140B351F0(void*, Type*);
extern "C" void EnterScope_1410884A0(void*);
struct Name { u64 tag, object; };
struct Identifier { Name name; union { struct { int line, column; }; double position; }; };
extern "C" Name* Intern_141086AA0(void*, Name*, const char*, int);
extern "C" const char ExpectedName_1415B6830[];
extern "C" int AddLocal_141088040(void*, Identifier*, Type*, bool);

static FORCEINLINE Type* ParseType(Parser* parser, Record* records, Record*& cursor, int& available)
{
    cursor = records;
    available = 64;
    Type* type = ReadType_14106C9A0(parser, &cursor, &available, 0, false, false, false);
    if (!type)
        return nullptr;
    return Resolve_140B351F0(parser->vm->shared, type);
}

static FORCEINLINE void RequireName(Parser* parser)
{
    if (parser->token != 0x102 && parser->token != 0x136)
    {
        char actual[128];
        Error_141068FB0(parser, ExpectedName_1415B6830, CurrentName_141069130(parser, actual));
    }
}

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}
}

// @decomp va=0x141075400 symbol=Miles_ParseForeach_141075400 status=cleaned name=Miles_ParseForeach subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseForeach_141075400(Parser* parser)
{
    Node* node = NewNode_141087610(parser->arena, 0x25, 2);
    parser->token = NextToken_14108B7B0(parser->lexer);
    EnterScope_1410884A0(parser->arena);
    Expect(parser, '(');

    Record records[2][64];
    Record* cursor;
    int available;
    Type* valueType = ParseType(parser, records[0], cursor, available);
    RequireName(parser);
    Identifier value, key;
    Name name;
    Name* first = Intern_141086AA0(parser->arena, &name, parser->text, -1);
    int line = parser->line;
    int column = parser->column;
    value.line = line;
    name = *first;
    value.column = column;
    value.name = name;
    parser->token = NextToken_14108B7B0(parser->lexer);

    Type* keyType;
    bool implicit;
    if (parser->token == ',')
    {
        // The first identifier becomes the index. Preserve its source location.
        __m128d copy = _mm_loadu_pd(reinterpret_cast<const double*>(&name));
        _mm_storeu_pd(reinterpret_cast<double*>(&key.name), copy);
        keyType = valueType;
        copy = _mm_move_sd(_mm_setzero_pd(), _mm_load_sd(&value.position));
        _mm_store_sd(&key.position, copy);
        parser->token = NextToken_14108B7B0(parser->lexer);
        valueType = ParseType(parser, records[1], cursor, available);
        RequireName(parser);
        value.name = *Intern_141086AA0(parser->arena, &name, parser->text, -1);
        value.line = parser->line;
        value.column = parser->column;
        parser->token = NextToken_14108B7B0(parser->lexer);
        implicit = false;
    }
    else
    {
        keyType = nullptr;
        Name* index = Intern_141086AA0(parser->arena, &name, "@INDEX@", -1);
        key.line = line;
        key.column = column;
        key.name = *index;
        implicit = true;
    }
    Expect(parser, 0x118);
    node->first = ParseExpression_141070DE0(parser);
    Expect(parser, ')');
    node->indexSlot = AddLocal_141088040(parser->arena, &key, keyType, implicit);
    AddLocal_141088040(parser->arena, &value, valueType, false);
    key.name = *Intern_141086AA0(parser->arena, &name, "@ITERATOR@", -1);
    key.line = value.line;
    key.column = value.column;
    AddLocal_141088040(parser->arena, &key, *reinterpret_cast<Type**>(parser->vm->shared + 0x4008), true);
    EnterScope_1410884A0(parser->arena);
    node->second = Statement_14106FC50(parser);
    LeaveScope(parser->arena);
    LeaveScope(parser->arena);
    return node;
}
} // namespace src_m5

// --- Merged from zqfr_preparse.cpp ---
namespace src_m6 {
// Preparse functions, constants, variables and typedefs in a script.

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
} // namespace src_m6

// --- Merged from zqfr_readinit.cpp ---
namespace src_m7 {
// Parse nested script initializers for arrays and structures.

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
} // namespace src_m7

// --- Merged from zqfr_regex.cpp ---
namespace src_m8 {
using namespace ScriptNumeric;

namespace
{
struct Node
{
    int op, value, child, next;
};
struct Regex
{
    const char* end;
    const char* begin;
    void* context;
    int start;
    Node* nodes;
    byte pad[24];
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

// @decomp va=0x141060580 symbol=RegexSearch_141060580 status=cleaned name=RegexSearch subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int RegexSearch_141060580(VM* vm)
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
        const char* begin = p;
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
            PushMatch_141060380(vm, text, begin, cursor);
            return 1;
        }
    } while (p != end);
done:
    return 0;
}
} // namespace src_m8

// --- Merged from zqfr_savevm.cpp ---
namespace src_m9 {
// Save the script VM, cached objects and native bindings used by the audio system.

namespace
{
struct Object
{
    u32 type, flags;
    union { u64 key; int index; };
};
struct Entry { u64 key; int value; };
struct Bucket { Entry* entries; byte pad[24]; };
struct Table { Bucket* buckets; };
struct Native { u64 id, address; };
struct Node
{
    u16 left, right, parent, tag;
    u64 address, key;
};
struct Tree
{
    void* compare;
    Node* elements;
    byte pad[16];
    u16 root, count;
};
struct State
{
    void* vtable;
    void* vm;
    void* reserved;
    Object root;
    u64 stamp;
    byte pad[16];
    Tree bindings;
    byte gap[0x70];
    Object objects[37];
};
extern "C" State* g_AudioState_14D4EA680;
extern "C" Native g_NativeByPointer_169669A60[];
extern "C" Table g_KeyTable_1660AB280;
extern "C" int Miles_FindKey_1410525D0(Table*, const u64&);
extern "C" void WriteVM_141093CC0(void*, char**, int);
extern "C" Node* TreeLinks_14105B150(Tree*, u16);

static FORCEINLINE int Lookup(u64 key)
{
    Entry entry;
    entry.key = key;
    entry.value = 0;
    unsigned handle = Miles_FindKey_1410525D0(&g_KeyTable_1660AB280, entry.key);
    return g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value;
}

static FORCEINLINE void WriteObject(char*& output, const Object& value)
{
    *reinterpret_cast<Object*>(output) = value;
    Object* saved = reinterpret_cast<Object*>(output);
    if (saved->type & 0x8000000)
        saved->index = Lookup(saved->key);
    output += sizeof(Object);
}

static FORCEINLINE u16 Leftmost(Tree* tree, u16 index)
{
    while (TreeLinks_14105B150(tree, index)->left != 0xffff)
        index = TreeLinks_14105B150(tree, index)->left;
    return index;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (TreeLinks_14105B150(tree, index)->right != 0xffff)
        return Leftmost(tree, TreeLinks_14105B150(tree, index)->right);
    u16 parent = TreeLinks_14105B150(tree, index)->parent;
    while (TreeLinks_14105B150(tree, TreeLinks_14105B150(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_14105B150(tree, index)->parent;
    }
    return parent;
}

static FORCEINLINE u64 NativeId(u64 address)
{
    if (!address)
        return 0;
    u64 key = address >> 4;
    unsigned step = 0;
    int slot = key & 8191;
    while (g_NativeByPointer_169669A60[slot].address != address)
        slot = (static_cast<unsigned>(key) + ++step) & 8191;
    return g_NativeByPointer_169669A60[slot].id;
}
}

// @decomp va=0x141057730 symbol=Miles_SaveVM_141057730 status=cleaned name=Miles_SaveVM subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SaveVM_141057730(void*, char* output, int size)
{
    State* state = g_AudioState_14D4EA680;
    char* start = output;
    *reinterpret_cast<int*>(output) = 3;
    char* timestamp = output + 4;
    u64 stamp = state->stamp;
    output = timestamp;
    *reinterpret_cast<u64*>(timestamp) = stamp;
    void* vm = state->vm;
    output += 12;
    WriteVM_141093CC0(vm, &output, size - int(output - start));
    WriteObject(output, state->root);
    for (int i = 0; i < 37; ++i)
        WriteObject(output, state->objects[i]);

    Tree* tree = &state->bindings;
    *reinterpret_cast<int*>(output) = tree->count;
    u16 root = tree->root;
    output += 4;
    for (u16 index = Leftmost(tree, root); index != 0xffff; index = Next(tree, index))
    {
        *reinterpret_cast<u64*>(output) = NativeId(state->bindings.elements[index].address);
        int* destination = reinterpret_cast<int*>(output + 8);
        Node* elements = state->bindings.elements;
        output = reinterpret_cast<char*>(destination);
        u64 key = elements[index].key;
        _addcarry_u64(0, key, 0, &key);
        *destination = Lookup(key);
        output += 4;
    }
    return int(output - start);
}
} // namespace src_m9

// --- Merged from zqfr_script_calls.cpp ---
namespace src_m10 {
// Squirrel script bindings for custom smart-ammo fraction sources and named float values.

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" void SmartAmmo_SetCustomFractionSource(void*, void*, float);
extern "C" void Miles_RemoveEntityPairs_141045910(void*, void*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void EntityMethod_1410401B0(void*, const char*, float);

// @decomp va=0x1410473f0 symbol=SQ_SetCustomFractionSource status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_SetCustomFractionSource(VM* vm)
{
    const Value& time = vm->args[3];
    float seconds = time.type == 0x05000004 ? time.number : float(time.integer);
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(vm->args, &arg, &g_entityTag_1423A29D0);
    SmartAmmo_SetCustomFractionSource(first, other, seconds);
    return Finish(vm, 0);
}

// @decomp va=0x141044c70 symbol=SQ_ApplyNamedFloat status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ApplyNamedFloat(VM* vm)
{
    const Value& param = vm->args[3];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    EntityMethod_1410401B0(first, name + 0x40, value);
    return Finish(vm, 0);
}

// @decomp va=0x141047320 symbol=SQ_ClearCustomFractionSource status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ClearCustomFractionSource(VM* vm)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    if (!first)
        ScriptError_1408DDB70("SmartAmmo_Server_ClearCustomFractionSource: No source entity given\n");
    else
    {
        using GetWeapon = void* (*)(void*);
        void* weapon = (*static_cast<GetWeapon**>(first))[74](first);
        if (!weapon)
            ScriptError_1408DDB70("SmartAmmo_Server_ClearCustomFractionSource: Source weapon given is not a weapon\n");
        else
            Miles_RemoveEntityPairs_141045910(weapon, other);
    }
    return Finish(vm, 0);
}
} // namespace src_m10

// --- Merged from zqfr_scriptcall.cpp ---
namespace src_m11 {
// Call a script function with an optional receiver and output variant.

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = reinterpret_cast<volatile VM*>(vm)->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

struct Variant { byte data[14]; u16 type; };
struct ScriptState { byte pad[0xa78]; bool active; };
struct Script { void* table; VM* vm; ScriptState* state; Value error; byte gap[12]; int depth, mode; };
extern "C" void Prepare_1410555A0(Script*);
extern "C" void PushRaw_141065150(VM*, const Value&);
extern "C" void PushArg_141059660(Script*, Variant*);
extern "C" void SQ_PushActiveContext_M(Script*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" int MainThread_14171BC84, CurrentThread_1641E443C;
extern "C" int Deferred_14D4EE8BC, Active_14D4EE8B8;
extern "C" void ToVariant_1410598C0(const Value&, Variant*);
extern "C" bool Error_141055B50(Script*, VM*);
}

// @decomp va=0x141055bf0 symbol=ScriptCall_141055BF0 status=cleaned name=ScriptCall subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int ScriptCall_141055BF0(Script* script, Value* function, Variant* args, int count, Variant* output, Value* receiver)
{
    receiver = (Value*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(receiver)));
    if (script->state && !script->state->active)
        Prepare_1410555A0(script);
    if (function && script->error.type == 0x1000001)
    {
        PushObject(script->vm, *function);
        // The receiver and return value can share the same aligned slot.
        __declspec(align(16)) Value temp;
        if (receiver)
        {
            if ((receiver->object == (RefCounted*)-1 && receiver->type == ~0u && reinterpret_cast<u32*>(receiver)[1] == ~0u)
                || (receiver->type != 0xa000020 && receiver->type != 0xa008000))
            {
                Pop(script->vm);
                return -1;
            }
            temp = *receiver;
            PushRaw_141065150(script->vm, temp);
        }
        else
        {
            VM* vm = script->vm;
            const Value& root = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm) + 0xe0);
            u32 i = vm->top++;
            Value& slot = vm->stack[i];
            if (root.type & 0x08000000)
                ++root.object->refs;
            ReplaceSlot(slot, root);
        }
        for (int i = 0; i < count; ++i)
        {
            PushArg_141059660(script, args);
            ++args;
        }
        SQ_PushActiveContext_M(script);
        int status = Call_141065280(script->vm, count + 1, output != nullptr, 1);
        int* depth;
        if (!script->mode && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
            depth = &Deferred_14D4EE8BC;
        else
            depth = &Active_14D4EE8B8;
        --*depth;
        --script->depth;
        VM* vm = script->vm;
        if (status >= 0)
        {
            if (output)
            {
                temp = vm->stack[reinterpret_cast<volatile VM*>(vm)->top - 1];
                ToVariant_1410598C0(temp, output);
                vm = script->vm;
                for (size_t remaining = 2; remaining; --remaining)
                    Pop(vm);
            }
            else
                Pop(vm);
            return Error_141055B50(script, script->vm) ? -1 : 0;
        }
        Pop(vm);
    }
    if (output)
        output->type = 0;
    return -1;
}
} // namespace src_m11

// --- Merged from zqfr_signal.cpp ---
namespace src_m12 {
// Queue a script signal with its object and optional sender.

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = reinterpret_cast<volatile VM*>(vm)->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

struct Variant { byte data[14]; u16 type; };
struct Handle { Value object; int refs; };
struct Context
{
    void* methods;
    VM* vm;
    byte gap[0x24];
    int depth, mode, reserved;
    byte gap2[0x98];
    Value keys[40];
};
extern "C" void SQ_PushActiveContext_M(Context*);
extern "C" int MainThread_14171BC84, CurrentThread_1641E443C;
extern "C" int Deferred_14D4EE8BC, Active_14D4EE8B8;

static FORCEINLINE void Leave(Context* context)
{
    int* count;
    int depth;
    if (context->mode == 0 && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
    {
        depth = Deferred_14D4EE8BC;
        count = &Deferred_14D4EE8BC;
    }
    else
    {
        depth = Active_14D4EE8B8;
        count = &Active_14D4EE8B8;
    }
    --context->depth;
    *count = depth - 1;
}


struct Scheduler;
extern "C" Context* Global_14D4EA680;
extern "C" Scheduler* Schedulers_14131FFD0[];
extern "C" Value Null_142348B20;
extern "C" void NewTable_141061FB0(VM*);
extern "C" void Set_141064250(VM*, int);
extern "C" void PushArg_141059660(Context*, Variant*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Signal_14104AC30(VM*, Scheduler*, Handle*, Value*, Value*);
static FORCEINLINE void PushNull(VM* vm)
{
    unsigned i = vm->top++;
    Value& slot = vm->stack[i];
    if (Null_142348B20.type & 0x8000000)
        ++Null_142348B20.object->refs;
    ReplaceSlot(slot, Null_142348B20);
}
}

// @decomp va=0x14105a2d0 symbol=Signal_14105A2D0 status=cleaned name=ScriptSignal subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Signal_14105A2D0(void*, Handle* target, const char* name, Handle* sender, Handle* owner, Variant* value)
{
    Context* ctx = Global_14D4EA680;
    if (target) ++target->refs;
    if (sender) ++sender->refs;
    if (owner) ++owner->refs;
    SQ_PushActiveContext_M(ctx);
    NewTable_141061FB0(ctx->vm);
    // Fill the signal table before copying its handle off the VM stack.
    PushObject(ctx->vm, ctx->keys[29]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[4]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[0]);
    if (sender)
        PushObject(ctx->vm, sender->object);
    else
        PushNull(ctx->vm);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[36]);
    PushArg_141059660(ctx, value);
    Set_141064250(ctx->vm, -3);
    {
        VM* vm = ctx->vm;
        Value table = vm->stack[vm->top - 1];
        PushString_141061A50(vm, name, -1);
        vm = ctx->vm;
        Value top = vm->stack[vm->top - 1];
        SharedState* state = vm->shared;
        Value key;
        _mm_storeu_ps((float*)&key, _mm_loadu_ps((float*)&top));
        int index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(state) + 0x4430);
        Signal_14104AC30(vm, Schedulers_14131FFD0[index], target, &key, &table);
        vm = ctx->vm;
        for (size_t i = 2; i; --i)
            Pop(vm);
    }
    Leave(ctx);
    if (owner) --owner->refs;
    if (sender) --sender->refs;
    --target->refs;
}
} // namespace src_m12

// --- Merged from zqfr_stack.cpp ---
namespace src_m13 {
// Squirrel VM stack helpers for creating tables, arrays, objects, and strings

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void ReleaseObject(RefCounted* obj)
{
    u32 refs;
    _addcarry_u32(0, obj->refs, ~0u, &refs);
    obj->refs = refs;
    if (!refs)
        obj->Release();
}

static FORCEINLINE void PushObject(VM* vm, const Value& value)
{
    // The temporary and the destination slot each take a reference.
    RefCounted* object = value.object;
    ++object->refs;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++object->refs;
    ReplaceSlot(slot, value);
    ReleaseObject(object);
}
}

extern "C" RefCounted* SQAlloc_B364(SharedState*, int);

// @decomp va=0x141063280 symbol=Miles_PushStruct_141063280 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_PushStruct_141063280(VM* vm, int count)
{
    Value value;
    static_cast<volatile Value&>(value).tag = 0x08200000;
    value.object = SQAlloc_B364(vm->shared, count);
    PushObject(vm, value);
    return 0;
}
} // namespace src_m13

// --- Merged from zqfr_switch.cpp ---
namespace src_m14 {
// Parse a switch statement with case and default sections.

namespace
{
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

struct Node
{
    int type, location;
    u8 reserved[40];
    Node* children[1];
};

extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* ParseExpression_141070DE0(Parser*);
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

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}

extern "C" Node* Read_141070BD0(Parser*, Node*(*)(Parser*));
extern "C" void Directive_1410791A0(Parser*);
extern "C" void EnterScope_1410884A0(void*);
extern "C" Node* Statements_14106FA90(Parser*);
extern "C" void Report_141084F60(void*, const char*, ...);
extern "C" const char TooManyScopes_1415B9A50[], TooManyCases_1415B7A70[];

static FORCEINLINE void EnterScope(u8* arena)
{
    auto& depth = *reinterpret_cast<int*>(arena + 0x1904);
    if (depth >= 32)
        Report_141084F60(arena, TooManyScopes_1415B9A50);
    reinterpret_cast<int*>(arena + 0x1804)[depth] = *reinterpret_cast<int*>(arena + 0x1800);
    reinterpret_cast<int*>(arena + 0x1884)[depth] = *reinterpret_cast<int*>(arena + 0x3e10);
    ++depth;
}

static FORCEINLINE void Directives(Parser* parser)
{
    int token = parser->token;
    while (token >= 0x160 && token <= 0x164)
    {
        Directive_1410791A0(parser);
        token = parser->token;
    }
}
}

// @decomp va=0x141075890 symbol=ParseSwitch_141075890 status=cleaned name=ParseSwitch subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseSwitch_141075890(Parser* input)
{
    // Keep the parser address in a separate local across lexer calls.
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(input), 0, &address);
    Parser* parser = reinterpret_cast<Parser*>(address);
    int location = parser->line | (parser->column << 22);
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    Node* nodes[256];
    nodes[0] = Read_141070BD0(parser, ParseExpression_141070DE0);
    int count = 1;
    Expect(parser, ')');
    EnterScope_1410884A0(parser->arena);
    Expect(parser, '{');
    Directives(parser);
    while (parser->token == 0x12c)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        if (count >= 256)
            Error_141068FB0(parser, TooManyCases_1415B7A70);
        Node* arm = NewNode_141087610(parser->arena, 0x29, 2);
        nodes[count] = arm;
        arm->children[0] = ParseExpression_141070DE0(parser);
        Expect(parser, ':');
        EnterScope(parser->arena);
        arm->children[1] = Statements_14106FA90(parser);
        ++count;
        LeaveScope(parser->arena);
        Directives(parser);
    }
    if (parser->token == 0x12d)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        if (count >= 256)
            Error_141068FB0(parser, TooManyCases_1415B7A70);
        Node* arm = NewNode_141087610(parser->arena, 0x2a, 1);
        nodes[count] = arm;
        Expect(parser, ':');
        EnterScope_1410884A0(parser->arena);
        arm->children[0] = Statements_14106FA90(parser);
        ++count;
        LeaveScope(parser->arena);
    }
    Expect(parser, '}');
    LeaveScope(parser->arena);
    Node* result = NewNode_141087610(parser->arena, 0x28, count);
    result->location = location;
    for (int i = 0; i < count; ++i)
        result->children[i] = nodes[i];
    return result;
}
} // namespace src_m14

// --- Merged from zqsl_entitysounds.cpp ---
namespace src_m15 {
namespace
{
#pragma pack(push, 1)
struct Entry
{
    unsigned short next;
    byte gap[6];
    unsigned short event;
    byte padding[54];
    unsigned short zone;
    byte tail[6];
};
struct Event
{
    u64 reserved, id;
    unsigned short type, next;
    byte pad[11];
    byte flags;
};
struct Audio
{
    byte reserved[0xf8];
    void* queue;
    byte pad[0xadc - 0x100];
    byte entries[0x29324 - 0xadc];
    unsigned short heads[9];
    byte gap[0x2a380 - 0x29336];
    Event events[1]; // Variable-length event pool.
};
#pragma pack(pop)
static_assert(sizeof(Entry) == 72 && sizeof(Event) == 32, "Audio pool strides");

extern "C" Audio g_Audio_1655B9600;
extern "C" void ClearEntry_1409522B0(unsigned short);
using Id = unsigned short;
struct Zone { byte pad[0xa50]; Id preset; };
struct Preset { byte data[0x10c]; };
extern "C" Zone** g_Zones_16447CB48;
extern "C" int g_NumZones_16447CB60;
extern "C" Preset g_Presets_1655F2ED4[];
extern "C" unsigned UpdateEntity_1409534A0(Id, float);
extern "C" void UpdateEvent_1409543D0(Entry*, Event*, unsigned, Preset*, Preset*);

static FORCEINLINE Preset* GetPreset(Id id)
{
    Zone* zone = id != 0xffff && g_NumZones_16447CB60 ? g_Zones_16447CB48[id] : nullptr;
    Id index = zone ? zone->preset : 0;
    return &g_Presets_1655F2ED4[index];
}

static FORCEINLINE Entry* Lookup(unsigned short index)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + index;
}

static FORCEINLINE Entry* LookupSlot(Id index, u64 slot)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + slot;
}

static FORCEINLINE Event* LookupEvent(unsigned short index)
{
    if (!index)
        return nullptr;
    return &g_Audio_1655B9600.events[index];
}
}


// @decomp va=0x1409b0930 symbol=UpdateEntitySounds_1409B0930 status=cleaned name=UpdateEntitySounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateEntitySounds_1409B0930(int group, const float** time)
{
    Id index = g_Audio_1655B9600.heads[group];
    while (index)
    {
        Id next = Lookup(index)->next;
        Entry* entry = Lookup(index);
        auto slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) ? unsigned(index) : 0;
        if (!entry->event)
            ClearEntry_1409522B0(index);
        else
        {
            Id zone = entry->zone;
            unsigned changes = UpdateEntity_1409534A0(index, **time);
            if (changes)
            {
                Preset* before = nullptr;
                Preset* after = nullptr;
                if (changes & 0x80)
                {
                    before = GetPreset(zone);
                    after = GetPreset(entry->zone);
                }
                Id event = LookupSlot(index, slot)->event;
                while (event)
                {
                    Id following = LookupEvent(event)->next;
                    UpdateEvent_1409543D0(entry, LookupEvent(event), changes & ~0x80u, before, after);
                    event = following;
                }
            }
        }
        index = next;
    }
}
} // namespace src_m15

// --- Merged from zqsl_eventdetails.cpp ---
namespace src_m16 {
namespace
{
struct Event
{
    u64 id;
    byte handle[16];
    unsigned controllers;
    int diagnostic;
    float minimum, maximum;
};
struct Controller { byte data[64]; };
extern "C" void* g_Driver_14D4DF238;
extern "C" u64 g_NumControllers_14D4DF250;
extern "C" Controller g_Controllers_14D4E02E8[];
extern "C" __declspec(dllimport) int MilesEventGetDetails(void*, void*, const char**, unsigned*, float*, float*);
extern "C" __declspec(dllimport) int MilesEventReferencesController(void*, void*, Controller*);

// Assumes a valid UTF-8 name. Drop a trailing partial code point on truncation.
static FORCEINLINE void Copy(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 256)
        {
            output[i - 1] = 0;
            char* last = output + 254;
            u32 continuation = 0;
            while ((static_cast<byte>(*(last - continuation)) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            unsigned required = (0xe5000000u >> ((byte(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}
static FORCEINLINE bool HasPrefix(const char* name, const char* prefix, size_t n)
{
    size_t i = 0;
    do
    {
        int a = name[i], b = prefix[i];
        ++i;
        --n;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (n);
    return true;
}
}

// @decomp va=0x1409af740 symbol=ReadEventDetails_1409AF740 status=cleaned name=ReadEventDetails subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ReadEventDetails_1409AF740(Event* event)
{
    const char* source = nullptr;
    float maximum = 0;
    unsigned flags = 0;
    float minimum = 0;
    if (!MilesEventGetDetails(g_Driver_14D4DF238, event->handle, &source, &flags, &maximum, &minimum))
        return false;
    char name[256];
    Copy(name, source);
    for (char* p = name; *p; ++p)
    {
        if (*p >= 'A' && *p <= 'Z')
            *p += 32;
        else if (*p == '.')
            *p = '_';
    }
    event->diagnostic = 0;
    if (HasPrefix(name, "diag_", 5))
        event->diagnostic = 1;
    u64 hash = 0xcbf29ce484222325ull;
    for (const char* p = name; *p; ++p)
    {
        byte c = *p;
        if (c >= 'A' && c <= 'Z')
            c += 32;
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
    }
    event->id = hash;
    event->minimum = minimum;
    event->maximum = maximum;
    event->controllers = 0;
    for (u64 i = 0; i != g_NumControllers_14D4DF250; ++i)
    {
        if (MilesEventReferencesController(g_Driver_14D4DF238, event->handle, &g_Controllers_14D4E02E8[i]))
            event->controllers = unsigned(u64(event->controllers) | (1ull << i));
    }
    return true;
}
} // namespace src_m16

// --- Merged from zqsl_probes.cpp ---
namespace src_m17 {
namespace
{
using Id = unsigned short;
struct Vec { float x, y, z; };
struct Entry
{
    byte pad[10];
    Id probe;
    short entity;
    byte reserved[2];
    Vec position;
    byte gap[24];
    unsigned next;
    byte extra[16];
};
struct Entity
{
    virtual void F0();
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual void F4();
    virtual void F5();
    virtual void* GetObject();
};
struct Slot { Entity* entity; byte pad[24]; };
struct Probe
{
    Id entry, next, previous, pad;
    float distance;
    struct { int reverse, forward; } traces[5];
};
struct Points { Vec data[5]; };
extern "C" Slot g_Entities_141F33F58[];
struct Pool
{
    byte pad[0xadc];
    byte entries[0x385b4 - 0xadc];
    Probe probes[64];
    Id active, free;
    unsigned count;
    byte gap[0x47960 - 0x392bc];
    u64 traces;
};
static_assert(sizeof(Entry) == 72 && sizeof(Probe) == 52, "Sound and probe strides");
extern "C" Pool g_Pool_1655B9600;
extern "C" unsigned g_Frame_1655B96C4;
extern "C" Vec g_Listener_1655B9BB0;

extern "C" void GetPoints_140952550(Points*, void*, const Vec*);
extern "C" int Trace_1408AD8D0(int, const Vec*, const Vec*, int, int, int, int, int);

static FORCEINLINE Probe* Lookup(Id index)
{
    if (!index)
        return nullptr;
    return g_Pool_1655B9600.probes + index;
}

static FORCEINLINE Id AllocateProbe()
{
    // Requires a nonempty free list.
    Id index = g_Pool_1655B9600.free;
    auto* p = Lookup(index);
    if (p->previous)
        Lookup(p->previous)->next = p->next;
    else
        g_Pool_1655B9600.free = p->next;
    if (p->next)
        Lookup(p->next)->previous = p->previous;
    p->next = g_Pool_1655B9600.active;
    p->previous = 0;
    _ReadWriteBarrier();
    if (g_Pool_1655B9600.active)
        Lookup(g_Pool_1655B9600.active)->previous = index;
    g_Pool_1655B9600.active = index;
    ++g_Pool_1655B9600.count;
    return index;
}
}

// @decomp va=0x140953bd0 symbol=StartOcclusionTraces_140953BD0 status=cleaned name=StartOcclusionTraces subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StartOcclusionTraces_140953BD0(Id index)
{
    if (!index)
        return;
    Entry* entry = reinterpret_cast<Entry*>(g_Pool_1655B9600.entries) + index;
    if (!entry)
        return;
    int id = entry->entity;
    Entity* entity;
    if (id <= -2)
        entity = g_Entities_141F33F58[0x3ffe - id].entity;
    else if (id < 0)
        return;
    else
        entity = g_Entities_141F33F58[id].entity;
    if (!entity)
        return;
    void* object = entity->GetObject();
    if (!object)
        return;
    Id probeId = AllocateProbe();
    Probe* probe = Lookup(probeId);
    entry->probe = probeId;
    entry->next = g_Frame_1655B96C4 + 15;
    probe->entry = index;
    Vec pos = entry->position;
    Points points;
    GetPoints_140952550(&points, object, &pos);
    for (int i = 0; i < 5; ++i)
    {
        probe->traces[i].forward = Trace_1408AD8D0(15, &g_Listener_1655B9BB0, &points.data[i], 0, 0x15081, 0, 0, 0);
        probe->traces[i].reverse = Trace_1408AD8D0(15, &points.data[i], &g_Listener_1655B9BB0, 0, 0x15081, 0, 0, 0);
        g_Pool_1655B9600.traces += 2;
    }
    float x = points.data[0].x - g_Listener_1655B9BB0.x;
    _ReadWriteBarrier();
    float y = points.data[0].y - g_Listener_1655B9BB0.y;
    float z = points.data[0].z - g_Listener_1655B9BB0.z;
    probe->distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
}
} // namespace src_m17

// --- Merged from zqsl_stopsounds.cpp ---
namespace src_m18 {
namespace
{
#pragma pack(push, 1)
struct Entry
{
    unsigned short next;
    byte gap[6];
    unsigned short event;
    byte padding[62];
};
struct Event
{
    u64 reserved, id;
    unsigned short type, next;
    byte pad[11];
    byte flags;
};
struct Audio
{
    byte reserved[0xf8];
    void* queue;
    byte pad[0xadc - 0x100];
    byte entries[0x29326 - 0xadc];
    unsigned short heads[8];
    byte gap[0x2a380 - 0x29336];
    Event events[1]; // Variable-length event pool.
};
#pragma pack(pop)
static_assert(sizeof(Entry) == 72 && sizeof(Event) == 32, "Audio pool strides");

extern "C" Audio g_Audio_1655B9600;
extern "C" void ClearEntry_1409522B0(unsigned short);
extern "C" void Flush_1409524D0();
extern "C" __declspec(dllimport) void MilesQueueEventFilterId(void*, u64);
extern "C" __declspec(dllimport) void MilesQueueEventRun(void*, const char*);

static FORCEINLINE Entry* Lookup(unsigned short index)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + index;
}

static FORCEINLINE Event* LookupEvent(unsigned short index)
{
    if (!index)
        return nullptr;
    return &g_Audio_1655B9600.events[index];
}
}

// @decomp va=0x14095b5c0 symbol=StopQueuedSounds_14095B5C0 status=cleaned name=StopQueuedSounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StopQueuedSounds_14095B5C0()
{
    auto& audio = g_Audio_1655B9600;
    for (auto* head = audio.heads + 4; head != audio.heads + 8; ++head)
    {
        auto index = *head;
        while (index)
        {
            auto next = Lookup(index)->next;
            ClearEntry_1409522B0(index);
            index = next;
        }
    }
    for (auto* head = audio.heads; head != audio.heads + 8; ++head)
    {
        auto index = *head;
        while (index)
        {
            auto next = Lookup(index)->next;
            auto event = Lookup(index)->event;
            while (event)
            {
                auto following = LookupEvent(event)->next;
                if (!(LookupEvent(event)->flags & 4))
                {
                    MilesQueueEventFilterId(audio.queue, LookupEvent(event)->id);
                    MilesQueueEventRun(audio.queue, "STOPNOW");
                }
                event = following;
            }
            index = next;
        }
    }
    Flush_1409524D0();
}
} // namespace src_m18

// --- Merged from zqsp_milesinit.cpp ---
namespace src_m19 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct ConVar
{
    void** methods;
    byte pad[0x6c - 8];
    u32 value;
};
struct DirectSound
{
    const byte* device;
    void* window;
};
struct Options
{
    void* output;
    DirectSound* direct;
    u32 channels, rate;
    byte tail[24];
};
extern "C"
{
extern Object CommandLine_141F07600;
extern bool Ready_167208B0D;
extern ConVar* Rate_1423377B8;
extern ConVar* Channels_142336B58;
extern const byte DefaultDevice_1412D6EA0[];
extern void* Driver_1655B96F0;
extern char Error_165600B60[];
extern void* (*GetActiveWindow_141296B58)();
extern void* (*Null_141297298)();
extern void* (*Wasapi_141297250)();
extern void* (*XAudio_1412970D0)();
extern void* (*DSound_141297120)();
extern void* (*Create_141297270)(Options*);
extern int (*GetRate_141297108)(void*);
extern int (*GetChannels_141297168)(void*, int);
int ToInt_1411ADD80(const char*);
void Report_1401EAF50(int, const char*, ...);
}
static FORCEINLINE const char* Check(const char* option, const char** value = nullptr)
{
    // The command-line service must be initialized before the audio driver.
    Object* cmd = !Ready_167208B0D ? nullptr : &CommandLine_141F07600;
    return Call<0x20, const char*>(cmd, option, value);
}
}

// @decomp va=0x1409587e0 symbol=MilesInit_1409587E0 status=cleaned name=MilesInit subsys=hud_and_rui
// An unused first argument is inferred from reuse of its home slot for RBX.
extern "C" DECOMP_NOINLINE void MilesInit_1409587E0(void*)
{
    u32 rate = 0, channels = 0;
    const char* rateText = nullptr;
    if (!Check("-rate", &rateText))
        rateText = "0";
    if (ToInt_1411ADD80(rateText))
        rate = ToInt_1411ADD80(rateText);
    const char* channelText = nullptr;
    if (!Check("-channels", &channelText))
        channelText = "0";
    if (ToInt_1411ADD80(channelText))
        channels = ToInt_1411ADD80(channelText);

    u32 rateOverride = Rate_1423377B8->value;
    if (!rateOverride)
        rateOverride = rate;
    rate = rateOverride;
    u32 channelsOverride = Channels_142336B58->value;
    if (!channelsOverride)
        channelsOverride = channels;
    channels = channelsOverride;
    Options config = {};
    DirectSound direct = {};
    if (Check("-xaudio2") || Check("-xaudio"))
        config.output = XAudio_1412970D0();
    else if (Check("-nosound"))
        config.output = Null_141297298();
    else if (Check("-wasapi"))
        config.output = Wasapi_141297250();
    else if (Check("-directsound") || Check("-dsound"))
    {
        direct.device = DefaultDevice_1412D6EA0;
        direct.window = GetActiveWindow_141296B58();
        config.direct = &direct;
        config.output = DSound_141297120();
    }
    else if (Check("-rme"))
    {
        if (!rate)
            rate = 48000;
        if (!channels)
            channels = 6;
        config.output = XAudio_1412970D0();
    }

    int allowed[] = {0, 1, 2, 4, 6, 8};
    auto* it = allowed;
    while (it != allowed + 6 && s64(*it) != channels)
        ++it;
    if (it == allowed + 6)
        channels = 0;
    config.channels = channels;
    config.rate = rate;
    Driver_1655B96F0 = Create_141297270(&config);
    if (!Driver_1655B96F0)
    {
        // Scan the complete Miles diagnostic before reporting initialization failure.
        auto* end = Error_165600B60;
        while (*end)
            ++end;
        Report_1401EAF50(5, "Couldn't initialize sound.\nPlease make sure you have a sound playback device that is enabled and properly configured.\nFailed in: %s\nMiles output follows:\n%s\n", "MilesDriverCreate", Error_165600B60);
    }
    int sampleRate = GetRate_141297108(Driver_1655B96F0);
    int count = GetChannels_141297168(Driver_1655B96F0, 0);
    Call<0x80, void>(Rate_1423377B8, sampleRate);
    Call<0x80, void>(Channels_142336B58, count);
}
} // namespace src_m19

// --- Merged from zqsp_milesstop.cpp ---
namespace src_m20 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Pair
{
    int first, second;
    byte data[24];
};
struct Sample
{
    void* handle;
    byte pad[0x158a8 - 8];
};
struct Capture
{
    bool active;
    byte data[0x58b8 - 1];
    void* memory;
};
extern "C"
{
extern void* Driver_1655B96F0;
extern void* Queue_1655B96F8;
extern bool Saving_1655B96C0;
extern bool Recording_1655B96B0;
extern bool Running_165600A50;
extern bool Stopping_1655B9604;
extern void* Thread_165600A48;
extern void* Event_165600A40;
extern u64 Lock_1655B96A8, Lock_1655B96B8;
extern u64 Read_165600A30, Write_165600A38, Released_165600F78;
extern Pair Pairs_1655FFA30[128];
extern u16 Current_1655F28B4;
extern void* Device_14D4DD000;
extern Sample Samples_1693D24B8[2];
extern Capture Capture_14D4DF230;
extern Object* Allocator_14D40B538;
Object* InitMemory_140462930();
void* Clear_14119FFD0(void*, int, size_t);
void DestroyLock_140469140(void*);
void Release_1408AD630(int*);
void Stop_140953E80(u16, bool);
extern void (*SetQueueSave_1412970C8)(void*, void*);
extern void* (*GetOutput_141297110)(void*, int);
extern void (*SetCapture_141297230)(void*, void*, void*);
extern u32 (*Wait_141296880)(void*, u32);
extern int (*Close_141296928)(void*);
extern void (*DestroySample_1412972C8)(void*);
extern void (*DestroyQueue_141297208)(void*);
extern void (*DestroyDriver_1412970F8)(void*);
extern void (*Shutdown_141297190)();
}
}

// @decomp va=0x140959f50 symbol=MilesShutdown_140959F50 status=cleaned name=ShutdownMilesDriver subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void MilesShutdown_140959F50()
{
    SetQueueSave_1412970C8(Driver_1655B96F0, nullptr);
    Saving_1655B96C0 = false;
    SetCapture_141297230(GetOutput_141297110(Driver_1655B96F0, 0), nullptr, nullptr);
    Recording_1655B96B0 = false;
    Running_165600A50 = false;
    Wait_141296880(Thread_165600A48, ~0u);
    Close_141296928(Thread_165600A48);
    Thread_165600A48 = nullptr;
    Close_141296928(Event_165600A40);
    Event_165600A40 = nullptr;
    DestroyLock_140469140(&Lock_1655B96A8);
    DestroyLock_140469140(&Lock_1655B96B8);
    while (Read_165600A30 != Write_165600A38)
    {
        Pair& pair = Pairs_1655FFA30[Read_165600A30 & 127];
        Release_1408AD630(&pair.second);
        Release_1408AD630(&pair.first);
        Released_165600F78 += 2;
        ++Read_165600A30;
    }
    while (Current_1655F28B4)
        Stop_140953E80(Current_1655F28B4, true);

    Device_14D4DD000 = nullptr;
    Sample* samples = Samples_1693D24B8;
    for (s64 remaining = 2; remaining; ++samples, --remaining)
    {
        Sample& sample = *samples;
        if (sample.handle)
            DestroySample_1412972C8(sample.handle);
        sample.handle = nullptr;
    }
    Capture_14D4DF230.active = false;
    void* memory = Capture_14D4DF230.memory;
    if (memory)
    {
        Object* allocator = Allocator_14D40B538;
        if (!allocator)
            Allocator_14D40B538 = allocator = InitMemory_140462930();
        Call<0x28, void>(allocator, memory);
    }
    Clear_14119FFD0(&Capture_14D4DF230, 0, sizeof(Capture));
    Stopping_1655B9604 = true;
    DestroyQueue_141297208(Queue_1655B96F8);
    DestroyDriver_1412970F8(Driver_1655B96F0);
    Shutdown_141297190();
    Stopping_1655B9604 = false;
}
} // namespace src_m20
