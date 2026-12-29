// @decomp-ltcg
// Source Engine Squirrel VM: struct finalizer and array append helpers.
#include "tier0/platform.h"

namespace
{
struct SQRefObj
{
    void** vtbl;
    u32    refCount;
    void*  weakRef;
};

struct SQObject
{
    u32 type;
    u32 pad04;
    union
    {
        SQRefObj* ref;
        u64       raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQArray
{
    void**    vtbl;       // +0x00
    u32       refCount;   // +0x08
    u32       pad0c;      // +0x0c
    u8*       weakRef;    // +0x10
    u8        pad18[0x10];
    SQArray*  next;       // +0x28
    SQArray*  prev;       // +0x30
    u8*       owner;      // +0x38
    s32       context;    // +0x40
    u32       pad44;      // +0x44
    SQObject* vals;       // +0x48
    u32       size;       // +0x50
    u32       allocated;  // +0x54
};
static_assert(offsetof(SQArray, vals) == 0x48, "SQArray::vals");
static_assert(sizeof(SQArray) == 0x58, "SQArray size");
} // namespace

extern "C" {
extern SQObject g_globalObj_142348b20;
void* __fastcall SQVecRealloc_14108d990(void* ptr, u32 oldBytes, u32 newBytes, s32 context);
void* __fastcall SQTableInsert_140b34650(void* tbl, SQObject* key, u8* outPair, u8* hint, bool flag);
void __fastcall SQPop_1410617d0(void* vm);
void __fastcall ElemDtor_140b0c2f0(void* elem);
void __fastcall OperatorDelete_14117fcf0(void* ptr, size_t size);
}

static FORCEINLINE void SQReleaseRef_sq(SQRefObj* r)
{
    if (--r->refCount == 0)
    {
        typedef void (__fastcall* ReleaseFn)(SQRefObj*);
        reinterpret_cast<ReleaseFn>(r->vtbl[1])(r);
    }
}

static FORCEINLINE void SQObjRelease_sq(SQObject* o)
{
    if (o->type & 0x08000000u)
        SQReleaseRef_sq(o->ref);
}

static FORCEINLINE void SQObjAssign_sq(SQObject* dst, const SQObject* src)
{
    if (src->type & 0x08000000u)
        ++src->ref->refCount;
    if (dst->type & 0x08000000u)
    {
        SQRefObj* old = dst->ref;
        *dst = *src;
        SQReleaseRef_sq(old);
    }
    else
    {
        *dst = *src;
    }
}

static FORCEINLINE void SQObjNull_sq(SQObject* o)
{
    u32 isRef = o->type & 0x08000000u;
    o->type = 0x1000001u;
    o->pad04 = 0;
    if (isRef)
    {
        SQRefObj* r = o->ref;
        o->raw = 0;
        SQReleaseRef_sq(r);
    }
    else
    {
        o->raw = 0;
    }
}

// @decomp va=0x140b36650 symbol=SQStructDef_Finalize status=cleaned name=SQStructDef::Finalize subsys=particles
extern "C" DECOMP_NOINLINE void SQStructDef_Finalize(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x60) = 0;
    SQObjNull_sq(reinterpret_cast<SQObject*>(self + 0x68));
}

// @decomp va=0x140b2b920 symbol=SQArray_Append_140B2B920 status=cleaned name=sub_140b2b920 subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Append_140B2B920(SQArray* arr, const SQObject* val)
{
    SQObject copy = *val;
    if (copy.type & 0x08000000u)
        ++copy.ref->refCount;
    if (arr->allocated <= arr->size)
    {
        u32 newAlloc = (arr->size * 2) ? (arr->size * 2) : 4;
        arr->vals = static_cast<SQObject*>(SQVecRealloc_14108d990(arr->vals, arr->allocated * 16u, newAlloc * 16u, arr->context));
        arr->allocated = newAlloc;
    }
    SQObject* dst = &arr->vals[arr->size++];
    *dst = copy;
    if (dst->type & 0x08000000u)
        ++dst->ref->refCount;
    SQObjRelease_sq(&copy);
}

// @decomp va=0x140b25360 symbol=SQPopSaveState_140B25360 status=cleaned name=sub_140b25360 subsys=particles
extern "C" DECOMP_NOINLINE void SQPopSaveState_140B25360(u8* ctx, u8* vm, SQObject* out)
{
    *out = *reinterpret_cast<SQObject*>(vm + 0x100);
    if (out->type & 0x08000000u)
    {
        u8* tbl = *reinterpret_cast<u8**>(vm + 0x60) + 0x4050;
        u8 pair[8];
        u8 hint[8];
        u8* entry = static_cast<u8*>(SQTableInsert_140b34650(tbl, out, hint, pair, true));
        ++*reinterpret_cast<u32*>(entry + 0x10);
    }
    u32 top = (*reinterpret_cast<u32*>(vm + 0x78))++;
    SQObjAssign_sq(*reinterpret_cast<SQObject**>(vm + 0x88) + top, &g_globalObj_142348b20);
    SQPop_1410617d0(vm);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(*reinterpret_cast<u8**>(ctx + 0xa10) + 0x68)) = 0;
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(*reinterpret_cast<u8**>(ctx + 0xa10) + 0x70)) = 0;
}

// @decomp va=0x140b12a70 symbol=PathSegArray_VecDtor_140B12A70 status=cleaned name=sub_140b12a70 subsys=particles
extern "C" DECOMP_NOINLINE void* PathSegArray_VecDtor_140B12A70(u8* self)
{
    u64* hdr = reinterpret_cast<u64*>(self - 8);
    u64 count = *hdr;
    u8* cur = self + count * 0x70;
    while (count != 0)
    {
        --count;
        cur -= 0x70;
        ElemDtor_140b0c2f0(cur + 0x50);
    }
    OperatorDelete_14117fcf0(hdr, (*hdr) * 0x70 + 8);
    return hdr;
}
