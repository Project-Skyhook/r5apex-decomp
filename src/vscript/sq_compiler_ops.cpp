// Squirrel compiler, lexer, vector, and VM helper operations

#include "tier0/platform.h"
#include <stdarg.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

struct SQObject
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        f32 _fFloat;
        void* _pPtr;
        u64 _u64;
    };
};

struct SQObjectRef
{
    void* _vftable;
    s32 _uiRef;
};

struct SQLexerObj
{
    u8 _pad00[0x18];
    s32 _currentline;                         // +0x18
    s32 _currentcolumn;                       // +0x1C
    u8 _pad20[0x18];
    s32 (__fastcall* _readf)(void*);          // +0x38
    u8 _pad40[0x10];
    void* _up;                                // +0x50
    u8 _pad58[0x08];
    u8 _currdata;                             // +0x60
    u8 _pad61[0x27];
    void (__fastcall* _errfunc)(void*, const char*, va_list); // +0x88
    void* _errtarget;                         // +0x90
};

struct SQExpNode
{
    s32 _op;             // +0x00
    u32 _loc;            // +0x04
    s32 _numArgs;        // +0x08
    u32 _pad0C;
    void* _pExtra;       // +0x10
    SQObject _val;       // +0x18
};

struct SQExpNodeLoc
{
    u8 _pad00[0x10];
    s32 _line;           // +0x10
    s32 _col;            // +0x14
};

struct SQSharedCompilerMem
{
    u8 _pad00[0x4008];
    void* _pCurExtra;    // +0x4008
    u8 _pad4010[0x258];
    u8* _pExpNodeCur;    // +0x4268
    u8* _pExpNodeEnd;    // +0x4270
};

struct SQVarEntry
{
    SQObject _name;      // +0x00
    s32 _pos;            // +0x10
    s32 _pad14;
};

struct SQLineInfo
{
    s32 _line;
    s32 _op;
};

struct SQLineInfoVec
{
    u32 _allocTag;       // +0x00
    u32 _pad04;
    SQLineInfo* _vals;   // +0x08
    u32 _size;           // +0x10
    u32 _allocated;      // +0x14
};

struct SQFuncStateObj
{
    SQVarEntry _vlocals[256];      // +0x0000 .. +0x1800
    s32 _vlocalsCount;             // +0x1800
    s32 _scopeLocals[32];          // +0x1804
    s32 _scopeOutVars[32];         // +0x1884
    s32 _scopeDepth;               // +0x1904
    u8 _pad1908[0x2508];
    s32 _outVarCount;              // +0x3E10
    u8 _pad3E14[0x5F4];
    s32 _nInstructions;            // +0x4408
    u8 _pad440C[0x8C];
    SQLineInfoVec _lineinfos;      // +0x4498
    u8 _pad44B0[0x50];
    s32 _lastline;                 // +0x4500
    u8 _pad4504[0x0C];
    SQSharedCompilerMem* _pShared; // +0x4510
    u8 _pad4518[0x20];
    s32 _nExpNodeBytes;            // +0x4538
    u32 _pad453C;
    SQLexerObj* _pLexer;           // +0x4540
    u8 _pad4548[0x08];
    void (__fastcall* _errfunc)(void*, const char*, va_list); // +0x4550
    void* _errtarget;              // +0x4558
};

struct SQVectorU32
{
    u32 _allocTag;
    u32 _pad04;
    u32* _vals;
    u32 _size;
    u32 _allocated;
};

struct SQElem24
{
    u64 a;
    u64 b;
    u64 c;
};

struct SQVector24
{
    u32 _allocTag;
    u32 _pad04;
    SQElem24* _vals;
    u32 _size;
    u32 _allocated;
};

struct SQCallInfo
{
    u64 f00;
    u64 f08;
    SQObject f10;
    SQObject f20;
    u64 f30;
    u64 f38;
    union
    {
        u64 f40;
        struct
        {
            u32 f40_lo;
            u32 f44;
        };
    };
};

