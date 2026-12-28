// @decomp-flags /fp:precise
// Squirrel VM stack pop, cache rollback, and hash insert helpers

#include "tier0/platform.h"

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

// @decomp va=0x14109c7f0 symbol=SQVM_PopCallArgs_w7 status=matched name=SQVM_PopCallArgs subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_PopCallArgs_w7(SQVM_V* v, const s16* pCount)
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

// @decomp va=0x141098d60 symbol=SQVM_PopToTop_w7b status=matched name=SQVM_PopToTop subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_PopToTop_w7b(SQVM_V* v, s32 targetTop)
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

// @decomp va=0x141087550 symbol=SQCompiler_RollbackCache_w7 status=matched name=SQCompiler::RollbackCache subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_RollbackCache_w7(SQCompilerCacheV* self)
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

// @decomp va=0x1410987f0 symbol=SQ_InsertHashPair_w7 status=matched name=SQ_InsertHashPair subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_InsertHashPair_w7(u64 key, u64 val)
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
