#include <intrin.h>
#include "tier0/platform.h"

namespace SQDefaultValues
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQTable : RefCounted {};
struct SQArray : RefCounted {};
struct SQString : RefCounted
{
    byte reserved[0x10];
    void* state;
};
struct SQSharedState
{
    byte reserved[0x4048];
    void* strings;
    byte gap[0x4430 - 0x4050];
    int m_context;
};

extern "C" SQTable* SQTable_AllocB1d3(SQSharedState*, int, int);

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr(SQTable* t) : SQObject{0xa000020, 0, t}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQArray* a) : SQObject{0x8000040, 0, a}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

extern "C" SQArray* NewArray_140B1D460(SQSharedState*, int);
extern "C" SQString* InternScriptString_140B34C60(void*, const char*, int);
extern "C" void SQObjectPtr_AssignInt_140b1d230(SQObjectPtr*, int);
extern "C" void ClearValue_140B2B8A0(SQObjectPtr*);

static FORCEINLINE SQString* EmptyString(SQSharedState* state)
{
    auto* value = InternScriptString_140B34C60(state->strings, "", 0);
    value->state = state;
    return value;
}

// @decomp va=0x140b2d7e0 symbol=InitializeScriptValue_140B2D7E0 status=cleaned name=InitializeScriptValue subsys=particles
extern "C" DECOMP_NOINLINE void InitializeScriptValue_140B2D7E0(SQSharedState* state, SQObjectPtr* dst, const int* type)
{
    switch (*type)
    {
    case 0:
    {
        u32 oldType = dst->_type;
        dst->_type = 0x1000001;
        dst->_pad = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(oldType & 0x8000000)))
        {
            RefCounted* old = dst->_unVal;
            dst->_unVal = nullptr;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            dst->_unVal = nullptr;
        break;
    }
    case 0x4000000:
        SQObjectPtr_AssignInt_140b1d230(dst, 0);
        break;
    case 0x8000010:
        *dst = EmptyString(state);
        break;
    case 0x8000040:
        *dst = NewArray_140B1D460(state, 0);
        break;
    case 0x8000400:
        *dst = EmptyString(state);
        dst->_type = 0x8000400;
        break;
    case 0x8200000:
        break;
    case 0xa000020:
        *dst = SQTable_AllocB1d3(state, 0, state->m_context);
        break;
    default:
        ClearValue_140B2B8A0(dst);
        if (!(*type & 0x8000000))
        {
            dst->_type = *type;
            dst->_pad = 0;
            dst->_unVal = nullptr;
        }
    }
}
}