struct SQCallInfoShort
{
    u8 _pad00[0x44];
    s16 _nVargs;
    u16 _nVargBase;
};

struct SQVMObj
{
    u8 _pad00[0x48];
    void* _callsstack;    // +0x48
    u8 _pad50[0x50];
    SQObject* _stackVals; // +0xA0
    u8 _padA8[0x18];
    u32 _callsstacksize;  // +0xC0
    u32 _padC4;
    u8 _callstackVec[8];  // +0xC8
    void* _callstackData; // +0xD0
};

struct SQNativeParamInfo
{
    u8 _pad00[0x08];
    u8* _pCounts;         // +0x08 -> [0]=expected, [1]=optional, [2]=variadic
};

struct SQNativeClosureObj
{
    u8 _pad00[0x88];
    char* _pNameObj;      // +0x88 (string data at +0x40)
    SQNativeParamInfo* _pParamInfo; // +0x90
};

struct SQGeneratorObj
{
    void* _vftable;
    s32 _uiRef;
    u8 _pad0C[0x1C];
    SQObject _closure;    // +0x28
};

struct SQHashEntry
{
    void* key;
    void* val;
};

struct SSOString
{
    union
    {
        char* _ptr;
        char _buf[16];
    };
    u64 _size;
    u64 _cap;
};

struct SSOStringTableObj
{
    u8 _pad00[0x4C0];
    SSOString* _entries;
};

struct RBTreeNode
{
    RBTreeNode* _left;
    RBTreeNode* _parent;
    RBTreeNode* _right;
    u8 _color;
    u8 _isNil;
    u8 _pad1A[6];
    s64 _key;
};

struct RBTreeObj
{
    void* _alloc;
    RBTreeNode* _head;
};

struct DequeProxyObj
{
    void** _proxy;
    u64 f08;
    u64 f10;
    u64 f18;
    u64 f20;
};

struct PRNGStateObj
{
    u8 _pad00[0x368];
    u32 s0;
    u32 s1;
    u32 s2;
    u32 s3;
    u64 counter;
};

struct LSXEventBase
{
    u8 _pad00[0xD8];
    u64 _timerHandle;   // +0xD8
    u8 _padE0[0xA8];
    s64 _deadline;      // +0x188
    void* _pManager;    // +0x190
};

class ILSXRequestCallback
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual u32 GetStatus() = 0; // +0x40
};

typedef u32 (__fastcall* FnLSXReqCb)(void* ctx, void* data, u64 count, u32 status);

template <size_t Offset>
struct LSXRequestCbObj
{
    u8 _pad[Offset];
    FnLSXReqCb _pfn;
    void* _ctx;
    u64 _count;
    u8 _data[8];
};

class ILSXChallengeEvent
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual bool HasCallback() = 0; // +0x28
    virtual void Slot6() = 0;
    virtual bool IsValid() = 0;     // +0x38
};

typedef u32 (__fastcall* FnChallengeCb)(void* ctx, void* payload);

struct LSXChallengeEventObj
{
    u8 _pad00[0x10];
    u8 _payload[0x180];
    void* _ctx;            // +0x190
    FnChallengeCb _pfn;    // +0x198
};

struct TermCheckObj
{
    u64 f00;
    s32 f08;
};

