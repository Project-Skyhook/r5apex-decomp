// Squirrel VM core operations, bytecode compiler, lexer, and function prototypes

#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>
#include <new>
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

// ---------------------------------------------------------------------------
// Squirrel VM & compiler structures
// ---------------------------------------------------------------------------

enum SQObjectType : u32
{
    OT_NULL          = 0x01000001u,
    OT_INTEGER       = 0x05000002u,
    OT_FLOAT         = 0x05000004u,
    OT_BOOL          = 0x01000008u,
    OT_STRING        = 0x08000010u,
    OT_TABLE         = 0x0A000020u,
    OT_ARRAY         = 0x08000040u,
    OT_FUNCPROTO     = 0x08002000u,
    SQOBJECT_NUMERIC = 0x04000000u,
};

struct SQString
{
    u8 _pad00[0x40];
    char _val[1];
};

struct SQObjectPtr
{
    SQObjectType _type;
    u32 _structOffset;
    union
    {
        s32 nInteger;
        f32 fFloat;
        void* pRaw;
        u64 nRaw;
    } _unVal;

    SQObjectPtr() : _type(OT_NULL), _structOffset(0) { _unVal.pRaw = nullptr; }
};

struct SQInstruction
{
    s32 _arg1;
    s32 _arg0;
    s32 _arg1_ext;
    u16 _arg2;
    u16 _arg3;
};

struct SQInstructionInit
{
    u32 _op;
    s32 _arg0;
    void* _arg1;
    s32 _arg2;
};

struct SQLineInfo
{
    s32 _line;
    s32 _op;
};

struct SQLocalVarInfo
{
    SQObjectPtr _name;
    u64 _pos;
    u32 _start_op = 0;
    u32 _end_op = 0;
    u8 _pad20[0x08];
};

struct SQOuterVar
{
    u64 flags;
    SQObjectPtr source;
    SQObjectPtr name;
    u64 index;
};
struct SQFunctionProto;
struct SQSharedState
{
    byte pad[0x4288];
    SQFunctionProto* head;
    byte state[0x4430 - 0x4290];
    int context;
};
extern "C" void* Table_1415B9BA0[];

struct SQFunctionProto
{
    void** methods;
    u32 refs;
    void* weak;
    int context;
    void* user;
    SQFunctionProto* next;
    SQFunctionProto* previous;
    SQSharedState* shared;
    void* allocation;
    SQObjectPtr source, name;
    u64 mode;
    SQObjectPtr type;
    int stack;
    int flags;
    int params;
    s32 _nlocalvarinfos;
    SQLocalVarInfo* _localvarinfos;
    s32 _nlineinfos;
    u32 _pad9C;
    SQLineInfo* _lineinfos;
    s32 _nliterals;
    u32 _padAC;
    SQObjectPtr* _literals;
    s32 _nparameters;
    u32 _padBC;
    SQObjectPtr* _parameters;
    s32 _nfunctions;
    u32 _padCC;
    SQObjectPtr* _functions;
    s32 _nouterrefs;
    u32 _padDC;
    u64* _outerrefs;
    s32 _noutervalues;
    u32 _padEC;
    SQOuterVar* _outervalues;
    s32 _ndefaultparams;
    u32 _padFC;
    SQObjectPtr* _defaultparams;
    s32 _nstaticvars;
    u32 _pad10C;
    SQObjectPtr* _staticvars;
    u8 _pad118[0x04];
    s32 _ninstructions;
    SQInstruction _instructions[1];
};

static_assert(sizeof(SQOuterVar) == 48, "Outer variable stride");
static_assert(sizeof(SQLocalVarInfo) == 40, "Local variable stride");
static_assert(offsetof(SQFunctionProto, _instructions) == 0x120, "Inline instruction array");

struct SQUpvalClosure
{
    u32 _flags;
    s32 _base;
    u8* _proto;
};

