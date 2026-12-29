// Squirrel VM: SQLexer initialization and keyword table registration.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++obj->refs;
    }

    FORCEINLINE explicit ObjectPtr(int n)
    {
        raw = 0;
        integer = n;
        type = 0x5000002;
        flags = 0;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct SharedState
{
    byte reserved[0x4048];
    void* strings;
    byte storage[0x4240 - 0x4050];
    ObjectPtr keywords;
    byte compiler[0x4430 - 0x4250];
    int context;
};

struct Lexer
{
    void* reserved;
    RefCounted* keywords;
    byte state[0x28];
    void (*read)();
    void* stream;
    void (*next)();
    byte bufferInfo[0x18];
    SharedState* shared;
    byte callbacks[0x18];
    void (*error)();
    void* user;
    byte buffer[0x19c - 0x98];
    int offset;
};

extern "C" void Error_141068FA0();
extern "C" void Read_141065FC0();
extern "C" void ReadNext_141065FD0();
extern "C" RefCounted* SQTable_AllocB1d3(SharedState*, int, int);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void Insert_140B37490(RefCounted*, const Object&, const Object&);

static FORCEINLINE void InitKeywords(Lexer* lexer, SharedState* shared)
{
    auto table = SQTable_AllocB1d3(shared, 83, shared->context);
    lexer->keywords = table;
    const __m128i bits = _mm_cvtsi64_si128(reinterpret_cast<u64>(table));
    shared->keywords = ObjectPtr(reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(bits)), 0x0a000020);
}

static FORCEINLINE void Add(Lexer* __restrict lexer, SharedState* shared, const char* name, int token)
{
    RefCounted* string = Intern_140B34C60(shared->strings, name, -1);
    string->owner = shared;
    ObjectPtr key(string, 0x08000010);
    ObjectPtr value(token);
    Insert_140B37490(lexer->keywords, key, value);
}
}

// @decomp va=0x141088610 symbol=InitLexer_141088610 status=cleaned name=SQLexer::Init subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void InitLexer_141088610(Lexer* lexer, SharedState* shared, void*, void*, void*, void* user)
{
    lexer->shared = shared;
    lexer->error = Error_141068FA0;
    lexer->user = user;
    lexer->offset = 0;
    InitKeywords(lexer, shared);

    Add(lexer, shared, "while", 0x112);
    Add(lexer, shared, "do", 0x115);
    Add(lexer, shared, "if", 0x110);
    Add(lexer, shared, "else", 0x111);
    Add(lexer, shared, "break", 0x113);
    Add(lexer, shared, "continue", 0x123);
    Add(lexer, shared, "return", 0x11e);
    Add(lexer, shared, "null", 0x116);
    Add(lexer, shared, "function", 0x11d);
    Add(lexer, shared, "local", 0x11b);
    Add(lexer, shared, "for", 0x114);
    Add(lexer, shared, "foreach", 0x117);
    Add(lexer, shared, "in", 0x118);
    Add(lexer, shared, "typeof", 0x11f);
    Add(lexer, shared, "delegate", 0x106);
    Add(lexer, shared, "delete", 0x107);
    Add(lexer, shared, "try", 0x125);
    Add(lexer, shared, "catch", 0x126);
    Add(lexer, shared, "throw", 0x127);
    Add(lexer, shared, "clone", 0x11c);
    Add(lexer, shared, "switch", 0x10c);
    Add(lexer, shared, "case", 0x12c);
    Add(lexer, shared, "default", 0x12d);
    Add(lexer, shared, "this", 0x12e);
    Add(lexer, shared, "parent", 0x131);
    Add(lexer, shared, "class", 0x133);
    Add(lexer, shared, "extends", 0x134);
    Add(lexer, shared, "constructor", 0x136);
    Add(lexer, shared, "instanceof", 0x137);
    Add(lexer, shared, "vargc", 0x139);
    Add(lexer, shared, "vargv", 0x13a);
    Add(lexer, shared, "true", 0x13b);
    Add(lexer, shared, "false", 0x13c);
    Add(lexer, shared, "static", 0x142);
    Add(lexer, shared, "enum", 0x143);
    Add(lexer, shared, "const", 0x144);
    Add(lexer, shared, "thread", 0x145);
    Add(lexer, shared, "waitthread", 0x146);
    Add(lexer, shared, "waitthreadsolo", 0x147);
    Add(lexer, shared, "wait", 0x148);
    Add(lexer, shared, "delaythread", 0x149);
    Add(lexer, shared, "Assert", 0x14a);
    Add(lexer, shared, "Vector", 0x14b);
    Add(lexer, shared, "Normalize", 0x14c);
    Add(lexer, shared, "Norm", 0x14d);
    Add(lexer, shared, "Dot", 0x14e);
    Add(lexer, shared, "Cross", 0x151);
    Add(lexer, shared, "Length", 0x154);
    Add(lexer, shared, "LengthSqr", 0x155);
    Add(lexer, shared, "Length2D", 0x156);
    Add(lexer, shared, "Length2DSqr", 0x157);
    Add(lexer, shared, "DotProduct", 0x14f);
    Add(lexer, shared, "DotProduct2D", 0x150);
    Add(lexer, shared, "CrossProduct", 0x152);
    Add(lexer, shared, "CrossProduct2D", 0x153);
    Add(lexer, shared, "Distance", 0x158);
    Add(lexer, shared, "DistanceSqr", 0x159);
    Add(lexer, shared, "Distance2D", 0x15a);
    Add(lexer, shared, "Distance2DSqr", 0x15b);
    Add(lexer, shared, "kv", 0x15c);
    Add(lexer, shared, "nv", 0x15d);
    Add(lexer, shared, "ui", 0x15e);
    Add(lexer, shared, "global", 0x15f);
    Add(lexer, shared, "globalize_all_functions", 0x165);
    Add(lexer, shared, "struct", 0x166);
    Add(lexer, shared, "int", 0x167);
    Add(lexer, shared, "float", 0x168);
    Add(lexer, shared, "bool", 0x169);
    Add(lexer, shared, "string", 0x16a);
    Add(lexer, shared, "asset", 0x176);
    Add(lexer, shared, "vector", 0x16b);
    Add(lexer, shared, "var", 0x16c);
    Add(lexer, shared, "table", 0x16d);
    Add(lexer, shared, "array", 0x16e);
    Add(lexer, shared, "void", 0x16f);
    Add(lexer, shared, "entity", 0x170);
    Add(lexer, shared, "expect", 0x171);
    Add(lexer, shared, "unreachable", 0x172);
    Add(lexer, shared, "functionref", 0x173);
    Add(lexer, shared, "typedef", 0x174);
    Add(lexer, shared, "ornull", 0x175);
    Add(lexer, shared, "untyped", 0x178);
    Add(lexer, shared, "hashof", 0x179);

    lexer->read = Read_141065FC0;
    lexer->next = ReadNext_141065FD0;
}
