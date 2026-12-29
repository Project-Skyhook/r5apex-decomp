// Source Engine vscript: InitFuncState implementation.
#include <new>
#include "tier0/platform.h"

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
    FORCEINLINE ObjectPtr()
    {
        type = 0x01000001;
        flags = 0;
        ref = nullptr;
    }
    FORCEINLINE ObjectPtr(SharedState* ss);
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
    byte reserved[0x4430];
    int context;
};
extern "C" RefCounted* CreateTable_140B1D370(SharedState*, int, int);

FORCEINLINE ObjectPtr::ObjectPtr(SharedState* ss)
{
    type = 0x0a000020;
    flags = 0;
    ref = CreateTable_140B1D370(ss, 0, ss->context);
    ++ref->refs;
}

struct Local
{
    ObjectPtr name;
    u64 location;
};
struct UniqueLocal
{
    u64 index;
    ObjectPtr name;
    u64 location;
};
struct LocalValue
{
    ObjectPtr name;
    ObjectPtr value;
    u64 info;
};

struct Vector
{
    int context;
    void* storage;
    unsigned count, capacity;
    FORCEINLINE explicit Vector(int c) : context(c), storage(nullptr), count(0), capacity(0) {}
};

struct FuncState
{
    Local locals[256];
    int localCount;
    int scopeIndex[64];
    int scopeDepth, uniqueIndex;
    UniqueLocal uniqueLocals[256];
    LocalValue constants[32];
    int constantCount;
    LocalValue variables[32];
    int variableCount, returnExpression;
    Vector localVars, targets, unusedLocals;
    int stackSize;
    bool varargs;
    Vector breaks, continues;
    ObjectPtr functions;
    Vector types, parameters, outerValues, instructions, pointers;
    int firstOptimizable;
    Vector localInfo;
    ObjectPtr literals, strings, name, source;
    int line, literalCount, functionCount;
    Vector lines;
    FuncState* parent;
    Vector breakTargets, continueTargets, defaults;
    int lastLine, traps;
    bool optimize;
    SharedState* shared;
    Vector children;
    byte* expressionStart;
    int expressionSize;
    void* lexer;
    void* knownType;
    void* error;
    void* errorTarget;

    FORCEINLINE FuncState(SharedState* ss, FuncState* outer, void* handler, void* target, void* lex, int c)
        : localVars(c), targets(c), unusedLocals(c), breaks(c), continues(c),
          types(c), parameters(c), outerValues(c), instructions(c), pointers(c),
          localInfo(c), lines(c), breakTargets(c), continueTargets(c), defaults(c), children(c)
    {
        literalCount = functionCount = 0;
        literals = ObjectPtr(ss);
        strings = ObjectPtr(ss);
        functions = ObjectPtr(ss);
        shared = ss;
        error = handler;
        errorTarget = target;
        lexer = lex;
        lastLine = traps = 0;
        optimize = true;
        firstOptimizable = 0;
        parent = outer;
        stackSize = 0;
        variableCount = returnExpression = 0;
        varargs = false;
        expressionStart = nullptr;
        localCount = 0;
        constantCount = 0;
        scopeDepth = uniqueIndex = 0;
    }
};
static_assert(sizeof(FuncState) == 0x4560, "Compiler state");
}

// @decomp va=0x141084270 symbol=InitFuncState_141084270 status=cleaned name=InitFuncState subsys=squirrel_vm
extern "C" DECOMP_NOINLINE FuncState* InitFuncState_141084270(FuncState* self, SharedState* shared,
    FuncState* parent, void* error, void* target, void* lexer, int context)
{
    return new (self) FuncState(shared, parent, error, target, lexer, context);
}
