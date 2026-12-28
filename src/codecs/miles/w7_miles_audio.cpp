// @decomp-flags /fp:precise
// Squirrel VM class/string/userdata helpers

#include "tier0/platform.h"
#include <intrin.h>

struct SQRefObjA
{
    void** _vft;
    u32 _refCount;
    u32 _pad0C;
    void Release()
    {
        _refCount += -1;
        if (!_refCount)
        {
            reinterpret_cast<void (*)(SQRefObjA*)>(_vft[1])(this);
        }
    }
};

struct SQStringA
{
    u8 _pad00[0x28];
    void* _shared;  // +0x28
    s32 _len;       // +0x30
    u8 _pad34[0x0C];
    char _val[1];   // +0x40
};

struct SQObjectA
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        f32 _fFloat;
        SQRefObjA* _pRef;
        SQStringA* _pStr;
        u64 _u64;
    };
};

struct SQSharedStateA
{
    u8 _pad0000[0x4048];
    void* _strTable;    // +0x4048
    u8 _pad4050[0x3E0];
    s32 _nContext;      // +0x4430
    u8 _pad4434[0x0C];
    char* _scratch;     // +0x4440
    s32 _scratchSize;   // +0x4448
};

struct SQVMA
{
    u8 _pad00[0x58];
    SQObjectA* _stackBase;   // +0x58
    SQSharedStateA* _shared; // +0x60
    u8 _pad68[0x10];
    u32 _top;                // +0x78
    u32 _pad7C;
    u64 _f80;
    SQObjectA* _stack;       // +0x88
};

struct IMemAllocA
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p); // +0x28
};

extern IMemAllocA* g_pMemAllocA;
extern IMemAllocA* CreateGlobalMemAllocA();
extern u64 g_nSQTotalMemA;
extern u64 g_nSQContextMemA[];

struct SQClassObj
{
    virtual void Destruct(s32 flags); // +0x00
    u8 _pad08[0x10];
    s32 _nContext;                    // +0x18
    u8 _pad1C[0x1C];
    SQSharedStateA* _shared;          // +0x38
    u8 _pad40[0x68];
    void* _hookData;                  // +0xA8
    u32 _nameType;                    // +0xB0
    u32 _padB4;
    SQStringA* _name;                 // +0xB8
    void (*_hook)(void*, s32, s32);   // +0xC0
};

struct SQUserDataObj
{
    u8 _pad00[0x40];
    SQRefObjA* _delegate; // +0x40
};

extern char* SQ_Realloc(char* p, s32 oldSize, s32 newSize, s32 ctx);
extern const char* IdType2NameA(u32 type);
extern s32 sq_sprintf(char* dst, const char* fmt, ...);
extern s32 sq_throwerror(SQVMA* v, const char* err);
extern s32 sq_snprintf_a(char* dst, s64 size, const char* fmt, ...);
extern SQStringA* SQString_Create(void* strTable, const char* s, s32 len);
extern s32 sq_isspace(s32 c);
extern void sq_pushstring_a(SQVMA* v, const char* s, s32 len);

// @decomp va=0x141060f30 symbol=SQUserData_vfunc3_w7 status=matched name=SQUserData::vfunc_3 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQUserData_vfunc3_w7(SQUserDataObj* self)
{
    if (!self)
        return;
    SQRefObjA* d = self->_delegate;
    if (d)
    {
        d->_refCount += -1;
        if (d->_refCount == 0)
        {
            SQRefObjA* p = self->_delegate;
            reinterpret_cast<void (*)(SQRefObjA*)>(p->_vft[1])(p);
        }
        self->_delegate = nullptr;
    }
    self->_delegate = nullptr;
}

// @decomp va=0x1410615d0 symbol=sq_aux_invalidtype_w7 status=matched name=sq_aux_invalidtype subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_aux_invalidtype_w7(SQVMA* v, u32 type)
{
    SQSharedStateA* ss = v->_shared;
    if (ss->_scratchSize < 100)
    {
        ss->_scratch = SQ_Realloc(ss->_scratch, ss->_scratchSize, 150, ss->_nContext);
        ss->_scratchSize = 150;
    }
    sq_sprintf(ss->_scratch, "unexpected type %s", IdType2NameA(type));
    const char* err = v->_shared->_scratch;
    return sq_throwerror(v, err);
}

