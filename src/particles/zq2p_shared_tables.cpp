#include "tier0/platform.h"

namespace SQSharedTables
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQTable : RefCounted {};
struct SQSharedState
{
    byte reserved[0x4430];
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

// @decomp va=0x140b2fbf0 symbol=SQSharedState_InitExtra_140B2FBF0 status=cleaned name=SQSharedState_InitExtra subsys=particles
extern "C" DECOMP_NOINLINE void SQSharedState_InitExtra_140B2FBF0(SQSharedState* self, SQObjectPtr* extra)
{
    extra[0] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[1] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[2] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[3] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[4] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[5] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[6] = SQTable_AllocB1d3(self, 0, self->m_context);
}
}