// ---------------------------------------------------------------------------
// External symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern SQHashEntry g_SQVMHashTable[8192];
    extern void* g_pSQGeneratorVftable;
    extern s32 g_OriginLogLineBase;
    extern s32 g_OriginSDKRefCount;
    extern void* g_OriginSDKRefs[64];

    __declspec(noreturn) void Util_Abort_1411C3A14();
    s32 sqstd_format(void* v, void* arg2, s32 nformatstringidx, s32* outlen, char** output);
    void* Util_AllocBytes(size_t n);
    void* Util_memcpy(void* dst, const void* src, size_t n);
    void* SQMem_Realloc(void* p, u32 oldSize, u32 newSize, u32 allocTag);
    void SQLexer_Error(SQLexerObj* self, const char* fmt, ...);
    void SQCompiler_Error(SQFuncStateObj* self, const char* fmt, ...);
    s64 Origin_GetTimeTicks();
    u64 LSXEvent_Schedule(void* mgr, void* ev, s32 flags);
    const char* Origin_GetErrorStr(u32 err);
    u32 Origin_LogError(u32 err, const char* msg, const char* file, s32 line, const char* func);
    void SQGenerator_InitBase(SQGeneratorObj* self, void* shared);
    void SQObject_AssignRef(SQObject* dst, const SQObject* src, void* a3, s32 a4);
    void SQCallStack_Resize(void* vec, u32 newSize, const SQCallInfo* fill);
    const char* SQ_IdType2NameS1(s32 type);
    void SQVM_RaiseError(SQVMObj* vm, const char* fmt, ...);
    void SQObject_Copy(SQObject* dst, const SQObject* src);
}

// ---------------------------------------------------------------------------
// Utility & Compiler / Lexer helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1410a7ee0 symbol=SQ_CheckAbort status=cleaned name=SQ_CheckAbort subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_CheckAbort(const TermCheckObj* self)
{
    if (self->f08 != 0)
    {
        Util_Abort_1411C3A14();
    }
}

template <size_t Offset>
static DECOMP_FORCEINLINE u32 LSXRequest_DispatchCallbackImpl(void* pObj)
{
    LSXRequestCbObj<Offset>* self = static_cast<LSXRequestCbObj<Offset>*>(pObj);
    if (self->_pfn)
    {
        ILSXRequestCallback* iface = static_cast<ILSXRequestCallback*>(pObj);
        u32 status;
        u64 count;
        void* data;
        if (iface->GetStatus() == 0)
        {
            status = iface->GetStatus();
            count = self->_count;
            data = self->_data;
        }
        else
        {
            status = iface->GetStatus();
            count = 0;
            data = nullptr;
        }
        return self->_pfn(self->_ctx, data, count, status);
    }
    return 0xA2000005u;
}

// ---------------------------------------------------------------------------
// Squirrel / Origin event handler thunks & accessors
// ---------------------------------------------------------------------------

extern "C" {
    extern void* g_OriginEventVftable_1412A73B0;
    void OriginFree_1410E8670(void* p);
    void Origin_SSO3_Dtor_a7380(u8* p);
    void Origin_SSO2_Dtor_bbe30(u8* p);
    void Origin_SSO8_Dtor(u8* p);
    void Origin_SSO2_Dtor_a7c40(u8* p);
    void Origin_SSO3_Dtor_a7a70(u8* p);
    void Origin_SSO4_Dtor_bc260(u8* p);
    void EventHandler_VFunc0_Target(void* p);
    __declspec(noreturn) void Util_ThrowLengthError_141158A70(const char* msg);
}

// @decomp va=0x1410b1dd0 symbol=SQ_DeallocThunk_b1dd0 status=cleaned name=SQ_DeallocThunk_b1dd0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b1dd0(void* unused, void* p) { (void)unused; OriginFree_1410E8670(p); }

// @decomp va=0x1410b4be0 symbol=SQ_DeallocThunk_b4be0 status=cleaned name=SQ_DeallocThunk_b4be0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4be0(void* unused, void* p) { (void)unused; Origin_SSO3_Dtor_a7380(static_cast<u8*>(p)); }

// @decomp va=0x1410b4bf0 symbol=SQ_DeallocThunk_b4bf0 status=cleaned name=SQ_DeallocThunk_b4bf0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4bf0(void* unused, void* p) { (void)unused; Origin_SSO2_Dtor_bbe30(static_cast<u8*>(p)); }