struct SQClass
{
    u8 _pad00[0x48];
    SQClass* _base;
    u8 _pad50[0x58];
    void* _typetag;
    SQObjectType _name_type;
    u32 _name_pad;
    SQString* _name;
};

struct SQInstance
{
    u8 _pad00[0x48];
    SQClass* _class;
};

struct SQVectorU32
{
    s32 _context;
    u32 _pad04;
    u32* _vals;
    u32 _size;
    u32 _allocated;
};

struct SQVectorLineInfo
{
    s32 _context;
    u32 _pad04;
    SQLineInfo* _vals;
    u32 _size;
    u32 _allocated;
};

struct SQExpNodeLoc
{
    u8 _pad00[0x10];
    u32 _line;
    u32 _column;
};

struct SQLexer
{
    u8 _pad00[0x18];
    u32 _currentline;
    u32 _currentcolumn;
    u8 _pad20[0x18];
    s32 (__fastcall* _readf)(void* up);
    u8 _pad40[0x10];
    void* _up;
    u8 _pad58[0x08];
    u8 _currdata;
    u8 _pad61[0x27];
    void (__fastcall* _errfunc)(void* target, const char* fmt, va_list args);
    void* _errtarget;
};

struct SQFuncState
{
    u8 _pad00[0x4328];
    SQLocalVarInfo* _vlocals;
    u8 _pad4330[0xD0];
    SQInstruction* _instructions;
    s32 _instructions_size;
    u8 _pad440C[0x1C];
    s32 _instruction_base;
    u8 _pad442C[0x6C];
    SQVectorLineInfo _lineinfos;
    u8 _pad44B0[0x50];
    s32 _lastline;
    u8 _pad4504[0x04];
    bool _bFlag;
    u8 _pad4509[0x37];
    SQLexer* _lexer;
    u8 _pad4548[0x08];
    void (__fastcall* _errfunc)(void* target, const char* fmt, va_list args);
    void* _errtarget;
};

struct SQVM
{
    u8 _pad00[0x54];
    u32 _stackbase;
    SQObjectPtr* _stackbase_ptr;
    u8 _pad60[0x20];
    u8 _stack_vec[0x08];
    SQObjectPtr* _stack;
};

struct CSquirrelVM
{
    void* vftable;
    SQVM* m_hVM;
};

// ---------------------------------------------------------------------------
// External runtime / engine symbols
// ---------------------------------------------------------------------------

extern "C" {
    s32 V_snprintf_sq(char* pDest, s64 maxLen, const char* pFormat, ...);
    s64 CSquirrelVM__RegisterFunctionGuts(CSquirrelVM* self, void* binding, s32 a3, bool a4, bool a5);
    void SQVM_RaiseError_Fn(SQVM* v, const char* fmt, ...);
    void* sq_vm_realloc(void* p, u32 oldsize, u32 newsize, s32 context);
    void SQLexer_Error_Ext(SQLexer* lex, const char* fmt, ...);
    void SQStack_Resize(void* stackVec, u32 newSize, const SQObjectPtr* fill);
    void SQObject_CloneField(SQObjectPtr* dst, const SQObjectPtr* src, void* ctx, s32 flags);
    void SQObject_CopyField(SQObjectPtr* dst, const SQObjectPtr* src, void* ctx, s32 flags);
}

// ---------------------------------------------------------------------------
// Squirrel VM & compiler functions
// ---------------------------------------------------------------------------

// @decomp va=0x14108dcc0 symbol=SQVM_Describe status=cleaned name=SQVM::Describe subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQVM_Describe(void* self, char* buf, s32 bufSize)
{
    (void)self;
    return V_snprintf_sq(buf, bufSize, "/*thread*/");
}

// @decomp va=0x141056040 symbol=CSquirrelVM_RegisterFunction status=cleaned name=CSquirrelVM__RegisterFunction subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s64 CSquirrelVM_RegisterFunction(CSquirrelVM* self, void* binding, bool bFlag)
{
    return CSquirrelVM__RegisterFunctionGuts(self, binding, 0, bFlag, false);
}

