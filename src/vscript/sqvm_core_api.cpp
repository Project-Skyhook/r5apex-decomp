// @decomp-flags /fp:precise
// Squirrel VM core stack, compilation, constant registration, and error reporting API.

#include "vscript/script_constant.h"
#include "tier0/platform.h"
#include <stdarg.h>

// Squirrel VM stack pop, cache rollback, and hash insert helpers


struct SQRefObjV
{
    void** _vft;
    u32 _refCount;
    u32 _pad0C;
};

struct SQObjV
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        SQRefObjV* _pRef;
        u64 _u64;
    };
};

struct SQVM_V
{
    u8 _pad00[0x78];
    u32 _top;           // +0x78
    u32 _pad7C;
    u64 _f80;
    SQObjV* _stack;     // +0x88
    u8 _pad90[0x10];
    SQObjV* _stackVals; // +0xA0
    u32 _stackTop;      // +0xA8
};

struct SQSharedCacheV
{
    u8 _pad0000[0x4268];
    u8* _cacheCur; // +0x4268
};

struct SQCompilerCacheV
{
    u8 _pad0000[0x4510];
    SQSharedCacheV* _shared; // +0x4510
    u8 _pad4518[0x18];
    u8* _mark;               // +0x4530
};

struct SQCacheEntryV
{
    u64 _f00;
    s32 _count;  // +0x08
    u32 _pad0C;
    u64 _f10;
    SQObjV _obj; // +0x18
};

struct SQHashSlotV
{
    u64 _key;
    u64 _val;
};

extern SQHashSlotV g_hashTableA[0x2000];
extern SQHashSlotV g_hashTableB[0x2000];
extern u32 g_hashCountA;

// @decomp va=0x14109c7f0 symbol=SQVM_PopCallArgs status=cleaned name=SQVM::PopCallArgs subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_PopCallArgs(SQVM_V* v, const s16* pCount)
{
    for (s32 i = 0; i < *pCount; ++i)
    {
        u32 idx = --v->_stackTop;
        SQObjV* o = &v->_stackVals[idx];
        if (o->_type & 0x08000000)
        {
            SQRefObjV* p = o->_pRef;
            p->_refCount += -1;
            if (!p->_refCount)
            {
                reinterpret_cast<void (*)(SQRefObjV*)>(o->_pRef->_vft[1])(o->_pRef);
            }
        }
    }
}

// @decomp va=0x141098d60 symbol=SQVM_PopToTop status=cleaned name=SQVM::PopToTop subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_PopToTop(SQVM_V* v, s32 targetTop)
{
    for (s32 i = targetTop; i >= static_cast<s32>(v->_top); )
    {
        SQObjV* o = &v->_stack[i];
        --i;
        if (o->_type & 0x08000000)
        {
            SQRefObjV* p = o->_pRef;
            p->_refCount += -1;
            if (!p->_refCount)
            {
                reinterpret_cast<void (*)(SQRefObjV*)>(o->_pRef->_vft[1])(o->_pRef);
            }
        }
        o->_type = 0x01000001;
        o->_pad04 = 0;
        o->_u64 = 0;
    }
}

// @decomp va=0x141087550 symbol=SQCompiler_RollbackCache status=cleaned name=SQCompiler::RollbackCache subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_RollbackCache(SQCompilerCacheV* self)
{
    u8* cur = self->_mark;
    SQSharedCacheV* ss = self->_shared;
    while (cur < ss->_cacheCur)
    {
        SQCacheEntryV* e = reinterpret_cast<SQCacheEntryV*>(cur);
        u32 stride = (static_cast<u32>(e->_count) * 8 + 0x37) & ~7u;
        cur += static_cast<s32>(stride);
        if (e->_obj._type & 0x08000000)
        {
            SQRefObjV* p = e->_obj._pRef;
            p->_refCount += -1;
            if (!p->_refCount)
            {
                reinterpret_cast<void (*)(SQRefObjV*)>(e->_obj._pRef->_vft[1])(e->_obj._pRef);
            }
        }
        ss = self->_shared;
    }
    ss->_cacheCur = self->_mark;
    self->_mark = nullptr;
}

// @decomp va=0x1410987f0 symbol=SQ_InsertHashPair status=cleaned name=SQ_InsertHashPair subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_InsertHashPair(u64 key, u64 val)
{
    for (s32 i = 0; i < 0x2000; ++i)
    {
        u32 slot = (static_cast<u32>(key) + i) & 0x1FFF;
        if (g_hashTableA[slot]._key == 0)
        {
            g_hashTableA[slot]._key = key;
            g_hashTableA[slot]._val = val;
            ++g_hashCountA;
            break;
        }
        if (g_hashTableA[slot]._key == key)
            break;
    }
    for (s32 i = 0; i < 0x2000; ++i)
    {
        u32 slot = (static_cast<u32>(val >> 4) + i) & 0x1FFF;
        if (g_hashTableB[slot]._val == 0)
        {
            g_hashTableB[slot]._key = key;
            g_hashTableB[slot]._val = val;
            break;
        }
        if (g_hashTableB[slot]._val == val)
            break;
    }
}