// @decomp va=0x1410b4c20 symbol=SQ_DeallocThunk_b4c20 status=cleaned name=SQ_DeallocThunk_b4c20 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4c20(void* unused, void* p) { (void)unused; Origin_SSO8_Dtor(static_cast<u8*>(p)); }

// @decomp va=0x1410b4c30 symbol=SQ_DeallocThunk_b4c30 status=cleaned name=SQ_DeallocThunk_b4c30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4c30(void* unused, void* p) { (void)unused; Origin_SSO2_Dtor_a7c40(static_cast<u8*>(p)); }

// @decomp va=0x1410b4c60 symbol=SQ_DeallocThunk_b4c60 status=cleaned name=SQ_DeallocThunk_b4c60 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4c60(void* unused, void* p) { (void)unused; Origin_SSO3_Dtor_a7a70(static_cast<u8*>(p)); }

// @decomp va=0x1410b4c70 symbol=SQ_DeallocThunk_b4c70 status=cleaned name=SQ_DeallocThunk_b4c70 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_DeallocThunk_b4c70(void* unused, void* p) { (void)unused; Origin_SSO4_Dtor_bc260(static_cast<u8*>(p)); }

// @decomp va=0x1410a7d30 symbol=OriginEvent_SetVftable status=cleaned name=OriginEvent_SetVftable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void OriginEvent_SetVftable(void** self) { *self = &g_OriginEventVftable_1412A73B0; }

// @decomp va=0x1410ae5e0 symbol=LSXEvent_HasCallback_198 status=cleaned name=LSXEvent::vfunc_7 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXEvent_HasCallback_198(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x198) != nullptr; }

// @decomp va=0x1410ae5f0 symbol=LSXRequest_HasCallback_2B8 status=cleaned name=LSXRequest::vfunc_7_2B8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_2B8(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x2B8) != nullptr; }

// @decomp va=0x1410ae600 symbol=LSXRequest_HasCallback_2A8 status=cleaned name=LSXRequest::vfunc_7_2A8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_2A8(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x2A8) != nullptr; }

// @decomp va=0x1410ae610 symbol=LSXRequest_HasCallback_218 status=cleaned name=LSXRequest::vfunc_7_218 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_218(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x218) != nullptr; }

// @decomp va=0x1410ae620 symbol=LSXRequest_HasCallback_1D8 status=cleaned name=LSXRequest::vfunc_7_1D8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_1D8(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x1D8) != nullptr; }

// @decomp va=0x1410ae630 symbol=LSXRequest_HasCallback_1E0 status=cleaned name=shared_vfunc_10ae630 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_1E0(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x1E0) != nullptr; }

// @decomp va=0x1410ae640 symbol=LSXRequest_HasCallback_1C8 status=cleaned name=LSXRequest::vfunc_7_1C8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_1C8(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x1C8) != nullptr; }

// @decomp va=0x1410b1cd0 symbol=SQ_ThrowDequeTooLong status=cleaned name=SQ_ThrowDequeTooLong subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_ThrowDequeTooLong() { Util_ThrowLengthError_141158A70("deque<T> too long"); }

// ---------------------------------------------------------------------------
// Squirrel VM arithmetic, comparison, stack info, table & LSX request ops
// ---------------------------------------------------------------------------

class ILSXRequestBase
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual bool VFunc5() = 0; // +0x28
    virtual void Slot6() = 0;
    virtual bool VFunc7() = 0; // +0x38
};

class ILSXXmlReader
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool MoveToRoot() = 0;                  // +0x10
    virtual bool MoveToChild(const char* name) = 0; // +0x18
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0;
    virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual bool HasAttr(const char* name) = 0;     // +0x50
    virtual const char* GetNodeName() = 0;          // +0x58
    virtual void Slot12() = 0;
    virtual const char* GetAttrValue() = 0;         // +0x68
    virtual const char* GetNamedAttr(const char* name) = 0; // +0x70
};