// @decomp va=0x141083fc0 symbol=SQFunctionProto_Describe status=cleaned name=SQFunctionProto::Describe subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQFunctionProto_Describe(SQFunctionProto* self, char* buf, s32 bufSize)
{
    return V_snprintf_sq(buf, bufSize, "/*funcproto*/ %s", static_cast<SQString*>(self->name._unVal.pRaw)->_val);
}

// @decomp va=0x141086a80 symbol=SQFuncState_ResetInstructionBase status=cleaned name=SQFuncState::ResetInstructionBase subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQFuncState_ResetInstructionBase(SQFuncState* self)
{
    self->_instruction_base = self->_instructions_size;
    self->_bFlag = false;
}

// @decomp va=0x141098cc0 symbol=SQInstruction_Init_141098CC0 status=cleaned name=SQInstruction::SQInstruction subsys=squirrel_vm
extern "C" DECOMP_NOINLINE SQInstructionInit* SQInstruction_Init_141098CC0(SQInstructionInit* self, s32 arg0, u32 op, void* arg1, s32 arg2)
{
    self->_arg2 = arg2;
    self->_arg0 = arg0;
    self->_op = op;
    self->_arg1 = arg1;
    return self;
}

// @decomp va=0x1410860f0 symbol=SQFuncState_IsLocalVarString status=cleaned name=SQFuncState::IsLocalVarString subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQFuncState_IsLocalVarString(SQFuncState* self, u32 idx)
{
    return self->_vlocals[idx]._name._type == OT_STRING;
}

// @decomp va=0x14109c620 symbol=SQVM_GetUpvalSlot status=cleaned name=SQVM::GetUpvalSlot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE SQObjectPtr* SQVM_GetUpvalSlot(SQUpvalClosure* closure, s32 idx)
{
    return reinterpret_cast<SQObjectPtr*>(closure->_proto + 0x48) + (closure->_base + idx);
}

// @decomp va=0x1410860d0 symbol=SQFuncState_SetLocalVarStartOp status=cleaned name=SQFuncState::SetLocalVarStartOp subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQFuncState_SetLocalVarStartOp(SQFuncState* self, u32 idx)
{
    self->_vlocals[idx]._start_op = static_cast<u32>(self->_instructions_size);
}

// @decomp va=0x1410852a0 symbol=SQFuncState_SetInstructionArg0 status=cleaned name=SQFuncState::SetInstructionArg0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQFuncState_SetInstructionArg0(SQFuncState* self, u32 pos, s32 unused, s32 arg0)
{
    (void)unused;
    self->_instructions[pos]._arg1_ext = 0;
    self->_instructions[pos]._arg0 = arg0;
    self->_instructions[pos]._arg2 = 0;
    self->_instructions[pos]._arg3 = 0;
}

// @decomp va=0x1410852e0 symbol=SQFuncState_SetInstructionParam status=cleaned name=SQFuncState::SetInstructionParam subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQFuncState_SetInstructionParam(SQFuncState* self, u32 pos, s32 param, s32 val)
{
    switch (param)
    {
    case 0:
        self->_instructions[pos]._arg1_ext = val;
        break;
    case 1:
    case 4:
        self->_instructions[pos]._arg0 = val;
        break;
    case 2:
        self->_instructions[pos]._arg2 = static_cast<u8>(val);
        break;
    case 3:
        self->_instructions[pos]._arg3 = static_cast<u8>(val);
        break;
    }
}

// @decomp va=0x1410a27d0 symbol=SQVM_ResizeStack status=cleaned name=SQVM::ResizeStack subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_ResizeStack(SQVM* self, u32 newSize)
{
    SQObjectPtr nullObj;
    nullObj._type = OT_NULL;
    nullObj._structOffset = 0;
    nullObj._unVal.nRaw = 0;
    SQStack_Resize(self->_stack_vec, newSize, &nullObj);
    self->_stackbase_ptr = &self->_stack[self->_stackbase];
    return true;
}

