// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine client entities: destructors, CUtlVector removal, heap sift, and SQVM float helpers (200-399 B).
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem64
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec64
{
    UtlMem64 m_Memory; // +0x00
    s32      m_Size;   // +0x18

    FORCEINLINE void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

// --- Obj90A_Dtor_14090A190 ---
struct Vec90A
{
    void* m_pMem;            // +0x00
    u64 m_q08;               // +0x08
    s64 m_nAlloc10;          // +0x10
};

struct Obj90A
{
    void* vtbl;              // +0x00
    u8 pad_08[0x10];
    Vec90A m_vec18;          // +0x18
    u8 pad_30[0x18];
    Vec90A m_vec48;          // +0x48
};

// --- CHudMessage_vfunc0_140725B40 ---
struct HudMsg
{
    void*    vtbl0;          // +0x00
    u8       pad_08[0x48];
    void*    vtbl1;          // +0x50
    u8       pad_58[0x270];
    void*    vtbl2;          // +0x2C8
    u8       pad_2D0[0x210];
    UtlVec64 m_Vec;          // +0x4E0
};

// --- DestroyObj_14072B7E0 ---
struct Obj72B
{
    void*    vtbl;           // +0x00
    u64      m_hdr08;        // +0x08
    UtlMem64 m_Mem10;        // +0x10
    u8       pad_28[0x10];
    u64      m_hdr38;        // +0x38
    UtlMem64 m_Mem40;        // +0x40
    u8       pad_58[0x10];
    u64      m_hdr68;        // +0x68
    UtlMem64 m_Mem70;        // +0x70
};

// --- SQVM helpers ---
struct SQObject10
{
    u32 _type;
    u32 _flags;
    union
    {
        s32   _nInteger;
        float _flFloat;
        u64   _u64;
        void* _pPtr;
    };
};

struct SQRefCounted10
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedState10
{
    u8    pad0[0x4428];
    void* _lasterror;        // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;         // +0x4438
};

struct SQVM10
{
    u8               pad0[0x58];
    SQObject10*      _stackbase;   // +0x58
    SQSharedState10* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0x0c];
    SQObject10*      _stack;       // +0x88
};

struct EntityHealth
{
    u8 pad_00[0x3E0];
    s32 m_health3E0;         // +0x3E0
    u8 pad_3E4[0x12C];
    s32 m_maxHealth510;      // +0x510
};