struct LSXResponseHeader20
{
    u8 _pad00[0x20];
    SSOString _rootName;   // +0x20
    SSOString _senderVal;  // +0x40
    SSOString _senderAttr; // +0x60
    s32 _id;               // +0x80
};

struct LSXResponseHeader28
{
    u8 _pad00[0x28];
    SSOString _rootName;   // +0x28
    SSOString _senderVal;  // +0x48
    SSOString _senderAttr; // +0x68
    s32 _id;               // +0x88
};

struct SQFuncProtoInfo
{
    u8 _pad00[0x48];
    SQObject _sourcename;  // +0x48
    SQObject _name;        // +0x58
    u8 _pad68[0x30];
    s32 _nlineinfos;       // +0x98
    u32 _pad9C;
    SQLineInfo* _lineinfos;// +0xA0
    u8 _padA8[0x78];
    u8 _instructions[1];   // +0x120
};

struct SQCallInfoFull
{
    u8* _ip;               // +0x00
    u8 _pad08[0x10];
    void* _closurePtr;     // +0x18
    SQObject _closureObj;  // +0x20
    u8 _pad30[0x18];
};

struct SQStackInfos
{
    const char* funcname;  // +0x00
    const char* source;    // +0x08
    s32 line;              // +0x10
    s32 _pad14;
};

struct SQTableNode
{
    SQObject val;          // +0x00
    SQObject key;          // +0x10
    u32 _pad20;
    u16 next;              // +0x24
    u16 _pad26;
};

struct SQTableObj
{
    u8 _pad00[0x48];
    SQTableNode* _nodes;   // +0x48
    u8 _pad50[0x0C];
    s32 _firstIdx;         // +0x5C
};

typedef s32 (__fastcall* FnLSXDispatch)(void* ctx, void* req, void* a3, void* a4, void* a5);

extern "C" {
    extern SQObject g_sqTrueObj_142348B40;
    extern SQObject g_sqFalseObj_142348B30;

    void* Origin_GetLogger(s32 id);
    s32 Origin_LogErrorMsg(s32 id, void* logger, const char* file, s32 line, const char* msg);
    void LSXReq_OnDone1(void* req);
    void LSXReq_OnDone2(void* req);
    void LSXReq_OnDone3(void* req);
    void LSXReq_OnDone4(void* req);
    void LSXReq_OnDone5(void* req);
    void LSXReq_OnDone6(void* req);
    s32 Util_atoi(const char* s);
    bool LSXResp_ParseBody1(ILSXXmlReader* reader, void* self);
    bool LSXResp_ParseBody2(ILSXXmlReader* reader, void* self);
    bool LSXResp_ParseBody3(ILSXXmlReader* reader, void* self);
    bool LSXResp_ParseBody4(ILSXXmlReader* reader, void* self);

    bool Get_1410A1780(SQVMObj* vm, void* obj, void* key, SQObject* dest, bool raw, bool raiseError);
    void IndexError_1410834B0(SQVMObj* vm, void* obj, void* key);
    bool Set_1410A1C90(SQVMObj* vm, void* obj, void* key, SQObject* val, bool raw);
    const char* SQ_IdType2NameS1(s32 type);
    void SQObject_AssignInt(SQObject* dest, s32 val);
    void SQObject_AssignFloat(SQObject* dest, f32 val);
    SQObject* SQValue_Assign(SQObject* dest, const SQObject* src);
    f64 Util_fmod(f64 a, f64 b);
    bool SQVM_ObjCmp_14109AAE0(SQVMObj* vm, void* lhs, void* rhs, s32* res);
    void SQTable_SerializeHeader(SQTableObj* tbl, void* dst, void** cursor, s32 flags);
    void SQObject_Serialize(SQObject* src, SQObject* dst, void** cursor, s32 flags);
}

