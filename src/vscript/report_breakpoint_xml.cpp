#include "vscript/script_reference_flag.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "vscript/script_numeric.h"
#include <cstring>
#include <stddef.h>

namespace BreakpointXml
{
using ScriptNumeric::RefCounted;

struct Value
{
    u32 type;
    u32 flags;
    RefCounted* object;
};

struct SharedState
{
    u8 reserved[0x4050];
    u8* ReferenceTable() { return reinterpret_cast<u8*>(this) + 0x4050; }
};

struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
    u8 reserved68[0x10];
    u32 top;
    u8 reserved7c[0xc];
    Value* stack;
};

struct String
{
    union
    {
        char local[16];
        char* allocated;
    };
    size_t length;
    size_t capacity;
};

struct Debugger
{
    u8 reserved[0xa0c];
    int elementDepth;
    VM* vm;
    u8 reserveda18[0xaa8 - 0xa18];
    Value stoppedThread;
    int line;
    u8 reservedabc[4];
    String source;
    String stepSource;
    u8 reservedb00[0xf14 - 0xb00];
    char buffer[1024];
    u32 used;
};

struct RetainedValue
{
    Value value;
    u32 references;
};

struct StepState
{
    int depth;
    bool returned;
};

constexpr u32 kReference = 0x08000000;
constexpr u32 kNull = 0x01000001;
constexpr u32 kThread = 0x08001000;

static_assert(offsetof(Debugger, stoppedThread) == 0xaa8, "Stopped thread");
static_assert(offsetof(Debugger, source) == 0xac0, "Source path");
static_assert(offsetof(Debugger, buffer) == 0xf14, "XML buffer");
static_assert(offsetof(Debugger, used) == 0x1314, "XML write position");
static_assert(offsetof(VM, stack) == 0x88 && sizeof(Value) == 16, "VM stack layout");

extern "C" void SQ_RemoveSharedRef_140B34440(u8* table, Value*);
extern "C" RetainedValue* SQ_FindSharedRef_140B34650(u8* table, Value*, size_t*, RetainedValue**, bool);
extern "C" int SQ_WeakRef_141065C20(VM*, int index);
extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" StepState* GetStepState_140B25280(Debugger*, RefCounted*);
extern "C" int FormatText_1401DBD00(char*, const char*, ...);
extern "C" void BeginElement_140B29370(Debugger*, const char*);
extern "C" void AddAttribute_140B294A0(Debugger*, const char*, const char*);
extern "C" void CollectStack_140B29000(Debugger*, RefCounted*);
extern "C" void EndElement_140B296E0(Debugger*, const char*);
extern "C" bool SQDbgServer_BlockingSend_140B25200(Debugger*, const char*, u32);

extern "C" char g_ThreadText_16A303BF0[];
extern "C" char g_LineText_16A303CF0[];
extern "C" const char g_XmlVersion_1414D5D80[39];
extern "C" const char g_Newline_141334918[3];
extern "C" const char g_Break_1413A98A8[];
extern "C" const char g_FormatPointer_1414D5C40[];
extern "C" const char g_FormatInteger_14132635C[];
extern "C" const char g_Thread_1414D5DA8[];
extern "C" const char g_Line_1414D5630[];
extern "C" const char g_Source_1414D5638[];
extern "C" const char g_Type_141334A84[];
extern "C" const char g_Error_1413349F4[];

static FORCEINLINE size_t Length(const char* source)
{
    return strlen(source);
}

static FORCEINLINE void Release(RefCounted* object)
{
    if (--object->refs == 0)
        object->Release();
}

static FORCEINLINE void SetThread(Debugger* debugger, RefCounted* thread)
{
    Value& stopped = debugger->stoppedThread;
    if (stopped.type != kNull)
    {
        if (stopped.type & kReference)
            SQ_RemoveSharedRef_140B34440(debugger->vm->shared->ReferenceTable(), &stopped);
        stopped.object = nullptr;
        stopped.type = kNull;
    }

    VM* vm = debugger->vm;
    ++thread->refs;
    const Value value{kThread, 0, thread};
    const u32 top = vm->top;
    vm->top = top + 1;
    Value& slot = vm->stack[top];
    ++thread->refs;
    if (slot.type & kReference)
    {
        RefCounted* previous = slot.object;
        slot = value;
        Release(previous);
    }
    else
    {
        slot = value;
    }
    Release(thread);

    SQ_WeakRef_141065C20(debugger->vm, -1);
    vm = debugger->vm;
    stopped = vm->stack[vm->top - 1];
    if (stopped.type & kReference)
    {
        size_t bucket;
        RetainedValue* previous;
        ++SQ_FindSharedRef_140B34650(
            vm->shared->ReferenceTable(), &stopped, &bucket, &previous, true)->references;
        vm = debugger->vm;
    }

    for (size_t remaining = 2; remaining; --remaining)
    {
        const u32 top = vm->top - 1;
        vm->top = top;
        Value& old = vm->stack[top];
        ScriptNumeric::ReferenceFlag wasReference(old.type);
        const u64 nullTag = kNull;
        std::memcpy(&old, &nullTag, sizeof(nullTag));
        if (wasReference)
        {
            RefCounted* object = old.object;
            old.object = nullptr;
            Release(object);
        }
        else
        {
            old.object = nullptr;
        }
    }
}