// @decomp va=0x141062aa0 symbol=sq_hashstr_w7 status=matched name=sq_hashstr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u64 sq_hashstr_w7(const char* s, u64 h)
{
    char c;
    while ((c = *s++) != '\0')
    {
        h = (h + c) * 0x401;
        h ^= (h >> 6);
    }
    return h;
}

// @decomp va=0x141067740 symbol=SQClass_Release_w7 status=matched name=SQClass::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQClass_Release_w7(SQClassObj* self)
{
    if (self->_hook)
        self->_hook(self->_hookData, 0, self->_nContext);
    self->Destruct(0);
    SQSharedStateA* ss = self->_shared;
    g_nSQTotalMemA -= 0xD0;
    g_nSQContextMemA[ss->_nContext] -= 0xD0;
    if (!g_pMemAllocA)
        g_pMemAllocA = CreateGlobalMemAllocA();
    g_pMemAllocA->Free(self);
}

// @decomp va=0x1410677c0 symbol=SQClass_Describe_w7 status=matched name=SQClass::Describe subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQClass_Describe_w7(SQClassObj* self, char* buf, s32 len)
{
    const char* name = self->_name->_val;
    if (self->_nameType == 0x01000001)
        return sq_snprintf_a(buf, len, "/*unnamed class*/", name);
    return sq_snprintf_a(buf, len, "/*class*/ %s", name);
}

// @decomp va=0x141068b20 symbol=SQFuncProtoUnimpl_Release_w7 status=matched name=SQFunctionProtoUnimplemented::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQFuncProtoUnimpl_Release_w7(SQClassObj* self)
{
    self->Destruct(0);
    s64 ctx = self->_nContext;
    g_nSQTotalMemA -= 0x98;
    g_nSQContextMemA[ctx] -= 0x98;
    if (!g_pMemAllocA)
        g_pMemAllocA = CreateGlobalMemAllocA();
    g_pMemAllocA->Free(self);
}

// @decomp va=0x141063a40 symbol=sq_gettypeptr_w7 status=matched name=sq_gettypeptr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* sq_gettypeptr_w7(SQVMA* v, s32 idx)
{
    SQObjectA* o;
    if (idx >= 0)
        o = &v->_stackBase[idx - 1];
    else
        o = &v->_stack[v->_top + idx];
    if (o->_type == 0x40000)
        return &o->_pad04;
    return nullptr;
}

// @decomp va=0x141062510 symbol=sq_setnativeclosuredevonly_w7 status=matched name=sq_setnativeclosuredevonly subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_setnativeclosuredevonly_w7(SQVMA* v, s32 idx, const char* name)
{
    u32 slot = v->_top - 1;
    u64 addr;
    _addcarry_u64(0, static_cast<u64>(slot) * sizeof(SQObjectA), reinterpret_cast<u64>(v->_stack), &addr);
    SQObjectA o = *reinterpret_cast<SQObjectA*>(addr);
    if (o._type == 0x08000200)
    {
        SQSharedStateA* ss = v->_shared;
        SQStringA* s = SQString_Create(ss->_strTable, name, -1);
        SQObjectA tmp;
        tmp._type = 0x08000010;
        tmp._pad04 = 0;
        tmp._pStr = s;
        s->_shared = ss;
        SQRefObjA* ref = reinterpret_cast<SQRefObjA*>(s);
        SQObjectA* dst = reinterpret_cast<SQObjectA*>(reinterpret_cast<u8*>(o._pRef) + 0x80);
        ref->_refCount += 2;
        if (dst->_type & 0x08000000)
        {
            SQRefObjA* oldRef = dst->_pRef;
            *dst = tmp;
            oldRef->Release();
        }
        else
        {
            *dst = tmp;
        }
        ref->_refCount += -1;
        if (ref->_refCount == 0)
            reinterpret_cast<void (*)(SQRefObjA*)>(ref->_vft[1])(ref);
        return 0;
    }
    return sq_throwerror(v, "the object is not a nativeclosure");
}