template <size_t StatusOff, size_t Arg5Off, void (*OnDone)(void*)>
static __forceinline s32 LSXRequest_DispatchImpl(u8* self, const char* errMsg)
{
    if (reinterpret_cast<ILSXRequestBase*>(self)->VFunc7())
    {
        bool ok = reinterpret_cast<ILSXRequestBase*>(self)->VFunc5();
        s32 status = *reinterpret_cast<s32*>(self + StatusOff);
        if (ok)
        {
            if (status == 0)
            {
                *reinterpret_cast<s32*>(self + StatusOff) =
                    (*reinterpret_cast<FnLSXDispatch*>(self + StatusOff + 0xB8))(
                        *reinterpret_cast<void**>(self + StatusOff + 0xB0),
                        self,
                        self + StatusOff + 0xD8,
                        self + StatusOff + 0xD0,
                        self + Arg5Off);
            }
            OnDone(self);
        }
        else
        {
            if (status == 0)
                return status + 1;
            OnDone(self);
        }
    }
    void* logger = Origin_GetLogger(0);
    return Origin_LogErrorMsg(0, logger, "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\originlsxrequest.h", 0xD1, errMsg);
}

// @decomp va=0x14109c430 symbol=SQVM_IncDec status=cleaned name=SQVM::INC subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_IncDec(SQVMObj* vm, SQObject* dest, void* obj, void* key, s32 delta)
{
    if (!Get_1410A1780(vm, obj, key, dest, false, true))
    {
        IndexError_1410834B0(vm, obj, key);
        return false;
    }
    if (dest->_type == 0x05000002u)
    {
        dest->_nInt += delta;
    }
    else if (dest->_type == 0x05000004u)
    {
        dest->_fFloat = static_cast<f32>(delta) + dest->_fFloat;
    }
    else
    {
        SQVM_RaiseError(vm, "Cannot increment or decrement %s", SQ_IdType2NameS1(dest->_type));
        return false;
    }
    Set_1410A1C90(vm, obj, key, dest, true);
    return true;
}