// ---------------------------------------------------------------------------

// Squirrel VM release helper


struct IMemAllocSq
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p); // +0x28
};

extern IMemAllocSq* g_pMemAlloc;
extern IMemAllocSq* CreateGlobalMemAlloc();
extern u64 g_nSQTotalMem;
extern u64 g_nSQContextMem[];

struct SQRefCountedBase
{
    virtual void Destruct(s32 flags); // +0x00
    s32 _refCount;                    // +0x08
    u32 _pad0C;
    u64 _f10;
    s32 _nContext;                    // +0x18
};

// @decomp va=0x14108dce0 symbol=SQVM_Release status=cleaned name=SQVM::Release subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_Release(SQRefCountedBase* self)
{
    self->Destruct(0);
    s64 ctx = self->_nContext;
    g_nSQTotalMem -= 0x160;
    g_nSQContextMem[ctx] -= 0x160;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(self);
}

// ---------------------------------------------------------------------------

// Squirrel VM API functions


namespace SquirrelApiImpl
{
    struct SQRefCounted
    {
        virtual void V00();
        virtual void Release(); // +0x08
        u32 _uiRef;             // +0x08
    };

    struct SQObject
    {
        u32 _type;
        u32 _pad;
        union
        {
            SQRefCounted* pRef;
            s32 nInteger;
            f32 flFloat;
            u64 raw;
        };

        FORCEINLINE SQObject() : _type(0x01000001u), _pad(0), raw(0) {}
    };

    FORCEINLINE void ReleaseObj(SQObject& obj)
    {
        if (obj._type & 0x08000000u)
        {
            if (--obj.pRef->_uiRef == 0)
                obj.pRef->Release();
        }
    }

    FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
    {
        if (src._type & 0x08000000u)
            ++src.pRef->_uiRef;
        if (dst._type & 0x08000000u)
        {
            SQRefCounted* p = dst.pRef;
            dst = src;
            if (--p->_uiRef == 0)
                p->Release();
        }
        else
        {
            dst = src;
        }
    }

    struct SQSharedState
    {
        u8 pad[0x40E8];
        SQObject _consts; // +0x40E8
        u8 pad2[0x140];
        void* _compiler;  // +0x4238
        u8 pad3[0x1F0];
        s32 _compilerErr; // +0x4430
    };

    struct SQVM
    {
        u8 pad[0x58];
        SQObject* _stackbase_ptr; // +0x58
        SQSharedState* _shared;   // +0x60
        u8 pad2[0x10];
        u32 _top;                 // +0x78
        u32 pad3;
        u64 pad4;
        SQObject* _stack;         // +0x88

        FORCEINLINE void Push(const SQObject& o)
        {
            u32 t = _top;
            _top = t + 1;
            AssignObj(_stack[t], o);
        }

        FORCEINLINE void Pop()
        {
            u32 top = _top - 1;
            _top = top;
            SQObject& o = _stack[top];
            if (o._type & 0x08000000u)
            {
                o._type = 0x01000001u;
                o._pad = 0;
                SQRefCounted* p = o.pRef;
                o.raw = 0;
                if (--p->_uiRef == 0)
                    p->Release();
            }
            else
            {
                o._type = 0x01000001u;
                o._pad = 0;
                o.raw = 0;
            }
        }
    };

    void SQVM_AllocCompileBuffer(SQVM* v, const char* buf, u64 size, u8 b);
    void SQVM_FreeCompileBuffer(SQVM* v);
    void SQCompiler_Init(void* compiler, SQVM* v, const char* buf, u64 size);
    bool SQCompiler_Compile(void* compiler, bool b, SQObject* o, s32 err, SQVM* v, s32 raise);
    SQRefCounted* SQClosure_Create(SQSharedState* ss, SQObject* funcproto);
    void sq_pushstring(SQVM* v, const char* s, s32 len);
    void sq_newslot(SQVM* v, s32 idx);