// --- UtlVec40_Remove_14090D200 ---
namespace VecRemove90D
{
struct Ref90D
{
    u8 pad_00[0x7A0];
    u8 m_flags7A0;
    u8 m_flags7A1;
    u8 pad_7A2[0x142];
    s32 m_ref8E4;
};
extern "C" bool Check_140B18CA0(Ref90D*);

struct Storage
{
    void* data;
    s64 capacity;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            GetMemAlloc()->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Item40
{
    Storage mem;
    s32 size;
    u32 pad_1C;
    Ref90D* ref;
};

struct List40
{
    Item40* items;
    s64 capacity;
    s64 grow;
    s32 count;
};
}

extern "C"
{
    void sub_14090d340(Vec90A* vec);
    extern void* vtbl_1413db128;
    extern void* vtbl_1413ea028;
    void sub_14083b410(Obj90A* self);

    void FreeSized_1B3280(void* pThis, size_t sz);
    void PanelDtor_4C3050(void* pPanel);
    void HudBaseDtor_6F0B70(void* pThis);
    extern void* g_Vt_725_0[];
    extern void* g_Vt_725_1[];
    extern void* g_Vt_725_2[];
    extern void* g_pHudMsg_725;

    void sub_1407b4820(void* p);
    void sub_1407b49e0(void* p);
    void sub_1407b4340(void* p);
    void sub_1407b4500(void* p);
    void sub_1407b4110(void* p);
    void sub_1407b42d0(void* p);
    extern void* g_Vt_72B_0[];
    extern void* g_Vt_72B_1[];

    float sub_14042fe50(float a, float b, float c);
    float fmodf_141201d94(float x, float y);
    extern float g_360_1415bc144;
    extern float g_180_1415bc0c4;
    extern float g_Neg360_1415bc658;
    extern float g_Neg180_1415bc644;
    extern float g_One_1415bb7f4;
    float sub_1408cc1a0(float a, float b, float c);

    extern u8 g_EntTag_141f30cf0[];
    EntityHealth* sub_141056980(SQVM10* vm, SQObject10* obj, void* tag);
    void sub_1408ddb70(const char* fmt, ...);
    void sq_throwerror_141055b50(void* err, SQVM10* vm);
}

static FORCEINLINE void FreeVec90A(Vec90A* v)
{
    sub_14090d340(v);
    if (v->m_nAlloc10 >= 0)
    {
        if (v->m_pMem)
        {
            GetMemAlloc()->Free(v->m_pMem);
            v->m_pMem = nullptr;
        }
        v->m_q08 = 0;
    }
}

static FORCEINLINE float sq_getfloat10(const SQObject10& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static FORCEINLINE void sq_pushobj10(SQVM10* vm, const SQObject10& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObject10* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCounted10* ref = static_cast<SQRefCounted10*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void(*)(SQRefCounted10*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

static FORCEINLINE s32 sq_ret10(SQVM10* vm, s32 ret)
{
    SQSharedState10* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_141055b50(ss->_lasterror, vm);
    return -1;
}

} // namespace

// @decomp va=0x14090a190 symbol=Obj90A_Dtor_14090A190 status=cleaned name=sub_14090A190 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj90A_Dtor_14090A190(Obj90A* self)
{
    FreeVec90A(&self->m_vec48);
    FreeVec90A(&self->m_vec18);
    self->vtbl = &vtbl_1413db128;
    sub_14083b410(self);
    self->vtbl = &vtbl_1413ea028;
    sub_14083b410(self);
}

// @decomp va=0x140725b40 symbol=CHudMessage_vfunc0_140725B40 status=cleaned name=CHudMessage::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMessage_vfunc0_140725B40(HudMsg* pThis, u32 flags)
{
    pThis->vtbl0 = g_Vt_725_0;
    pThis->vtbl1 = g_Vt_725_1;
    g_pHudMsg_725 = nullptr;
    pThis->vtbl2 = g_Vt_725_2;
    pThis->m_Vec.Destroy();
    PanelDtor_4C3050(&pThis->vtbl1);
    HudBaseDtor_6F0B70(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0x500);
    }
    return pThis;
}

// @decomp va=0x14072b7e0 symbol=DestroyObj_14072B7E0 status=cleaned name=sub_14072B7E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyObj_14072B7E0(Obj72B* pThis)
{
    pThis->vtbl = g_Vt_72B_0;
    sub_1407b4820(&pThis->m_hdr68);
    sub_1407b49e0(&pThis->m_hdr68);
    sub_1407b49e0(&pThis->m_hdr68);
    pThis->m_Mem70.Purge();
    sub_1407b4340(&pThis->m_hdr38);
    sub_1407b4500(&pThis->m_hdr38);
    sub_1407b4500(&pThis->m_hdr38);
    pThis->m_Mem40.Purge();
    sub_1407b4110(&pThis->m_hdr08);
    sub_1407b42d0(&pThis->m_hdr08);
    sub_1407b42d0(&pThis->m_hdr08);
    pThis->m_Mem10.Purge();
    pThis->vtbl = g_Vt_72B_1;
}

// @decomp va=0x1408f6500 symbol=SqClient_AngleWrap_1408F6500 status=cleaned name=sub_1408F6500 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqClient_AngleWrap_1408F6500(SQVM10* vm)
{
    SQObject10* sb = vm->_stackbase;
    float f3 = sq_getfloat10(sb[3]);
    float f2 = sq_getfloat10(sb[2]);
    float f1 = sq_getfloat10(sb[1]);
    float a = fmodf_141201d94(sub_14042fe50(f1, f2, f3), g_360_1415bc144);
    if (a > g_180_1415bc0c4)
        a += g_Neg360_1415bc658;
    else if (g_Neg180_1415bc644 > a)
        a += g_360_1415bc144;
    SQObject10 ret;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._flFloat = a;
    sq_pushobj10(vm, ret);
    return sq_ret10(vm, 1);
}

// @decomp va=0x1408f6d80 symbol=SqClient_ClampMap_1408F6D80 status=cleaned name=sub_1408F6D80 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqClient_ClampMap_1408F6D80(SQVM10* vm)
{
    SQObject10* sb = vm->_stackbase;
    float f3 = sq_getfloat10(sb[3]);
    float f2 = sq_getfloat10(sb[2]);
    float f1 = sq_getfloat10(sb[1]);
    float r;
    if (f2 > f3)
    {
        r = sub_1408cc1a0(f1, f3, f2);
    }
    else if (f2 > f1)
    {
        r = f2;
    }
    else
    {
        r = (f1 > f3) ? f3 : f1;
    }
    SQObject10 ret;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._flFloat = r;
    sq_pushobj10(vm, ret);
    return sq_ret10(vm, 1);
}

// @decomp va=0x1408f84e0 symbol=Script_GetHealthFrac_1408F84E0 status=cleaned name=sub_1408F84E0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_GetHealthFrac_1408F84E0(SQVM10* vm)
{
    SQObject10 obj = vm->_stackbase[1];
    EntityHealth* ent = sub_141056980(vm, &obj, g_EntTag_141f30cf0);
    float frac;
    if (!ent)
    {
        sub_1408ddb70("GetHealthFrac: invalid ent\n");
        frac = 0.0f;
    }
    else
    {
        float maxHp = static_cast<float>(ent->m_maxHealth510);
        if (maxHp <= 0.0f)
            frac = g_One_1415bb7f4;
        else
            frac = static_cast<float>(ent->m_health3E0) / maxHp;
    }
    obj._type = 0x05000004u;
    obj._flags = 0;
    obj._u64 = 0;
    obj._flFloat = frac;
    sq_pushobj10(vm, obj);
    if (vm->_sharedstate->_hasError == 0)
        return 1;
    sq_throwerror_141055b50(vm->_sharedstate->_lasterror, vm);
    return -1;
}

// @decomp va=0x14090d200 symbol=UtlVec40_Remove_14090D200 status=cleaned name=sub_14090D200 subsys=client_entities
extern "C" DECOMP_NOINLINE void UtlVec40_Remove_14090D200(VecRemove90D::List40* self, s32 index)
{
    using namespace VecRemove90D;
    Item40& item = self->items[index];
    Ref90D* ref = item.ref;
    if (ref && --ref->m_ref8E4 == 0 && (ref->m_flags7A1 & 1) && Check_140B18CA0(ref))
        ref->m_flags7A0 |= 0x20u;
    item.size = 0;
    item.mem.Purge();
    item.mem.Purge();
    s64 remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->items[index], &self->items[index + 1], remaining * sizeof(Item40));
    --self->count;
}

namespace Heap901
{
struct Item
{
    void* ptr;
    u32 d08;
    u32 d0C;
    u32 d10;
    float key14;

    Item& operator=(const Item& rhs)
    {
        ptr = rhs.ptr;
        d08 = rhs.d08;
        d0C = rhs.d0C;
        d10 = rhs.d10;
        key14 = rhs.key14;
        return *this;
    }
};

struct Less
{
    bool operator()(const Item& a, const Item& b) const
    {
        return a.key14 > b.key14;
    }
};
} // namespace Heap901

// @decomp va=0x140901660 symbol=??$_Pop_heap_hole_by_index@PEAUItem@Heap901@@U12@ULess@2@@std@@YAXPEAUItem@Heap901@@_J1$$QEAU12@ULess@2@@Z status=cleaned name=sub_140901660 subsys=client_entities
template void std::_Pop_heap_hole_by_index<Heap901::Item*, Heap901::Item, Heap901::Less>(
    Heap901::Item*, ptrdiff_t, ptrdiff_t, Heap901::Item&&, Heap901::Less);