// @decomp va=0x14109ade0 symbol=SQVM_CMP_OP status=cleaned name=SQVM::CMP_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_CMP_OP(SQVMObj* vm, s32 op, void* lhs, void* rhs, SQObject* dest)
{
    s32 res;
    if (SQVM_ObjCmp_14109AAE0(vm, lhs, rhs, &res))
    {
        switch (op)
        {
        case 0:
            SQValue_Assign(dest, (res > 0) ? &g_sqTrueObj_142348B40 : &g_sqFalseObj_142348B30);
            return true;
        case 2:
            SQValue_Assign(dest, (res >= 0) ? &g_sqTrueObj_142348B40 : &g_sqFalseObj_142348B30);
            return true;
        case 3:
            SQValue_Assign(dest, (res < 0) ? &g_sqTrueObj_142348B40 : &g_sqFalseObj_142348B30);
            return true;
        case 4:
            SQValue_Assign(dest, (res <= 0) ? &g_sqTrueObj_142348B40 : &g_sqFalseObj_142348B30);
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Squirrel VM entity extraction, compile error, and local variable allocation
// ---------------------------------------------------------------------------

struct SQSharedStateFull
{
    u8 _pad00[0x4388];
    void (__fastcall* _printFunc)(void* vm, const char* fmt, ...); // +0x4388
    u8 _pad4390[0x21];
    char _contextName[64]; // +0x43B1
};

struct SQVMFullObj
{
    u8 _pad00[0x50];
    s32 _callsstacksize_cur;    // +0x50
    u32 _pad54;
    SQObject* _topObj;          // +0x58
    SQSharedStateFull* _shared; // +0x60
};

struct SQLocalVarInfo40
{
    SQObject _name;    // +0x00
    u64 _start_op;     // +0x10
    u64 _pad18;        // +0x18
    u32 _pos;          // +0x20
    s32 _end_op;       // +0x24
};
static_assert(sizeof(SQLocalVarInfo40) == 0x28, "SQLocalVarInfo40 size");

struct SQFuncStateLocalObj
{
    u8 _pad00[0x4320];
    u32 _localAllocTag;               // +0x4320
    u32 _pad4324;
    SQLocalVarInfo40* _localvarinfos; // +0x4328
    u32 _localSize;                   // +0x4330
    u32 _localCap;                    // +0x4334
    SQVectorU32 _targetstack;         // +0x4338
    u8 _pad4350[0x08];
    u32* _freeLocals;                 // +0x4358
    u32 _freeLocalCount;              // +0x4360
    u32 _pad4364;
    s32 _maxStackSize;                // +0x4368
};

struct SQCompileErrorState
{
    const char* file0;     // +0x00 (0x14d4f08c0)
    const char* source;    // +0x08 (0x14d4f08c8)
    const char* lineStr;   // +0x10 (0x14d4f08d0)
    const char* msg;       // +0x18 (0x14d4f08d8)
    s32 code;              // +0x20 (0x14d4f08e0)
    s32 line;              // +0x24 (0x14d4f08e4)
    const char* extra;     // +0x28 (0x14d4f08e8)
};

extern "C" {
    extern const char* g_sqErrFile0_14D4F08C0;
    extern const char* g_sqErrSource_14D4F08C8;
    extern const char* g_sqErrLineStr_14D4F08D0;
    extern const char* g_sqErrMsg_14D4F08D8;
    extern s32 g_sqErrCode_14D4F08E0;
    extern s32 g_sqErrLine_14D4F08E4;
    extern const char* g_sqErrExtra_14D4F08E8;
    extern u8 g_sqInCompileError_14D4EE8B1;

    void Miles_ResetContextBuffer_14105B780(const char* ctx, bool flag);
    void SQVM_GetErrorLine_14105BB60(const char* source, s32 line, char* outBuf, s32 maxLen);
    ptrdiff_t Format_14047CBE0(char* dst, ptrdiff_t maxLen, const char* fmt, ...);
    void SQVM_ReportCompileError_14105B8B0(SQVMFullObj* vm, const char* ctx, bool flag);
    void SQVM_Destruct(void* self);
    void Util_FreeSized(void* p, size_t size);
}

// @decomp va=0x14105cca0 symbol=SQVM_CompileError status=cleaned name=SQVM_CompileError subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_CompileError(
    SQVMFullObj* vm, const char* desc, const char* source, s32 line, s32 column)
{
    void (__fastcall* printFunc)(void*, const char*, ...) = vm->_shared->_printFunc;
    Miles_ResetContextBuffer_14105B780(vm->_shared->_contextName, true);
    char lineBuf[0x100];
    SQVM_GetErrorLine_14105BB60(source, line, lineBuf, 0xFF);
    if (printFunc)
    {
        printFunc(vm, "%s SCRIPT COMPILE ERROR: %s\n", vm->_shared->_contextName, desc);
        printFunc(vm, " -> %s\n\n", lineBuf);
        printFunc(vm, "%s line [%d] column [%d]\n", source, line, column);
    }
    char msgBuf[0x100];
    Format_14047CBE0(msgBuf, 0xFF, "%s SCRIPT COMPILE ERROR: %s", vm->_shared->_contextName, desc);
    const char* ctx = vm->_shared->_contextName;
    g_sqErrMsg_14D4F08D8 = msgBuf;
    g_sqErrCode_14D4F08E0 = 2;
    g_sqErrFile0_14D4F08C0 = "";
    g_sqErrExtra_14D4F08E8 = "";
    g_sqErrSource_14D4F08C8 = source;
    g_sqErrLineStr_14D4F08D0 = lineBuf;
    g_sqErrLine_14D4F08E4 = line;
    g_sqInCompileError_14D4EE8B1 = 1;
    SQVM_ReportCompileError_14105B8B0(vm, ctx, true);
    g_sqInCompileError_14D4EE8B1 = 0;
}