// @decomp va=0x14109d1f0 symbol=SQVM_CheckEntityClass status=cleaned name=SQVM::CheckEntityClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_CheckEntityClass(SQVM* self, const SQObjectPtr* obj, void* requiredTag)
{
    if (obj->_type == OT_NULL)
    {
        SQVM_RaiseError_Fn(self, "Entity is null");
        return false;
    }

    SQClass* cls = static_cast<SQInstance*>(obj->_unVal.pRaw)->_class;
    for (SQClass* cur = cls; cur != nullptr; cur = cur->_base)
    {
        if (cur->_typetag == requiredTag)
        {
            return true;
        }
    }

    const char* clsName = (cls->_name_type == OT_STRING) ? cls->_name->_val : "unknown";
    SQVM_RaiseError_Fn(self, "Entity class \"%s\" doesn't match required class for this index or function call", clsName);
    return false;
}

// @decomp va=0x141083860 linkage=internal symbol=SQFunctionProto_LinkPointers status=cleaned name=SQFunctionProto::LinkPointers subsys=squirrel_vm
extern "C" {
static DECOMP_NOINLINE void SQFunctionProto_LinkPointers(SQFunctionProto* self)
{
    SQObjectPtr* literals = reinterpret_cast<SQObjectPtr*>(&self->_instructions[self->_ninstructions]);
    self->_literals = literals;
    SQObjectPtr* params = self->_literals + self->_nliterals;
    self->_parameters = params;
    SQObjectPtr* funcs = self->_parameters + self->_nparameters;
    self->_functions = funcs;
    u64* outerrefs = reinterpret_cast<u64*>(self->_functions + self->_nfunctions);
    self->_outerrefs = outerrefs;
    SQOuterVar* outervals = reinterpret_cast<SQOuterVar*>(self->_outerrefs + self->_nouterrefs);
    self->_outervalues = outervals;
    SQLineInfo* lineinfos = reinterpret_cast<SQLineInfo*>(self->_outervalues + self->_noutervalues);
    self->_lineinfos = lineinfos;
    SQLocalVarInfo* localvars = reinterpret_cast<SQLocalVarInfo*>(self->_lineinfos + self->_nlineinfos);
    self->_localvarinfos = localvars;
    SQObjectPtr* defparams = reinterpret_cast<SQObjectPtr*>(localvars + self->_nlocalvarinfos);
    self->_defaultparams = defparams;
    self->_staticvars = defparams + self->_ndefaultparams;
}
}

// @decomp va=0x1410900a0 symbol=SQVM_CloneSevenFields status=cleaned name=SQVM::CloneSevenFields subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_CloneSevenFields(SQObjectPtr* dst, const SQObjectPtr* src, void* ctx, s32 flags)
{
    SQObject_CloneField(&dst[0], &src[0], ctx, flags);
    SQObject_CloneField(&dst[1], &src[1], ctx, flags);
    SQObject_CloneField(&dst[2], &src[2], ctx, flags);
    SQObject_CloneField(&dst[3], &src[3], ctx, flags);
    SQObject_CloneField(&dst[4], &src[4], ctx, flags);
    SQObject_CloneField(&dst[5], &src[5], ctx, flags);
    SQObject_CloneField(&dst[6], &src[6], ctx, flags);
}

// @decomp va=0x141095c60 symbol=SQVM_CopySevenFields status=cleaned name=SQVM::CopySevenFields subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_CopySevenFields(SQObjectPtr* dst, const SQObjectPtr* src, void* ctx, s32 flags)
{
    SQObject_CopyField(&dst[0], &src[0], ctx, flags);
    SQObject_CopyField(&dst[1], &src[1], ctx, flags);
    SQObject_CopyField(&dst[2], &src[2], ctx, flags);
    SQObject_CopyField(&dst[3], &src[3], ctx, flags);
    SQObject_CopyField(&dst[4], &src[4], ctx, flags);
    SQObject_CopyField(&dst[5], &src[5], ctx, flags);
    SQObject_CopyField(&dst[6], &src[6], ctx, flags);
}

extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_TotalBytes_14D4F38F8;

// @decomp va=0x141083930 symbol=CreateProto_141083930 status=cleaned name=SQFunctionProto::Create subsys=squirrel_vm
extern "C" DECOMP_NOINLINE SQFunctionProto* CreateProto_141083930(SQSharedState* ss, int instructions,
    int literals, int parameters, int functions, int outerRefs, int outerValues, int lines, int locals, int defaults, int statics)
{
    unsigned bytes = 0x12f + 16 * (instructions + literals + parameters + functions + defaults)
                   + 48 * outerValues + 40 * locals + 8 * (outerRefs + lines + statics);
    g_ContextBytes_14D4F3900[ss->context] += bytes;
    void* raw = PointerOps::ThroughCarry(MemAlloc_Get()->AllocImpl(bytes));
    g_TotalBytes_14D4F38F8 += bytes;
    auto p = reinterpret_cast<SQFunctionProto*>((uintptr_t(raw) + 15) & ~uintptr_t(15));
    p->allocation = raw;
    p->context = ss->context;
    p->methods = Table_1415B9BA0;
    p->refs = 0;
    p->weak = nullptr;
    new (&p->source) SQObjectPtr;
    new (&p->name) SQObjectPtr;
    new (&p->type) SQObjectPtr;
    p->next = nullptr;
    p->flags = 0;
    *PointerOps::ThroughCarry(&p->previous) = nullptr;
    p->shared = ss;
    p->next = ss->head;
    if (ss->head)
        ss->head->previous = p;
    ss->head = p;
    p->_ninstructions = instructions;
    p->_nliterals = literals;
    p->_nparameters = parameters;
    p->_nfunctions = functions;
    p->_nouterrefs = outerRefs;
    p->_noutervalues = outerValues;
    p->_nlineinfos = lines;
    p->_nlocalvarinfos = locals;
    p->_ndefaultparams = defaults;
    p->_nstaticvars = statics;
    SQFunctionProto_LinkPointers(p);
    for (int i = 0; i < p->_nliterals; ++i)
        new (&p->_literals[i]) SQObjectPtr;
    for (int i = 0; i < p->_nparameters; ++i)
        new (&p->_parameters[i]) SQObjectPtr;
    for (int i = 0; i < p->_nfunctions; ++i)
        new (&p->_functions[i]) SQObjectPtr;
    for (int i = 0; i < p->_noutervalues; ++i)
        new (&p->_outervalues[i]) SQOuterVar;
    for (int i = 0; i < p->_nlocalvarinfos; ++i)
        new (&p->_localvarinfos[i]) SQLocalVarInfo;
    for (int i = 0; i < p->_ndefaultparams; ++i)
        new (&p->_defaultparams[i]) SQObjectPtr;
    return p;
}

namespace SQRestore {
// Squirrel VM: restores serialized function prototype metadata and native bindings.

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

};


