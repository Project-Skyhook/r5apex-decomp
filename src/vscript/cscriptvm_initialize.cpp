// @decomp-ltcg
// Source Engine Squirrel VM initialization (CScriptVM::InitializeVM).
#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>

namespace
{
using ScriptNumeric::RefCounted;
using ScriptNumeric::Value;
using ScriptNumeric::ReplaceSlot;

struct Allocator
{
    struct Methods
    {
        void* pad0;
        void* (*Alloc)(Allocator*, size_t);
        void* pad2[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Object
{
    union
    {
        struct
        {
            u32 type;
            u32 pad;
        };
        u64 tag;
    };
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
        tag = 0x1000001;
        raw = 0;
    }

    FORCEINLINE ObjectPtr(u64 t, RefCounted* r)
    {
        tag = t;
        ref = r;
        if (type & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        return *this = static_cast<const Object&>(obj);
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            pad = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            pad = 0;
            ref = nullptr;
        }
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct StringObj : RefCounted
{
    u8 pad[24];
    void* state;
};

struct SharedState
{
    u8 pad00[0x4048];
    void* stringTable;     // 0x4048
    u8 refTable[0x98];     // 0x4050
    Object constTable;     // 0x40e8
    u8 pad40f8[0x138];
    int compileDepth;      // 0x4230
    void* compiler;        // 0x4238
    u8 pad4240[0x10];
    void* rootVmPtr;       // 0x4250
    u8 pad4258[0x40];
    ObjectPtr rootVm;      // 0x4298
    u8 pad42a8[0xd8];
    void* compilerError;   // 0x4380
    void* printFn;         // 0x4388
    u8 pad4390[0x20];
    bool isDev;            // 0x43b0
    char contextName[32];  // 0x43b1..0x43d0
    u8 pad43d1[0x5f];
    int context;           // 0x4430
    bool devFlag;          // 0x4434
    u8 pad4435[0x1b];
};
static_assert(sizeof(SharedState) == 0x4450, "SharedState size");

struct VM : RefCounted
{
    u8 pad10[0x50];
    SharedState* shared;   // 0x60
    void* field_68;        // 0x68
    void* field_70;        // 0x70
    u32 top;               // 0x78
    u8 pad7c[12];
    ObjectPtr* stack;      // 0x88
    u8 pad90[0x50];
    Object root;           // 0xe0
    u8 padf0[0x70];
};
static_assert(sizeof(VM) == 0x160, "VM size");

struct ScriptVM
{
    void* vtbl;            // 0x00
    VM* vm;                // 0x08
    u8 pad10[0x20];
    int field_30;          // 0x30
    u32 pad34;
    int context;           // 0x38
    u8 pad3c[0x6c];
    u8 field_a8[0x18];     // 0xa8
    u8 field_c0[0x18];     // 0xc0
    Object keys[37];       // 0xd8..0x327
    void* printFn;         // 0x328
};

struct GameState
{
    u8 pad[0x3c];
    int mode;
};

struct RefEntry
{
    Object value;
    int count;
};

struct CoreNative
{
    const char* name;
    void* fn;
    u8 pad10[0x10];
    u32 retType;
    u32 pad24;
};
static_assert(sizeof(CoreNative) == 0x28, "CoreNative stride");

struct ContextBuf
{
    u8 data[0x1002];
};

struct Closure : RefCounted
{
    u8 pad[0x31];
    bool flag;
    u8 reserved[0x3e];
    Value name;
};

extern "C"
{
    extern Allocator* g_pMemAlloc_14D40B538;
    extern u64 g_TotalMem_14D4F38F8;
    extern u64 g_ContextMem_14D4F3900[];
    extern ContextBuf g_ContextBuf_14D4F18F1[];
    extern const char* g_ContextNames_141320000[];
    extern GameState* g_ServerState_14D4EC368;
    extern GameState* g_ClientState_14171F448;
    extern const char* g_ReservedKeys_141320030[];
    extern const char* g_ReservedKeysEnd_141320158[];
    extern CoreNative g_CoreNatives_14172D220[];
    extern CoreNative g_CoreNativesEnd_14172D360[];

    Allocator* CreateGlobalMemAlloc();
    void SQStack_PushCopy(VM*, const Object*);
    SharedState* ConstructSharedState(SharedState*, int);
    void SQSharedState_Init_140B30070(SharedState*, ScriptVM*, int);
    RefEntry* Lookup_140B34650(void*, Object*, void**, void**, bool);
    StringObj* InternScriptString_140B34C60(void*, const char*, int);
    void InitializeSignals_14104D480(ScriptVM*, VM*, float);
    int Miles_DeveloperLevel_141053A40();
    bool Script_LoadScriptFile_141055630(ScriptVM*, const char*, const char*, int);
    void sub_14105DCC0(VM*);
    void sub_141060C00(VM*);
    void Miles_SetErrorHandler_1410617D0(VM*);
    void SQ_PushString(VM*, const char*, int);
    void SQ_PushBool_141061CD0(VM*, int);
    void SQ_PushObject_141062480(VM*, void*);
    int Miles_BindClosureType_1410627F0(VM*, u32, const char*, int, bool, const char*);
    int Miles_CompileClosureType_141062990(VM*, const char*, const char*);
    int sq_newslot_141064250(VM*, int);
    void* CreateCompiler_141083010();
    void AllocCompileBuffer_1410655E0(VM*, int, int, bool);
    static DECOMP_NOINLINE void BeginCompile_1410655E0(VM* vm, int, int, bool enable)
    {
        // SetupStack_14109B6C0 returns true on every normal exit in this build.
        // A missing VM violates the compiler storage allocator's precondition.
        if (!vm)
            __fastfail(5);
        if (enable)
            AllocCompileBuffer_1410655E0(vm, 0, 0, enable);
    }
    void SQ_InsertHashPair(u64, void*);
    VM* InitVM_14109A200(VM*, SharedState*, int);
    bool SetupStack_14109B6C0(VM*, VM*, u32);
    char* strncpy_1411BD6D0(char*, const char*, size_t);

    Closure* CreateClosure_140B2EB20(void*, void*);
    void Insert_140B37490(void*, Value*, Value*);

    void PrintFunc_141057FD0();
    void PrintFunc_Client_141057FD0();
    void PrintFunc_UI_141057FD0();
    void IsValidInternal_141058820();
    void CallDebugHook_141053C70();
    void CallErrorHook_141053CA0();
    void CompilerError_14105CCA0();
    void AuxPrintError_14105C5E0();
    void BeginElement_140B24440();
    void EndElement_140B24500();
    void Attribute_140B245C0();
    void SerializeStub_1401E3990();
    void DeveloperNative_141053B20();
    void GetFuncSig_1410580E0();
    void IsValidUI_1410589D0();
    void IsValidGame_141058890();

    static DECOMP_NOINLINE int Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* function, int, bool flag, u64 id, int = 0)
    {
        Closure* closure = CreateClosure_140B2EB20(vm->shared, function);
        SharedState* state = vm->shared;
        StringObj* object = InternScriptString_140B34C60(state->stringTable, name, -1);
        Value key;
        key.tag = 0x8000010;
        key.object = object;
        object->state = state;
        _addcarry_u32(0, object->refs, 2, &object->refs);
        ReplaceSlot(closure->name, key);
        if (--object->refs == 0)
            object->Release();
        closure->flag = flag;
        if (!id)
        {
            u64 hash = 0;
            while (*name)
            {
                hash += *name++;
                hash += hash << 10;
                hash ^= hash >> 6;
            }
            id = hash ^ state->context;
        }
        SQ_InsertHashPair(id, function);
        void* table = *reinterpret_cast<void**>(reinterpret_cast<u8*>(state) + 0x40e0);
        Value native;
        native.tag = 0x8000200;
        native.object = closure;
        ++closure->refs;
        Insert_140B37490(table, &closure->name, &native);
        u32 index = vm->top++;
        Value& slot = reinterpret_cast<Value*>(vm->stack)[index];
        if (native.type & 0x8000000)
            ++native.object->refs;
        ReplaceSlot(slot, native);
        if ((native.type & 0x8000000) && --native.object->refs == 0)
            native.object->Release();
        return 0;
    }
}

static FORCEINLINE Allocator* GetAlloc()
{
    Allocator* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateGlobalMemAlloc();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE void* MemAlloc(size_t size)
{
    Allocator* a = GetAlloc();
    return a->methods->Alloc(a, size);
}

static FORCEINLINE void MemFree(void* ptr)
{
    Allocator* a = GetAlloc();
    a->methods->Free(a, ptr);
}

template<size_t N>
static FORCEINLINE u64 HashName(const char (&s)[N])
{
    u64 h = 0;
    const char* p = s;
    while (*p)
    {
        h = (static_cast<s64>(*p++) + h) * 0x401;
        h ^= h >> 6;
    }
    return h;
}

static FORCEINLINE void PushInterned(VM* vm, const char* str)
{
    SharedState* shared = vm->shared;
    StringObj* s = InternScriptString_140B34C60(shared->stringTable, str, -1);
    Object obj;
    obj.type = 0x08000010;
    obj.pad = 0;
    obj.ref = s;
    s->state = shared;
    ++obj.ref->refs;
    u32 top = vm->top++;
    ObjectPtr& slot = vm->stack[top];
    ++obj.ref->refs;
    if (slot.type & 0x08000000u)
    {
        RefCounted* old = slot.ref;
        static_cast<Object&>(slot) = obj;
        if (--old->refs == 0)
            old->Release();
    }
    else
        static_cast<Object&>(slot) = obj;
    if (--obj.ref->refs == 0)
        obj.ref->Release();
}

static FORCEINLINE void PushBoolInline(VM* vm, bool val)
{
    Object obj;
    obj.tag = 0x1000008;
    obj.raw = 0;
    obj.integer = val ? 1 : 0;
    u32 top = vm->top++;
    ObjectPtr& slot = vm->stack[top];
    if (slot.type & 0x08000000u)
    {
        RefCounted* old = slot.ref;
        static_cast<Object&>(slot) = obj;
        if (--old->refs == 0)
            old->Release();
    }
    else
        static_cast<Object&>(slot) = obj;
}

static FORCEINLINE void Pop1(VM* vm)
{
    u32 prev = vm->top - 1;
    vm->top = prev;
    vm->stack[prev].Null();
}

static FORCEINLINE void DefineConstBoolCall(ScriptVM* self, const char* name, int val)
{
    PushInterned(self->vm, name);
    SQ_PushBool_141061CD0(self->vm, val);
    sq_newslot_141064250(self->vm, -3);
}

static FORCEINLINE void DefineConstBoolInline(ScriptVM* self, const char* name, bool val)
{
    PushInterned(self->vm, name);
    PushBoolInline(self->vm, val);
    sq_newslot_141064250(self->vm, -3);
}
}

extern "C" __declspec(dllexport) int Script_RegisterNativeExport(VM* vm, const char* name, void* fn, bool flag, u64 id)
{
    return Miles_RegisterNative_141062AE0(vm, name, fn, 0, flag, id);
}

extern "C" __declspec(dllexport) void AllocCompileBufferExport(VM* vm, bool enable)
{
    BeginCompile_1410655E0(vm, 0, 0, enable);
}

// @decomp va=0x141053d30 symbol=CScriptVM_InitializeVM status=cleaned name=CScriptVM::InitializeVM subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CScriptVM_InitializeVM(ScriptVM* self, int context, float interval)
{
    self->context = context;
    g_ContextMem_14D4F3900[context] += sizeof(SharedState);
    g_ContextBuf_14D4F18F1[context].data[0] = 0;

    SharedState* shared = static_cast<SharedState*>(MemAlloc(sizeof(SharedState)));
    g_TotalMem_14D4F38F8 += sizeof(SharedState);
    ConstructSharedState(shared, context);
    SQSharedState_Init_140B30070(shared, self, context);

    g_ContextMem_14D4F3900[context] += sizeof(VM);
    VM* vm = static_cast<VM*>(MemAlloc(sizeof(VM)));
    g_TotalMem_14D4F38F8 += sizeof(VM);
    InitVM_14109A200(vm, shared, context);
    {
        Object ref;
        ref.type = 0x8001000;
        ref.pad = 0;
        ref.ref = vm;
        ++ref.ref->refs;
        shared->rootVm = ref;
        if (--ref.ref->refs == 0)
            ref.ref->Release();
    }
    shared->rootVmPtr = vm;
    if (!SetupStack_14109B6C0(vm, nullptr, 0x800))
    {
        using DtorFn = void (*)(VM*, int);
        (*reinterpret_cast<DtorFn**>(vm))[0](vm, 0);
        g_ContextMem_14D4F3900[context] -= sizeof(VM);
        g_TotalMem_14D4F38F8 -= sizeof(VM);
        MemFree(vm);
        vm = nullptr;
    }

    self->vm = vm;
    BeginCompile_1410655E0(vm, 0, 0, true);

    if (self->context == 0)
    {
        SQ_InsertHashPair(HashName("PrintFunc"), PrintFunc_141057FD0);
        SQ_InsertHashPair(HashName("PrintFunc_Client"), PrintFunc_Client_141057FD0);
        SQ_InsertHashPair(HashName("PrintFunc_UI"), PrintFunc_UI_141057FD0);
        SQ_InsertHashPair(HashName("IsValidInternal"), IsValidInternal_141058820);
        SQ_InsertHashPair(HashName("CallDebugHook"), CallDebugHook_141053C70);
        SQ_InsertHashPair(HashName("CallErrorHook"), CallErrorHook_141053CA0);
    }

    self->vm->field_68 = self->field_a8;
    self->vm->field_70 = self->field_c0;
    SharedState* sh = self->vm->shared;
    strncpy_1411BD6D0(sh->contextName, g_ContextNames_141320000[self->context], 0x1f);
    sh->contextName[0x1f] = 0;

    void* printFn = PrintFunc_141057FD0;
    if (self->context != 0)
        printFn = (self->context == 1) ? PrintFunc_Client_141057FD0 : PrintFunc_UI_141057FD0;
    self->printFn = printFn;
    {
        u64 addr;
        _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &addr);
        reinterpret_cast<ScriptVM*>(addr)->vm->shared->printFn = printFn;
    }
    self->vm->shared->isDev = (Miles_DeveloperLevel_141053A40() > 0);

    {
        VM* v = self->vm;
        u32 top = v->top++;
        v->stack[top] = v->shared->constTable;
    }

    PushInterned(self->vm, "SERVER");
    SQ_PushBool_141061CD0(self->vm, self->context == 0);
    sq_newslot_141064250(self->vm, -3);

    PushInterned(self->vm, "CLIENT");
    SQ_PushBool_141061CD0(self->vm, self->context == 1);
    sq_newslot_141064250(self->vm, -3);

    PushInterned(self->vm, "UI");
    SQ_PushBool_141061CD0(self->vm, self->context == 2);
    sq_newslot_141064250(self->vm, -3);

    bool isSP = false;
    bool isMP = false;
    bool isPve = false;
    if (self->context != 2)
    {
        int mode = (self->context == 0) ? g_ServerState_14D4EC368->mode : g_ClientState_14171F448->mode;
        isSP = (mode == 3);
        isMP = (mode == 1 || mode == 2);
        isPve = (mode == 2);
    }

    DefineConstBoolCall(self, "SP", isSP);
    DefineConstBoolCall(self, "MP", isMP);
    DefineConstBoolCall(self, "MP_PVEMODE", isPve);
    DefineConstBoolInline(self, "MP_CAMPAIGNCOOP", false);
    DefineConstBoolInline(self, "CONSOLE_PROG", false);
    DefineConstBoolInline(self, "DURANGO_PROG", false);
    DefineConstBoolInline(self, "PS4_PROG", false);
    DefineConstBoolInline(self, "PC_PROG", true);
    DefineConstBoolInline(self, "RODEO", false);
    DefineConstBoolInline(self, "PLAYER_LOCAL_GRAVITY", false);
    Pop1(self->vm);

    sub_14105DCC0(self->vm);
    sub_141060C00(self->vm);

    VM* curVm = self->vm;
    SQ_InsertHashPair(HashName("_sqstd_compiler_error"), CompilerError_14105CCA0);
    SQ_InsertHashPair(HashName("_sqstd_aux_printerror"), AuxPrintError_14105C5E0);
    curVm->shared->compilerError = CompilerError_14105CCA0;
    SQ_PushObject_141062480(curVm, AuxPrintError_14105C5E0);
    Miles_SetErrorHandler_1410617D0(curVm);

    VM* regVm = self->vm;
    Miles_RegisterNative_141062AE0(regVm, "beginelement", BeginElement_140B24440, 0, false, 0);
    Miles_BindClosureType_1410627F0(regVm, 0x1000001, ".s", 0, false, nullptr);
    Miles_RegisterNative_141062AE0(regVm, "endelement", EndElement_140B24500, 0, false, 0);
    Miles_BindClosureType_1410627F0(regVm, 0x1000001, ".s", 0, false, nullptr);
    Miles_RegisterNative_141062AE0(regVm, "attribute", Attribute_140B245C0, 0, false, 0);
    Miles_BindClosureType_1410627F0(regVm, 0x1000001, ".ss", 0, false, nullptr);
    Miles_RegisterNative_141062AE0(regVm, "serialize_debugger_object_collection", SerializeStub_1401E3990, 0, false, 0);
    Miles_BindClosureType_1410627F0(regVm, 0x1000001, ".", 0, false, nullptr);
    Miles_RegisterNative_141062AE0(regVm, "serialize_locals", SerializeStub_1401E3990, 0, false, 0);
    Miles_BindClosureType_1410627F0(regVm, 0x1000001, ".hi", 0, false, nullptr);

    if (Miles_DeveloperLevel_141053A40() > 0)
        self->vm->shared->devFlag = true;

    {
        VM* v = self->vm;
        u32 top = v->top++;
        v->stack[top] = v->root;
    }

    const char** keyIt = g_ReservedKeys_141320030;
    Object* dstKey = self->keys;
    do
    {
        SQ_PushString(self->vm, *keyIt, -1);
        *dstKey = self->vm->stack[self->vm->top - 1];
        if (dstKey->type & 0x08000000u)
        {
            void *slot, *prev;
            ++Lookup_140B34650(self->vm->shared->refTable, dstKey, &slot, &prev, true)->count;
        }
        Pop1(self->vm);
        ++keyIt;
        ++dstKey;
    } while (reinterpret_cast<s64>(keyIt) < reinterpret_cast<s64>(g_ReservedKeysEnd_141320158));

    PushInterned(self->vm, "developer");
    Miles_RegisterNative_141062AE0(self->vm, "developer", DeveloperNative_141053B20, 0, false, 0);
    Miles_CompileClosureType_141062990(self->vm, "int", "");
    sq_newslot_141064250(self->vm, -3);

    PushInterned(self->vm, "GetFunctionSignature");
    Miles_RegisterNative_141062AE0(self->vm, "GetFunctionSignature", GetFuncSig_1410580E0, 0, false, 0);
    Miles_CompileClosureType_141062990(self->vm, "string", "var functionOrName, string fullFunctionName");
    sq_newslot_141064250(self->vm, -3);

    SQ_PushString(self->vm, "IsValid", -1);
    if (self->context == 2)
        Miles_RegisterNative_141062AE0(self->vm, "IsValid", IsValidUI_1410589D0, 0, false, 0);
    else
        Miles_RegisterNative_141062AE0(self->vm, "IsValid", IsValidGame_141058890, 0, false, 0);
    Miles_CompileClosureType_141062990(self->vm, "bool", "var instance");
    sq_newslot_141064250(self->vm, -3);
    Pop1(self->vm);

    SQStack_PushCopy(self->vm, &self->vm->root);
    CoreNative* natIt = g_CoreNatives_14172D220;
    do
    {
        SQ_PushString(self->vm, natIt->name, -1);
        Miles_RegisterNative_141062AE0(self->vm, natIt->name, natIt->fn, 0, false, 0);
        Miles_BindClosureType_1410627F0(self->vm, natIt->retType, ".", 0, true, nullptr);
        sq_newslot_141064250(self->vm, -3);
        ++natIt;
    } while (reinterpret_cast<s64>(natIt) < reinterpret_cast<s64>(g_CoreNativesEnd_14172D360));
    Pop1(self->vm);

    self->field_30 = -1;
    InitializeSignals_14104D480(self, self->vm, interval);
    if (Script_LoadScriptFile_141055630(self, "scripts/vscripts/init.nut", "init.nut", 0))
        Script_LoadScriptFile_141055630(self, "scripts/vscripts/init.nut", "init.nut", 1);
    return true;
}
