// @decomp-flags /fp:precise
// Squirrel VM API functions

#include "tier0/platform.h"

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