struct Type
{
    u64 key;
    void* data;
};
union TypeRef
{
    int index;
    Type* ptr;
};
struct Parameter
{
    Object name;
    TypeRef type;
    byte info[16];
};
struct Local
{
    u64 info;
    Object name;
    Object value;
    TypeRef type;
};
struct Proto;
struct State
{
    byte pad[0x4208];
    Type* types;
    byte reserved[0x78];
    Proto* first;
};
template<class T>
struct Array
{
    int count;
    T* data;
};
struct Proto
{
    void* methods;
    u32 refs;
    byte info[28];
    Proto* next;
    Proto* prev;
    State* owner;
    Proto* self;
    Object sourceName;
    Object name;
    TypeRef returnType;
    Object description;
    byte header[12];
    int parameterCount;
    Parameter* parameters;
    byte code[16];
    Array<Object> literals;
    Array<Object> outerValues;
    Array<Object> functions;
    Array<TypeRef> types;
    Array<Local> locals;
    Array<Object> defaults;
    Array<u64> nativeRefs;
};
struct Native
{
    u64 id;
    u64 value;
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_ProtoMethods_14241D5F8;
extern "C" Native g_Natives_169689A60[];
extern "C" void RestoreBase_141094030(Proto*, Proto*, const Object**, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const Object**, int);

static FORCEINLINE Type* ResolveType(TypeRef value)
{
    return g_State_1660AB2E8->types + value.index;
}
static FORCEINLINE u64 ResolveNative(u64 id)
{
    if (!id)
        return 0;
    u32 slot = u32(id) & 8191;
    u32 idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot));
    if (g_Natives_169689A60[slot].id != id)
    {
        u32 key;
        _addcarry_u32(0, u32(id), 0, &key);
        do
        {
            slot = u32(++key) & 8191;
            _addcarry_u32(0, slot, 0, &idx);
        } while (g_Natives_169689A60[slot].id != id);
    }
    return g_Natives_169689A60[idx].value;
}
}

