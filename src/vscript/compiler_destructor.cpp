// @decomp-ltcg
#include "tier0/memalloc.h"
#include "tier0/index_bits.h"
#include "vscript/script_numeric.h"

namespace SQCompilerStorage
{
struct Compiler;
struct IntVector;
extern "C" void SQComp_PopState(Compiler*);
extern "C" void SQCompiler_RollbackCache(Compiler*);
extern "C" void SQVecFree4_140B35BD0(IntVector*);
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_CompileBytes_14D4F38F8;

struct Object : ScriptNumeric::Value
{
    FORCEINLINE ~Object()
    {
        if (type & 0x08000000)
        {
            if (--object->refs == 0)
                object->Release();
        }
    }
};

struct IntVector
{
    byte storage[24];
    FORCEINLINE ~IntVector() { SQVecFree4_140B35BD0(this); }
};

static FORCEINLINE void FreeStorage(int context, void* allocation, u32 size)
{
    g_ContextBytes_14D4F3900[context] -= size;
    g_CompileBytes_14D4F38F8 -= size;
    IMemAlloc* allocator = MemAlloc_Get();
    allocator->FreeImpl(allocation);
}

template<class T>
struct Array
{
    int context;
    T* data;
    u32 count, capacity;

    Array() = default;
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    FORCEINLINE ~Array()
    {
        if (capacity)
        {
            for (u32 i = 0; i < count; ++i)
                data[i].~T();
            // The allocator tracks reserved capacity, including unused slots.
            FreeStorage(IndexOps::ThroughCarry(context), data, u32(capacity * sizeof(T)));
            data = nullptr;
            count = capacity = 0;
        }
    }
};

struct ScopeEntry { Object key; int value; };
struct Slot { u64 index; Object name; u64 flags; };
struct Pair { Object name; Object value; byte pad[8]; };
struct Local { Object name; byte pad[24]; };
struct Outer { u64 index; Object source; Object name; byte pad[8]; };
struct Instruction { u32 words[4]; };
struct Compiler
{
    ScopeEntry scope[256];
    byte pad1800[0x110];
    Slot slots[256];
    Pair pairs[32];
    byte pad3e10[8];
    Pair parameters[32];
    byte pad4318[8];
    Array<Local> locals;
    IntVector targets, statements;
    byte pad4368[8];
    IntVector breaks, continues;
    Object source;
    Array<void*> functions;
    Array<Object> literals;
    Array<Outer> outers;
    Array<Instruction> code;
    Array<void*> pointers;
    byte pad4428[8];
    Array<Local> localInfo;
    Object sourceName, functionName, className, localName;
    byte pad4488[16];
    Array<u64> lines;
    byte pad44b0[8];
    IntVector defaultParams, varargs;
    Array<Object> constants;
    byte pad4500[24];
    Array<void*> states;
    void* cache;

    DECOMP_NOINLINE ~Compiler();
};
static_assert(sizeof(IntVector) == 0x18, "Compiler integer vector size");
static_assert(offsetof(Compiler, locals) == 0x4320, "Compiler local storage offset");
static_assert(offsetof(Compiler, cache) == 0x4530, "Compiler cache mark offset");
static_assert(offsetof(Compiler, states) == 0x4518, "Compiler stack offset");

// @decomp va=0x141087830 symbol=??1Compiler@SQCompilerStorage@@QEAA@XZ status=cleaned name=SQCompiler::~SQCompiler subsys=squirrel_vm
Compiler::~Compiler()
{
    // Nested compilers can still refer to entries in the shared cache.
    while (states.count > 0)
        SQComp_PopState(this);
    if (cache)
        SQCompiler_RollbackCache(this);
}
}