template<size_t Size>
static FORCEINLINE void Append(Debugger* debugger, const char (&text)[Size])
{
    constexpr u32 length = static_cast<u32>(Size - 1);
    u32 position = debugger->used;
    if (position + length > sizeof(debugger->buffer))
    {
        u32 refreshed = debugger->used;
        if (position)
        {
            if (!SQDbgServer_BlockingSend_140B25200(debugger, debugger->buffer, position))
                return;
            debugger->used = 0;
            refreshed = 0;
        }
        position = refreshed;
        if (position + length > sizeof(debugger->buffer))
        {
            SQDbgServer_BlockingSend_140B25200(debugger, text, length);
            return;
        }
    }

    std::memcpy(debugger->buffer + position, text, length);
    debugger->used += length;
}

template<bool HasError>
static FORCEINLINE bool PrepareNewline(Debugger* debugger, u32& position)
{
    position = debugger->used;
    if (position + 2 > sizeof(debugger->buffer))
    {
        u32 refreshed = debugger->used;
        if (position)
        {
            if (!SQDbgServer_BlockingSend_140B25200(debugger, debugger->buffer, position))
                return false;
            debugger->used = 0;
            refreshed = 0;
        }
        position = refreshed;
        if (position + 2 > sizeof(debugger->buffer))
        {
            SQDbgServer_BlockingSend_140B25200(debugger, g_Newline_141334918, 2);
            // Keep the two overflow paths distinct in the inlined writer.
            if (!HasError)
                _ReadBarrier();
            return false;
        }
    }

    return true;
}

template<bool HasError>
static FORCEINLINE bool WriteBreakpoint(
    Debugger* debugger, RefCounted* thread, int line, const char* source, const char* type, const char* error, u32& position)
{
    Append(debugger, g_XmlVersion_1414D5D80);
    BeginElement_140B29370(debugger, g_Break_1413A98A8);
    FormatText_1401DBD00(g_ThreadText_16A303BF0, g_FormatPointer_1414D5C40, static_cast<void*>(thread));
    AddAttribute_140B294A0(debugger, g_Thread_1414D5DA8, g_ThreadText_16A303BF0);
    FormatText_1401DBD00(g_LineText_16A303CF0, g_FormatInteger_14132635C, line);
    AddAttribute_140B294A0(debugger, g_Line_1414D5630, g_LineText_16A303CF0);
    AddAttribute_140B294A0(debugger, g_Source_1414D5638, source);
    AddAttribute_140B294A0(debugger, g_Type_141334A84, type);
    if (HasError)
        AddAttribute_140B294A0(debugger, g_Error_1413349F4, error);
    CollectStack_140B29000(debugger, thread);
    EndElement_140B296E0(debugger, g_Break_1413A98A8);
    return PrepareNewline<HasError>(debugger, position);
}
}

using namespace BreakpointXml;

// @decomp va=0x140b28a60 symbol=ReportBreakpointXml_140B28A60 status=cleaned name=SQDbgServer::ReportBreakpoint subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReportBreakpointXml_140B28A60(
    Debugger* debugger, RefCounted* thread, int line, const char* source, const char* type, const char* error)
{
    SetThread(debugger, thread);
    debugger->line = line;
    Assign_1401E1300(&debugger->source, source, Length(source));
    Assign_1401E1300(&debugger->stepSource, source, Length(source));
    StepState* const state = GetStepState_140B25280(debugger, thread);
    const char* const message = error;
    state->depth = 0;
    PointerOps::ThroughCarry(debugger)->elementDepth = -1;

    u32 position;
    if (!message)
    {
        if (!WriteBreakpoint<false>(debugger, thread, line, source, type, message, position))
            goto flush;
    }
    else
    {
        if (!WriteBreakpoint<true>(debugger, thread, line, source, type, message, position))
            goto flush;
    }
    std::memcpy(debugger->buffer + position, g_Newline_141334918, 2);
    debugger->used += 2;

flush:

    const u32 used = debugger->used;
    if (used && SQDbgServer_BlockingSend_140B25200(debugger, debugger->buffer, used))
        debugger->used = 0;
}
