// @decomp-flags /fp:precise
// Squirrel VM error reporting

#include "tier0/platform.h"
#include <stdarg.h>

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