// @decomp va=0x141094a00 symbol=RestoreProto_141094A00 status=cleaned name=RestoreProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreProto_141094A00(Proto* proto, Proto* source, const Object** cursor, int context)
{
    RestoreBase_141094030(proto, source, cursor, context);
    proto->methods = g_ProtoMethods_14241D5F8;
    proto->next = nullptr;
    proto->prev = nullptr;
    proto->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    proto->next = state->first;
    if (state->first)
        state->first->prev = proto;
    state->first = proto;
    RestoreObject_141097690(&proto->sourceName, &source->sourceName, cursor, context);
    RestoreObject_141097690(&proto->name, &source->name, cursor, context);
    proto->returnType.ptr = ResolveType(source->returnType);
    RestoreObject_141097690(&proto->description, &source->description, cursor, context);
    proto->self = proto;
    SQFunctionProto_LinkPointers(reinterpret_cast<SQFunctionProto*>(source));
    SQFunctionProto_LinkPointers(reinterpret_cast<SQFunctionProto*>(proto));

    for (int i = 0; i < source->parameterCount; ++i)
    {
        Parameter& src = source->parameters[i];
        Parameter& param = proto->parameters[i];
        RestoreObject_141097690(&param.name, &src.name, cursor, context);
        param.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->literals.count; ++i)
        RestoreObject_141097690(proto->literals.data + i, source->literals.data + i, cursor, context);
    for (int i = 0; i < source->outerValues.count; ++i)
        RestoreObject_141097690(proto->outerValues.data + i, source->outerValues.data + i, cursor, context);
    for (int i = 0; i < source->functions.count; ++i)
        RestoreObject_141097690(proto->functions.data + i, source->functions.data + i, cursor, context);
    for (int i = 0; i < source->locals.count; ++i)
    {
        Local& src = source->locals.data[i];
        Local& local = proto->locals.data[i];
        RestoreObject_141097690(&local.name, &src.name, cursor, context);
        RestoreObject_141097690(&local.value, &src.value, cursor, context);
        local.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->defaults.count; ++i)
        RestoreObject_141097690(proto->defaults.data + i, source->defaults.data + i, cursor, context);
    for (int i = 0; i < source->types.count; ++i)
        proto->types.data[i].ptr = ResolveType(source->types.data[i]);
    for (int i = 0; i < source->nativeRefs.count; ++i)
    {
        u64& value = proto->nativeRefs.data[i];
        u64 id = source->nativeRefs.data[i];
        if ((id & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
            value = ResolveNative(id);
    }
    --proto->refs;
}
} // namespace SQRestore

namespace SQWrite {
// Source Engine vscript: WriteProto implementation.

namespace
{
struct Object
{
    u64 type, value;
};

union Type
{
    Object* pointer;
    int index;
};

struct Local
{
    Object name;
    Type type;
    int start, end, slot, flags;
};
struct Outer
{
    u64 kind;
    Object source, name;
    Type type;
};

template<class T>
struct List
{
    int count;
    T* data;
};

struct Proto
{
    byte pad[0x48];
    Object source, name;
    Type result;
    Object signature;
    byte reserved[12];
    int localCount;
    Local* locals;
    byte pad2[16];
    List<Object> literals, functions, parameters;
    List<Type> types;
    List<Outer> outers;
    List<Object> defaults;
    List<u64> native;
};

struct State
{
    byte pad[0x4208];
    Object* types;
};

struct Binding
{
    u64 id;
    u64 address;
};

extern "C" State* g_State_1660AB2E8;
extern "C" Binding g_NativeByPointer_169669A60[];
extern "C" void WriteBase_14108E0B0(Proto*, Proto*, byte**, int);
extern "C" void WriteObject_1410925B0(Object*, Object*, byte**, int);

template<class T>
static FORCEINLINE T* Image(Proto* src, Proto* dst, T* field)
{
    ptrdiff_t offset = reinterpret_cast<byte*>(field) - reinterpret_cast<byte*>(src);
    return reinterpret_cast<T*>(reinterpret_cast<byte*>(dst) + offset);
}

static FORCEINLINE void WriteType(Type& src, Type& dst)
{
    dst.index = int(src.pointer - g_State_1660AB2E8->types);
}

static FORCEINLINE void WriteList(Proto* src, Proto* dst, List<Object>& list, byte** output, int flags)
{
    for (int i = 0; i < list.count; ++i)
    {
        auto value = &list.data[i];
        WriteObject_1410925B0(value, Image(src, dst, value), output, flags);
    }
}
}

// @decomp va=0x14108e740 symbol=WriteProto_14108E740 status=cleaned name=WriteProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteProto_14108E740(Proto* src, Proto* dst, byte** output, int flags)
{
    WriteBase_14108E0B0(src, dst, output, flags);
    WriteObject_1410925B0(&src->source, &dst->source, output, flags);
    WriteObject_1410925B0(&src->name, &dst->name, output, flags);
    WriteType(src->result, dst->result);
    WriteObject_1410925B0(&src->signature, &dst->signature, output, flags);
    SQFunctionProto_LinkPointers(reinterpret_cast<SQFunctionProto*>(dst));
    for (int i = 0; i < src->localCount; ++i)
    {
        auto local = &src->locals[i];
        auto image = Image(src, dst, local);
        WriteObject_1410925B0(&local->name, &image->name, output, flags);
        WriteType(local->type, image->type);
    }
    WriteList(src, dst, src->literals, output, flags);
    WriteList(src, dst, src->functions, output, flags);
    WriteList(src, dst, src->parameters, output, flags);
    for (int i = 0; i < src->outers.count; ++i)
    {
        auto outer = &src->outers.data[i];
        auto image = Image(src, dst, outer);
        WriteObject_1410925B0(&outer->source, &image->source, output, flags);
        WriteObject_1410925B0(&outer->name, &image->name, output, flags);
        WriteType(outer->type, image->type);
    }
    WriteList(src, dst, src->defaults, output, flags);
    for (int i = 0; i < src->types.count; ++i)
        WriteType(src->types.data[i], dst->types.data[i]);
    for (int i = 0; i < src->native.count; ++i)
    {
        auto entry = &src->native.data[i];
        auto image = Image(src, dst, entry);
        u64 address = *entry;
        if ((address & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
        {
            u64 id;
            if (!address)
                id = 0;
            else
            {
                u64 key = address >> 4;
                unsigned step = 0;
                int slot = key & 8191;
                while (g_NativeByPointer_169669A60[slot].address != address)
                    slot = (++step + key) & 8191;
                id = g_NativeByPointer_169669A60[slot].id;
            }
            *image = id;
        }
    }
}
} // namespace SQWrite