    // @decomp va=0x1410618a0 symbol=sq_compilebuffer status=cleaned name=sq_compilebuffer subsys=squirrel_vm
    extern "C" DECOMP_NOINLINE s32 sq_compilebuffer(SQVM* v, const char* s, u64 size, s32 raiseError, u8 b)
    {
        SQVM_AllocCompileBuffer(v, s, size, b);
        SQObject o;
        void* compiler = v->_shared->_compiler;
        SQCompiler_Init(compiler, v, s, size);
        bool ok = SQCompiler_Compile(compiler, true, &o, v->_shared->_compilerErr, v, raiseError);
        SQVM_FreeCompileBuffer(v);
        s32 ret = 0;
        if (ok)
        {
            if (o._type == 0x08002000u)
            {
                SQObject cl;
                cl._type = 0x08000100u;
                cl._pad = 0;
                cl.pRef = SQClosure_Create(v->_shared, &o);
                ++cl.pRef->_uiRef;
                v->Push(cl);
                ReleaseObj(cl);
            }
            else
            {
                v->Push(o);
            }
        }
        else
        {
            ret = -1;
        }
        ReleaseObj(o);
        return ret;
    }

    struct CSquirrelVM
    {
        u8 pad[8];
        SQVM* m_v;
    };

    // @decomp va=0x1410572a0 symbol=CSquirrelVM_RegisterConstant status=cleaned name=CSquirrelVM::RegisterConstant subsys=squirrel_vm
    extern "C" DECOMP_NOINLINE void CSquirrelVM_RegisterConstant(CSquirrelVM* self, const char* name, s32 val)
    {
        SQVM* v = self->m_v;
        v->Push(v->_shared->_consts);
        sq_pushstring(self->m_v, name, -1);
        SQObject iv;
        iv._type = 0x05000002u;
        iv._pad = 0;
        iv.nInteger = val;
        self->m_v->Push(iv);
        sq_newslot(self->m_v, -3);
        self->m_v->Pop();
    }
}

// ---------------------------------------------------------------------------

// Squirrel VM error reporting


namespace SquirrelCoreImpl
{
    struct SQRefCounted
    {
        virtual void V00();
        virtual void Release(); // +0x08
        u32 _uiRef;             // +0x08
    };

    struct SQObject
    {
        u32 _type;
        u32 _pad;
        union
        {
            SQRefCounted* pRef;
            void* pRaw;
            u64 raw;
        };

        FORCEINLINE SQObject() : _type(0x01000001u), _pad(0), raw(0) {}
    };

    FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
    {
        if (src._type & 0x08000000u)
            ++src.pRef->_uiRef;
        if (dst._type & 0x08000000u)
        {
            SQRefCounted* p = dst.pRef;
            dst = src;
            if (--p->_uiRef == 0)
                p->Release();
        }
        else
        {
            dst = src;
        }
    }

    FORCEINLINE void ReleaseObj(SQObject& obj)
    {
        if (obj._type & 0x08000000u)
        {
            if (--obj.pRef->_uiRef == 0)
                obj.pRef->Release();
        }
    }

    struct SQString : public SQRefCounted
    {
        u8 pad[0x18];
        void* _shared;  // +0x28
        u8 pad2[0x10];
        char _val[1];   // +0x40
    };

    struct SQSharedState
    {
        u8 pad[0x4048];
        void* _stringtable;      // +0x4048
        u8 pad2[0x3E0];
        s32 _nContext;           // +0x4430
        u8 pad4[0x0C];
        char* _scratchpad;       // +0x4440
        s32 _scratchpadsize;     // +0x4448
    };

    struct SQVM
    {
        u8 pad[0x60];
        SQSharedState* _shared;  // +0x60
        u8 pad68[0x88];
        SQObject _lasterror;     // +0xF0
    };

    s32 V_vsnprintf_ret(char* buf, s32 cap, bool term, const char* fmt, va_list ap);
    void* SQRealloc(void* p, u32 oldSz, u32 newSz, s32 ctx);
    SQString* SQString_Create(void* strTable, const char* s, s32 len);

    // @decomp va=0x1410833a0 symbol=SQVM_RaiseError status=cleaned name=SQVM::RaiseError subsys=squirrel_vm
    extern "C" DECOMP_NOINLINE void SQVM_RaiseError(SQVM* v, const char* fmt, ...)
    {
        SQSharedState* ss = v->_shared;
        if (ss->_scratchpadsize < 0x1000)
        {
            ss->_scratchpad = static_cast<char*>(SQRealloc(ss->_scratchpad, ss->_scratchpadsize, 0x1800, ss->_nContext));
            ss->_scratchpadsize = 0x1800;
        }
        va_list vl;
        va_start(vl, fmt);
        char* sbuf = ss->_scratchpad;
        V_vsnprintf_ret(sbuf, 0x1000, true, fmt, vl);
        sbuf[0xFFF] = '\0';
        va_end(vl);

        SQSharedState* ss2 = v->_shared;
        SQString* str = SQString_Create(ss2->_stringtable, sbuf, -1);
        str->_shared = ss2;
        SQObject o;
        o._type = 0x08000010u;
        o._pad = 0;
        o.pRef = str;
        ++o.pRef->_uiRef;
        AssignObj(v->_lasterror, o);
        ReleaseObj(o);
    }
}