// @decomp-flags /EHsc /fp:precise
// Squirrel VM equality helper and Origin SDK event/request lifecycle operations

#include "tier0/platform.h"
#include "origin_string.h"
#include <stdarg.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Structures & RAII helpers
// ---------------------------------------------------------------------------

struct SQObj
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

struct OriginSSOString
{
    union
    {
        char _buf[16];
        char* _ptr;
    };
    u64 _size;
    u64 _cap;
};

struct OriginVecRaw
{
    u8* _first;
    u8* _last;
    u8* _end;
};

struct OriginSSOField8
{
    u64 _f00;
    OriginSSOString _str;
};

class IOriginVFunc2
{
public:
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual void V02() = 0; // +0x10
};

struct OriginLockFlag
{
    void* _mtx;
    bool _locked;
};

struct OriginCondMtxWrap
{
    void* _vft;    // +0x00
    void* _cond;   // +0x08
    void* _mtx;    // +0x10
    u64 _f18;      // +0x18
    void* _ptr20;  // +0x20
};

struct OriginEnumPodRaw
{
    void* _vft;          // +0x00
    u8 _pad08[0x10];
    OriginVecRaw _vec18; // +0x18
};

struct OriginRBHeadNode
{
    OriginRBHeadNode* _left;
    OriginRBHeadNode* _parent;
    OriginRBHeadNode* _right;
    u8 _color;
    u8 _isNil;
};

struct OriginDequeProxyInit
{
    void** _proxy;
    u64 _f08;
    u64 _f10;
    u64 _f18;
    u64 _f20;
};

class IOriginHandlerDispatch
{
public:
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual void V02() = 0;
    virtual void V03() = 0;
    virtual void Dispatch(void* arg) = 0; // +0x20
};

struct OriginEventHandlerFull
{
    void* _vft0;                  // +0x00
    u32 _nState;                  // +0x08
    u32 _pad0C;
    OriginVecRaw _vec0;           // +0x10
    u64 _f28;                     // +0x28
    u64 _f30;                     // +0x30
    void* _vft38;                 // +0x38
    u32 _f40;                     // +0x40
    u32 _pad44;
    void* _f48;                   // +0x48
    u64 _f50;                     // +0x50
    u8 _mtx[0x50];                // +0x58
    OriginDequeProxyInit _deque;  // +0xA8
    OriginVecRaw _vecD0;          // +0xD0
    u64 _fE8;                     // +0xE8
    OriginVecRaw _vecF0;          // +0xF0
};
static_assert(sizeof(OriginEventHandlerFull) == 0x108, "OriginEventHandlerFull size");

struct OriginPtrVecRaw
{
    void** _first;
    void** _last;
    void** _end;
};

struct OriginEventHandlerRaw
{
    void* _vft0;            // +0x00
    u64 _f08;               // +0x08
    OriginVecRaw _vec0;     // +0x10
    u8 _pad28[0x10];
    void* _vft38;           // +0x38
    u8 _pad40[0x18];
    u8 _mtx[0x50];          // +0x58
    u8 _deque[0x28];        // +0xA8
    OriginVecRaw _vecD0;    // +0xD0
    u8 _padE8[0x08];
    OriginVecRaw _vecF0;    // +0xF0
};

// ---------------------------------------------------------------------------
// External runtime / Origin SDK symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern void* g_OriginVft_EnumBase_1412A73B0;
    extern void* g_OriginVft_Handler0_1412AC420;
    extern void* g_OriginVft_Handler0_1412AC5D0;
    extern void* g_OriginVft_Handler0_1412AC780;
    extern void* g_OriginVft_Handler0_1412AC930;
    extern void* g_OriginVft_Handler0_1412ACAE0;
    extern void* g_OriginVft_Handler0_1412ACC90;
    extern void* g_OriginVft_Handler0_1412ACE40;
    extern void* g_OriginVft_Handler0_1412ACFF0;
    extern void* g_OriginVft_Handler0_1412AD1A0;
    extern void* g_OriginVft_Handler0_1412AD350;
    extern void* g_OriginVft_Handler0_1412AD500;
    extern void* g_OriginVft_Handler0_1412AD6B0;
    extern void* g_OriginVft_Handler0_1412AD860;
    extern void* g_OriginVft_Handler0_1412ADA10;
    extern void* g_OriginVft_Handler0_1412ADBC0;
    extern void* g_OriginVft_Handler0_1412ADD70;
    extern void* g_OriginVft_Handler0_1412ADF20;
    extern void* g_OriginVft_Handler0_1412AE0D0;
    extern void* g_OriginVft_Handler0_1412AE280;
    extern void* g_OriginVft_Handler0_1412AE430;
    extern void* g_OriginVft_Handler0_1412AE5E0;
    extern void* g_OriginVft_Handler0_1412AE790;
    extern void* g_OriginVft_Handler0_1412AE940;
    extern void* g_OriginVft_Handler0_1412AEAF0;
    extern void* g_OriginVft_Handler0_1412AECA0;
    extern void* g_OriginVft_Handler0_1412AEE50;
    extern void* g_OriginVft_Handler0_1412AF000;
    extern void* g_OriginVft_Handler0_1412AF1B0;
    extern void* g_OriginVft_Handler0_1412AF360;
    extern void* g_OriginVft_Handler38_1412AC498;
    extern void* g_OriginVft_Handler38_1412AC648;
    extern void* g_OriginVft_Handler38_1412AC7F8;
    extern void* g_OriginVft_Handler38_1412AC9A8;
    extern void* g_OriginVft_Handler38_1412ACB58;
    extern void* g_OriginVft_Handler38_1412ACD08;
    extern void* g_OriginVft_Handler38_1412ACEB8;
    extern void* g_OriginVft_Handler38_1412AD068;
    extern void* g_OriginVft_Handler38_1412AD218;
    extern void* g_OriginVft_Handler38_1412AD3C8;
    extern void* g_OriginVft_Handler38_1412AD578;
    extern void* g_OriginVft_Handler38_1412AD728;
    extern void* g_OriginVft_Handler38_1412AD8D8;
    extern void* g_OriginVft_Handler38_1412ADA88;
    extern void* g_OriginVft_Handler38_1412ADC38;
    extern void* g_OriginVft_Handler38_1412ADDE8;
    extern void* g_OriginVft_Handler38_1412ADF98;
    extern void* g_OriginVft_Handler38_1412AE148;
    extern void* g_OriginVft_Handler38_1412AE2F8;
    extern void* g_OriginVft_Handler38_1412AE4A8;
    extern void* g_OriginVft_Handler38_1412AE658;
    extern void* g_OriginVft_Handler38_1412AE808;
    extern void* g_OriginVft_Handler38_1412AE9B8;
    extern void* g_OriginVft_Handler38_1412AEB68;
    extern void* g_OriginVft_Handler38_1412AED18;
    extern void* g_OriginVft_Handler38_1412AEEC8;
    extern void* g_OriginVft_Handler38_1412AF078;
    extern void* g_OriginVft_Handler38_1412AF228;
    extern void* g_OriginVft_Handler38_1412AF3D8;
    extern void* g_OriginVft_Base38_1412A73B0;
    extern void* g_OriginVft_Base0_1412AC370;
    extern void* g_OriginVft_CondWrap_1412A72D8;
    extern void* g_OriginVft_HandlerInit0;
    extern void* g_OriginVft_HandlerInit38;
}

// Potentially-throwing C++ declarations for FH3 exception frame matching
void* Origin_AllocMem_1410E8660(u64 size);
void OriginFree_1410E8670(void* p);
extern "C" void SQ_DeallocThunk_b1dd0(void* allocator, void* node, size_t count);
void Origin_FreeSized_1401B3280(void* p, u64 size);
void Origin_DeleteSized_14117FCF0(void* p, u64 size);
extern "C" void Origin_EventHandler_DtorA_b9310(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b93d0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b94a0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9570(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b9630(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9700(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b97c0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9880(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9940(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9a00(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9ac0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9b80(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9c40(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_b9d00(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b9dc0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b9e90(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_b9f60(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba030(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_ba100(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_ba1c0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba280(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba350(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba420(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_ba4f0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_ba5b0(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorA_ba670(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba730(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba800(OriginEventHandlerRaw*);
extern "C" void Origin_EventHandler_DtorB_ba8d0(OriginEventHandlerRaw*);
extern "C" void Origin_SSOVec_Dtor(OriginVecRaw*);
extern "C" void Origin_VecDtor_18_bb900(OriginVecRaw*);
extern "C" void Origin_VecDtor_68_bb9b0(OriginVecRaw*);
extern "C" void Origin_VecDtor_68_bba20(OriginVecRaw*);
extern "C" void Origin_VecDtor_18_bba90(OriginVecRaw*);
extern "C" void Origin_VecDtor_110_bbb00(OriginVecRaw*);
extern "C" void Origin_VecDtor_40_bbb70(OriginVecRaw*);
extern "C" void Origin_VecDtor_50_bbbe0(OriginVecRaw*);
extern "C" void Origin_VecDtor_18_bbc50(OriginVecRaw*);
extern "C" void Origin_VecDtor_68_bbcc0(OriginVecRaw*);
extern "C" void Origin_VecDtor_90_bbd30(OriginVecRaw*);
extern "C" void Origin_VecDtor_18_bbda0(OriginVecRaw*);
struct EventDeque;
namespace src_m1 { struct OriginStringDeque; }
extern "C" void DestroyOriginStringDeque_1410A7680(src_m1::OriginStringDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB0E0(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB1A0(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB240(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB300(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB3C0(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB480(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB540(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB600(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB6C0(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB780(EventDeque*) noexcept;
extern "C" void DestroyEventDeque_1410BB840(EventDeque*) noexcept;
void Origin_SyncCleanup_14115FF24(void* p);
void Origin_SyncCleanup_141158FCC(void* p);
extern "C" void Origin_SSO3_Dtor_a7380(u8*);
extern "C" void Origin_SSO7_Dtor(u8*);
extern "C" void Origin_SSO3_Dtor_a7a70(u8*);
extern "C" void Origin_SSO5_Dtor_a7b40(u8*);
extern "C" void Origin_SSO2_Dtor_a7c40(u8*);
extern "C" void Origin_SSO2_Dtor_bbe30(u8*);
extern "C" void Origin_SSO8_Dtor(u8*);
extern "C" void Origin_SSO4_Dtor_bc260(u8*);
void Origin_DestroyElem_1410D1DE0(u8*);
void Origin_DestroyElem_1410D1FD0(u8*);
void Origin_DestroyElem_1410D2140(u8*);
void Origin_DestroyElem_1410D21A0(u8*);
void Origin_ClearList_1410B1DE0(void* list, void* outIt, void* first, void* last);
void Origin_ClearList_1410B1F70(void* list, void* outIt, void* first, void* last);
void Origin_ClearTree_1410B1C00(void* tree);
void Origin_MtxInit(void* mtx, s32 flags);
void Origin_MtxDestroyRaw_141158F84(void* mtx);
void Origin_CondDestroyRaw_14115FEE8(void* cond);
s32 Origin_MtxLock_141159080(void* mtx);
s32 Origin_MtxUnlock_1411590E0(void* mtx);
void Origin_ThrowSysErr_141158BA8(s32 err);
void Origin_CopyElem(void* dst, void* src);
void Origin_DestroyRangeAlloc(void* first, void* last, void* alloc);
void Origin_NoopThrow();
void* Origin_MemsetRaw(void* dst, s32 val, u64 n);
extern "C" void* memset(void* dst, int val, size_t n);

template <typename T>
struct OriginDestroyGuard
{
    void (*destroy)(T*);
    T* object;
    FORCEINLINE ~OriginDestroyGuard() noexcept { destroy(object); }
};

struct OriginCallGuard
{
    void (*_fn)(void*);
    void* _p;
    FORCEINLINE ~OriginCallGuard() noexcept
    {
        _fn(_p);
    }
};

struct OriginCall2Guard
{
    void (*_fn)(void*, u64);
    void* _p;
    u64 _n;
    FORCEINLINE ~OriginCall2Guard() noexcept
    {
        _fn(_p, _n);
    }
};

struct OriginMtxGuard
{
    void* _mtx;
    FORCEINLINE OriginMtxGuard(void* mtx) : _mtx(mtx)
    {
        s32 r = Origin_MtxLock_141159080(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_141158BA8(r);
    }
    FORCEINLINE ~OriginMtxGuard() noexcept
    {
        s32 r = Origin_MtxUnlock_1411590E0(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_141158BA8(r);
    }
};

// ---------------------------------------------------------------------------
// Templates
// ---------------------------------------------------------------------------

template <void (*DestroyHandler)(OriginEventHandlerRaw*)>
static DECOMP_FORCEINLINE void* EventHandler_ScalarDtorImpl(void* self, u32 flags)
{
    { OriginDestroyGuard<OriginEventHandlerRaw> g{ DestroyHandler, static_cast<OriginEventHandlerRaw*>(self) }; }
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            { OriginCallGuard g{ OriginFree_1410E8670, self }; }
            return self;
        }
        { OriginCall2Guard g{ Origin_FreeSized_1401B3280, self, 0x108 }; }
    }
    return self;
}

template <void (*DestroyVec)(OriginVecRaw*)>
static DECOMP_FORCEINLINE void* EventEnumerator_ScalarDtorImpl(void** self, u32 flags)
{
    { OriginDestroyGuard<OriginVecRaw> g{ DestroyVec, reinterpret_cast<OriginVecRaw*>(reinterpret_cast<u8*>(self) + 0x18) }; }
    *self = &g_OriginVft_EnumBase_1412A73B0;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            { OriginCallGuard g{ OriginFree_1410E8670, self }; }
            return self;
        }
        { OriginCall2Guard g{ Origin_FreeSized_1401B3280, self, 0x38 }; }
    }
    return self;
}

template <s64 ElemSize>
static DECOMP_FORCEINLINE bool EventHandler_HasEventsImpl(OriginEventHandlerRaw* self)
{
    OriginMtxGuard guard(self->_mtx);
    return (self->_vecD0._last - self->_vecD0._first) / ElemSize != 0;
}

template <typename Deque, void (*DestroyDeque)(Deque*), void** Primary, void** Secondary, void (*DestroyVec)(OriginVecRaw*)>
static DECOMP_FORCEINLINE void EventHandler_DtorAImpl(OriginEventHandlerRaw* self)
{
    self->_vft0 = Primary;
    self->_vft38 = Secondary;
    if (self->_vecF0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vecF0._first }; }
        self->_vecF0._first = nullptr;
        self->_vecF0._last = nullptr;
        self->_vecF0._end = nullptr;
    }
    { OriginDestroyGuard<OriginVecRaw> g{ DestroyVec, &self->_vecD0 }; }
    { OriginDestroyGuard<Deque> g{ DestroyDeque, reinterpret_cast<Deque*>(self->_deque) }; }
    { OriginCallGuard g{ Origin_SyncCleanup_141158FCC, self->_mtx }; }
    self->_vft38 = &g_OriginVft_Base38_1412A73B0;
    self->_vft0 = &g_OriginVft_Base0_1412AC370;
    if (self->_vec0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vec0._first }; }
        self->_vec0._first = nullptr;
        self->_vec0._last = nullptr;
        self->_vec0._end = nullptr;
    }
}

template <typename Deque, void (*DestroyDeque)(Deque*), void** Primary, void** Secondary>
static DECOMP_FORCEINLINE void EventHandler_DtorBImpl(OriginEventHandlerRaw* self)
{
    self->_vft0 = Primary;
    self->_vft38 = Secondary;
    if (self->_vecF0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vecF0._first }; }
        self->_vecF0._first = nullptr;
        self->_vecF0._last = nullptr;
        self->_vecF0._end = nullptr;
    }
    if (self->_vecD0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vecD0._first }; }
        self->_vecD0._first = nullptr;
        self->_vecD0._last = nullptr;
        self->_vecD0._end = nullptr;
    }
    { OriginDestroyGuard<Deque> g{ DestroyDeque, reinterpret_cast<Deque*>(self->_deque) }; }
    { OriginCallGuard g{ Origin_SyncCleanup_141158FCC, self->_mtx }; }
    self->_vft38 = &g_OriginVft_Base38_1412A73B0;
    self->_vft0 = &g_OriginVft_Base0_1412AC370;
    if (self->_vec0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vec0._first }; }
        self->_vec0._first = nullptr;
        self->_vec0._last = nullptr;
        self->_vec0._end = nullptr;
    }
}

template <size_t Stride, void (*Destroy)(u8*)>
static DECOMP_FORCEINLINE void OriginVec_DtorImpl(OriginVecRaw* self)
{
    u8* cur = self->_first;
    if (cur)
    {
        u8* end = self->_last;
        if (cur != end)
        {
            do
            {
                { OriginDestroyGuard<u8> g{ Destroy, cur }; }
                cur += Stride;
            } while (cur != end);
            cur = self->_first;
        }
        { OriginCallGuard g{ OriginFree_1410E8670, cur }; }
        self->_first = nullptr;
        self->_last = nullptr;
        self->_end = nullptr;
    }
}

template <void (*Destroy)(u8*)>
static DECOMP_FORCEINLINE void OriginDestroyRange18Impl(u8* first, u8* last)
{
    if (first != last)
    {
        do
        {
            { OriginDestroyGuard<u8> g{ Destroy, first }; }
            first += 0x18;
        } while (first != last);
    }
}

static DECOMP_FORCEINLINE void OriginSSO_DtorAt(u8* base, size_t off)
{
    OriginSSOString* s = reinterpret_cast<OriginSSOString*>(base + off);
    if (s->_cap >= 16)
    {
        OriginCallGuard g{ OriginFree_1410E8670, s->_ptr };
    }
    s->_size = 0;
    s->_cap = 15;
    s->_buf[0] = 0;
}

template <size_t O0, size_t O1, size_t O2>
static DECOMP_FORCEINLINE void OriginSSO3_DtorImpl(u8* s)
{
    OriginSSO_DtorAt(s, O0);
    OriginSSO_DtorAt(s, O1);
    OriginSSO_DtorAt(s, O2);
}

template <size_t O0, size_t O1, size_t O2, void (*Destroy)(u8*)>
static DECOMP_FORCEINLINE void OriginSSO3_TailDtorImpl(u8* s)
{
    OriginSSO_DtorAt(s, O0);
    OriginSSO_DtorAt(s, O1);
    OriginSSO_DtorAt(s, O2);
    Destroy(s);
}

template <size_t O0, size_t O1, size_t O2, void (*Destroy)(u8*)>
static DECOMP_FORCEINLINE void OriginSSO3_CallDtorImpl(u8* s)
{
    OriginSSO_DtorAt(s, O0);
    OriginSSO_DtorAt(s, O1);
    OriginSSO_DtorAt(s, O2);
    { OriginDestroyGuard<u8> g{ Destroy, s }; }
}

template <size_t O0, size_t O1, size_t O2, size_t O3>
static DECOMP_FORCEINLINE void OriginSSO4_DtorImpl(u8* s)
{
    OriginSSO_DtorAt(s, O0);
    OriginSSO_DtorAt(s, O1);
    OriginSSO_DtorAt(s, O2);
    OriginSSO_DtorAt(s, O3);
}

template <size_t O0, size_t O1, size_t O2, size_t O3, size_t O4>
static DECOMP_FORCEINLINE void OriginSSO5_DtorImpl(u8* s)
{
    OriginSSO_DtorAt(s, O0);
    OriginSSO_DtorAt(s, O1);
    OriginSSO_DtorAt(s, O2);
    OriginSSO_DtorAt(s, O3);
    OriginSSO_DtorAt(s, O4);
}

// ---------------------------------------------------------------------------
// Squirrel VM & Origin SDK helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14109cfa0 symbol=SQVM_IsEqual status=cleaned name=SQVM_IsEqual subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_IsEqual(void* self, const SQObj* o1, const SQObj* o2)
{
    (void)self;
    u32 t1 = o1->_type;
    u32 t2 = o2->_type;
    if (t1 == t2)
    {
        if (o1->_u64 != o2->_u64)
            return false;
        return o1->_pad04 == o2->_pad04;
    }
    if ((t1 & t2) & 0x04000000u)
    {
        if (t1 == 0x05000002u)
            return static_cast<f32>(o1->_nInt) == o2->_fFloat;
        return o1->_fFloat == static_cast<f32>(o2->_nInt);
    }
    if ((t1 | t2) == 0x08000410u)
    {
        return o1->_u64 == o2->_u64;
    }
    return false;
}

// @decomp va=0x1410a7b00 symbol=Origin_SSOField8_Dtor status=cleaned name=Origin_SSOField8_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSOField8_Dtor(OriginSSOField8* self)
{
    if (self->_str._cap >= 16)
    {
        OriginCallGuard g{ OriginFree_1410E8670, self->_str._ptr };
    }
    self->_str._size = 0;
    self->_str._cap = 15;
    self->_str._buf[0] = 0;
}

// ---------------------------------------------------------------------------
// Origin range destructors (4 x 61B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410b3a90 symbol=Origin_DestroyRange_18_b3a90 status=cleaned name=Origin_DestroyRange_18_b3a90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_18_b3a90(u8* first, u8* last) { OriginDestroyRange18Impl<Origin_DestroyElem_1410D1DE0>(first, last); }

// @decomp va=0x1410b3c30 symbol=Origin_DestroyRange_18_b3c30 status=cleaned name=Origin_DestroyRange_18_b3c30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_18_b3c30(u8* first, u8* last) { OriginDestroyRange18Impl<Origin_DestroyElem_1410D21A0>(first, last); }

// @decomp va=0x1410b3f80 symbol=Origin_DestroyRange_18_b3f80 status=cleaned name=Origin_DestroyRange_18_b3f80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_18_b3f80(u8* first, u8* last) { OriginDestroyRange18Impl<Origin_DestroyElem_1410D2140>(first, last); }

// @decomp va=0x1410b4040 symbol=Origin_DestroyRange_18_b4040 status=cleaned name=Origin_DestroyRange_18_b4040 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_18_b4040(u8* first, u8* last) { OriginDestroyRange18Impl<Origin_DestroyElem_1410D1FD0>(first, last); }

// ---------------------------------------------------------------------------
// Origin EventHandler scalar deleting destructors (29 x 94B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410bca50 symbol=Origin_EventHandler_vfunc0_bca50 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bca50(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9310>(s, f); }

// @decomp va=0x1410bcab0 symbol=Origin_EventHandler_vfunc0_bcab0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcab0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b93d0>(s, f); }

// @decomp va=0x1410bcb10 symbol=Origin_EventHandler_vfunc0_bcb10 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcb10(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b94a0>(s, f); }

// @decomp va=0x1410bcb70 symbol=Origin_EventHandler_vfunc0_bcb70 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcb70(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9570>(s, f); }

// @decomp va=0x1410bcbd0 symbol=Origin_EventHandler_vfunc0_bcbd0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcbd0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b9630>(s, f); }

// @decomp va=0x1410bcc30 symbol=Origin_EventHandler_vfunc0_bcc30 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcc30(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9700>(s, f); }

// @decomp va=0x1410bcc90 symbol=Origin_EventHandler_vfunc0_bcc90 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcc90(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b97c0>(s, f); }

// @decomp va=0x1410bccf0 symbol=Origin_EventHandler_vfunc0_bccf0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bccf0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9880>(s, f); }

// @decomp va=0x1410bcd50 symbol=Origin_EventHandler_vfunc0_bcd50 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcd50(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9940>(s, f); }

// @decomp va=0x1410bcdb0 symbol=Origin_EventHandler_vfunc0_bcdb0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcdb0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9a00>(s, f); }

// @decomp va=0x1410bce10 symbol=Origin_EventHandler_vfunc0_bce10 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bce10(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9ac0>(s, f); }

// @decomp va=0x1410bce70 symbol=Origin_EventHandler_vfunc0_bce70 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bce70(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9b80>(s, f); }

// @decomp va=0x1410bced0 symbol=Origin_EventHandler_vfunc0_bced0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bced0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9c40>(s, f); }

// @decomp va=0x1410bcf30 symbol=Origin_EventHandler_vfunc0_bcf30 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcf30(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_b9d00>(s, f); }

// @decomp va=0x1410bcf90 symbol=Origin_EventHandler_vfunc0_bcf90 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcf90(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b9dc0>(s, f); }

// @decomp va=0x1410bcff0 symbol=Origin_EventHandler_vfunc0_bcff0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bcff0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b9e90>(s, f); }

// @decomp va=0x1410bd050 symbol=Origin_EventHandler_vfunc0_bd050 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd050(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_b9f60>(s, f); }

// @decomp va=0x1410bd0b0 symbol=Origin_EventHandler_vfunc0_bd0b0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd0b0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba030>(s, f); }

// @decomp va=0x1410bd110 symbol=Origin_EventHandler_vfunc0_bd110 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd110(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_ba100>(s, f); }

// @decomp va=0x1410bd170 symbol=Origin_EventHandler_vfunc0_bd170 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd170(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_ba1c0>(s, f); }

// @decomp va=0x1410bd1d0 symbol=Origin_EventHandler_vfunc0_bd1d0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd1d0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba280>(s, f); }

// @decomp va=0x1410bd230 symbol=Origin_EventHandler_vfunc0_bd230 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd230(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba350>(s, f); }

// @decomp va=0x1410bd290 symbol=Origin_EventHandler_vfunc0_bd290 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd290(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba420>(s, f); }

// @decomp va=0x1410bd2f0 symbol=Origin_EventHandler_vfunc0_bd2f0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd2f0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_ba4f0>(s, f); }

// @decomp va=0x1410bd350 symbol=Origin_EventHandler_vfunc0_bd350 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd350(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_ba5b0>(s, f); }

// @decomp va=0x1410bd3b0 symbol=Origin_EventHandler_vfunc0_bd3b0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd3b0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorA_ba670>(s, f); }

// @decomp va=0x1410bd410 symbol=Origin_EventHandler_vfunc0_bd410 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd410(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba730>(s, f); }

// @decomp va=0x1410bd470 symbol=Origin_EventHandler_vfunc0_bd470 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd470(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba800>(s, f); }

// @decomp va=0x1410bd4d0 symbol=Origin_EventHandler_vfunc0_bd4d0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventHandler_vfunc0_bd4d0(void* s, u32 f) { return EventHandler_ScalarDtorImpl<Origin_EventHandler_DtorB_ba8d0>(s, f); }

// ---------------------------------------------------------------------------
// Origin EventEnumerator scalar deleting destructors (12 x 108B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410bc490 symbol=Origin_EventEnum_vfunc0_bc490 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc490(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_18_bb900>(s, f); }

// @decomp va=0x1410bc580 symbol=Origin_EventEnum_vfunc0_bc580 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc580(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_68_bb9b0>(s, f); }

// @decomp va=0x1410bc5f0 symbol=Origin_EventEnum_vfunc0_bc5f0 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc5f0(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_68_bba20>(s, f); }

// @decomp va=0x1410bc660 symbol=Origin_EventEnum_vfunc0_bc660 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc660(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_18_bba90>(s, f); }

// @decomp va=0x1410bc6d0 symbol=Origin_EventEnum_vfunc0_bc6d0 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc6d0(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_110_bbb00>(s, f); }

// @decomp va=0x1410bc740 symbol=Origin_EventEnum_vfunc0_bc740 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc740(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_40_bbb70>(s, f); }

// @decomp va=0x1410bc7b0 symbol=Origin_EventEnum_vfunc0_bc7b0 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc7b0(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_50_bbbe0>(s, f); }

// @decomp va=0x1410bc820 symbol=Origin_EventEnum_vfunc0_bc820 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc820(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_18_bbc50>(s, f); }

// @decomp va=0x1410bc890 symbol=Origin_EventEnum_vfunc0_bc890 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc890(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_SSOVec_Dtor>(s, f); }

// @decomp va=0x1410bc900 symbol=Origin_EventEnum_vfunc0_bc900 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc900(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_68_bbcc0>(s, f); }

// @decomp va=0x1410bc970 symbol=Origin_EventEnum_vfunc0_bc970 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc970(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_90_bbd30>(s, f); }

// @decomp va=0x1410bc9e0 symbol=Origin_EventEnum_vfunc0_bc9e0 status=cleaned name=EventEnumerator::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnum_vfunc0_bc9e0(void** s, u32 f) { return EventEnumerator_ScalarDtorImpl<Origin_VecDtor_18_bbda0>(s, f); }

// ---------------------------------------------------------------------------
// Origin EventHandler HasEvents checks (5 x 126B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410bd5a0 symbol=Origin_EventHandler_HasEvents_18 status=cleaned name=Origin_EventHandler_HasEvents_18 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_EventHandler_HasEvents_18(OriginEventHandlerRaw* s) { return EventHandler_HasEventsImpl<0x18>(s); }

// @decomp va=0x1410bd700 symbol=Origin_EventHandler_HasEvents_68 status=cleaned name=Origin_EventHandler_HasEvents_68 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_EventHandler_HasEvents_68(OriginEventHandlerRaw* s) { return EventHandler_HasEventsImpl<0x68>(s); }

// @decomp va=0x1410bd7f0 symbol=Origin_EventHandler_HasEvents_110 status=cleaned name=Origin_EventHandler_HasEvents_110 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_EventHandler_HasEvents_110(OriginEventHandlerRaw* s) { return EventHandler_HasEventsImpl<0x110>(s); }

// @decomp va=0x1410bd8e0 symbol=Origin_EventHandler_HasEvents_50 status=cleaned name=Origin_EventHandler_HasEvents_50 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_EventHandler_HasEvents_50(OriginEventHandlerRaw* s) { return EventHandler_HasEventsImpl<0x50>(s); }

// @decomp va=0x1410bd9d0 symbol=Origin_EventHandler_HasEvents_90 status=cleaned name=EventHandler::vfunc_1 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_EventHandler_HasEvents_90(OriginEventHandlerRaw* s) { return EventHandler_HasEventsImpl<0x90>(s); }

// ---------------------------------------------------------------------------
// Origin EventHandler destructors - variant A (16 x 180B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410b9310 symbol=Origin_EventHandler_DtorA_b9310 status=cleaned name=Origin_EventHandler_DtorA_b9310 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9310(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB0E0,
        &g_OriginVft_Handler0_1412AD860, &g_OriginVft_Handler38_1412AD8D8, Origin_VecDtor_18_bb900>(s);
}

// @decomp va=0x1410b9570 symbol=Origin_EventHandler_DtorA_b9570 status=cleaned name=Origin_EventHandler_DtorA_b9570 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9570(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB240,
        &g_OriginVft_Handler0_1412AD500, &g_OriginVft_Handler38_1412AD578, Origin_VecDtor_68_bb9b0>(s);
}

// @decomp va=0x1410b9700 symbol=Origin_EventHandler_DtorA_b9700 status=cleaned name=Origin_EventHandler_DtorA_b9700 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9700(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB300,
        &g_OriginVft_Handler0_1412AE0D0, &g_OriginVft_Handler38_1412AE148, Origin_VecDtor_68_bba20>(s);
}

// @decomp va=0x1410b97c0 symbol=Origin_EventHandler_DtorA_b97c0 status=cleaned name=Origin_EventHandler_DtorA_b97c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b97c0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB3C0,
        &g_OriginVft_Handler0_1412AD1A0, &g_OriginVft_Handler38_1412AD218, Origin_VecDtor_18_bba90>(s);
}

// @decomp va=0x1410b9880 symbol=Origin_EventHandler_DtorA_b9880 status=cleaned name=Origin_EventHandler_DtorA_b9880 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9880(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB480,
        &g_OriginVft_Handler0_1412ADD70, &g_OriginVft_Handler38_1412ADDE8, Origin_VecDtor_110_bbb00>(s);
}

// @decomp va=0x1410b9940 symbol=Origin_EventHandler_DtorA_b9940 status=cleaned name=Origin_EventHandler_DtorA_b9940 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9940(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB540,
        &g_OriginVft_Handler0_1412AE790, &g_OriginVft_Handler38_1412AE808, Origin_VecDtor_40_bbb70>(s);
}

// @decomp va=0x1410b9a00 symbol=Origin_EventHandler_DtorA_b9a00 status=cleaned name=Origin_EventHandler_DtorA_b9a00 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9a00(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB480,
        &g_OriginVft_Handler0_1412ACC90, &g_OriginVft_Handler38_1412ACD08, Origin_VecDtor_110_bbb00>(s);
}

// @decomp va=0x1410b9ac0 symbol=Origin_EventHandler_DtorA_b9ac0 status=cleaned name=Origin_EventHandler_DtorA_b9ac0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9ac0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB540,
        &g_OriginVft_Handler0_1412AEAF0, &g_OriginVft_Handler38_1412AEB68, Origin_VecDtor_50_bbbe0>(s);
}

// @decomp va=0x1410b9b80 symbol=Origin_EventHandler_DtorA_b9b80 status=cleaned name=Origin_EventHandler_DtorA_b9b80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9b80(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB600,
        &g_OriginVft_Handler0_1412AE940, &g_OriginVft_Handler38_1412AE9B8, Origin_VecDtor_18_bbc50>(s);
}

// @decomp va=0x1410b9c40 symbol=Origin_EventHandler_DtorA_b9c40 status=cleaned name=Origin_EventHandler_DtorA_b9c40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9c40(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB540,
        &g_OriginVft_Handler0_1412AEE50, &g_OriginVft_Handler38_1412AEEC8, Origin_VecDtor_50_bbbe0>(s);
}

// @decomp va=0x1410b9d00 symbol=Origin_EventHandler_DtorA_b9d00 status=cleaned name=Origin_EventHandler_DtorA_b9d00 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_b9d00(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        src_m1::OriginStringDeque, DestroyOriginStringDeque_1410A7680,
        &g_OriginVft_Handler0_1412AECA0, &g_OriginVft_Handler38_1412AED18, Origin_SSOVec_Dtor>(s);
}

// @decomp va=0x1410ba100 symbol=Origin_EventHandler_DtorA_ba100 status=cleaned name=Origin_EventHandler_DtorA_ba100 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_ba100(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB6C0,
        &g_OriginVft_Handler0_1412ADA10, &g_OriginVft_Handler38_1412ADA88, Origin_VecDtor_68_bbcc0>(s);
}

// @decomp va=0x1410ba1c0 symbol=Origin_EventHandler_DtorA_ba1c0 status=cleaned name=Origin_EventHandler_DtorA_ba1c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_ba1c0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB780,
        &g_OriginVft_Handler0_1412AC780, &g_OriginVft_Handler38_1412AC7F8, Origin_VecDtor_90_bbd30>(s);
}

// @decomp va=0x1410ba4f0 symbol=Origin_EventHandler_DtorA_ba4f0 status=cleaned name=Origin_EventHandler_DtorA_ba4f0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_ba4f0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        src_m1::OriginStringDeque, DestroyOriginStringDeque_1410A7680,
        &g_OriginVft_Handler0_1412ACFF0, &g_OriginVft_Handler38_1412AD068, Origin_SSOVec_Dtor>(s);
}

// @decomp va=0x1410ba5b0 symbol=Origin_EventHandler_DtorA_ba5b0 status=cleaned name=Origin_EventHandler_DtorA_ba5b0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_ba5b0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB840,
        &g_OriginVft_Handler0_1412ADF20, &g_OriginVft_Handler38_1412ADF98, Origin_VecDtor_18_bbda0>(s);
}

// @decomp va=0x1410ba670 symbol=Origin_EventHandler_DtorA_ba670 status=cleaned name=Origin_EventHandler_DtorA_ba670 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorA_ba670(OriginEventHandlerRaw* s)
{
    EventHandler_DtorAImpl<
        EventDeque, DestroyEventDeque_1410BB600,
        &g_OriginVft_Handler0_1412ACE40, &g_OriginVft_Handler38_1412ACEB8, Origin_VecDtor_18_bbc50>(s);
}

// ---------------------------------------------------------------------------
// Origin EventHandler destructors - variant B (13 x 206B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410b93d0 symbol=Origin_EventHandler_DtorB_b93d0 status=cleaned name=Origin_EventHandler_DtorB_b93d0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b93d0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AD350, &g_OriginVft_Handler38_1412AD3C8>(s);
}

// @decomp va=0x1410b94a0 symbol=Origin_EventHandler_DtorB_b94a0 status=cleaned name=Origin_EventHandler_DtorB_b94a0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b94a0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AC420, &g_OriginVft_Handler38_1412AC498>(s);
}

// @decomp va=0x1410b9630 symbol=Origin_EventHandler_DtorB_b9630 status=cleaned name=Origin_EventHandler_DtorB_b9630 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b9630(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AF360, &g_OriginVft_Handler38_1412AF3D8>(s);
}

// @decomp va=0x1410b9dc0 symbol=Origin_EventHandler_DtorB_b9dc0 status=cleaned name=Origin_EventHandler_DtorB_b9dc0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b9dc0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AC5D0, &g_OriginVft_Handler38_1412AC648>(s);
}

// @decomp va=0x1410b9e90 symbol=Origin_EventHandler_DtorB_b9e90 status=cleaned name=Origin_EventHandler_DtorB_b9e90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b9e90(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AE280, &g_OriginVft_Handler38_1412AE2F8>(s);
}

// @decomp va=0x1410b9f60 symbol=Origin_EventHandler_DtorB_b9f60 status=cleaned name=Origin_EventHandler_DtorB_b9f60 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_b9f60(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AC930, &g_OriginVft_Handler38_1412AC9A8>(s);
}

// @decomp va=0x1410ba030 symbol=Origin_EventHandler_DtorB_ba030 status=cleaned name=Origin_EventHandler_DtorB_ba030 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba030(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AE430, &g_OriginVft_Handler38_1412AE4A8>(s);
}

// @decomp va=0x1410ba280 symbol=Origin_EventHandler_DtorB_ba280 status=cleaned name=Origin_EventHandler_DtorB_ba280 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba280(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AD6B0, &g_OriginVft_Handler38_1412AD728>(s);
}

// @decomp va=0x1410ba350 symbol=Origin_EventHandler_DtorB_ba350 status=cleaned name=Origin_EventHandler_DtorB_ba350 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba350(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412ADBC0, &g_OriginVft_Handler38_1412ADC38>(s);
}

// @decomp va=0x1410ba420 symbol=Origin_EventHandler_DtorB_ba420 status=cleaned name=Origin_EventHandler_DtorB_ba420 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba420(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412ACAE0, &g_OriginVft_Handler38_1412ACB58>(s);
}

// @decomp va=0x1410ba730 symbol=Origin_EventHandler_DtorB_ba730 status=cleaned name=Origin_EventHandler_DtorB_ba730 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba730(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AE5E0, &g_OriginVft_Handler38_1412AE658>(s);
}

// @decomp va=0x1410ba800 symbol=Origin_EventHandler_DtorB_ba800 status=cleaned name=Origin_EventHandler_DtorB_ba800 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba800(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AF1B0, &g_OriginVft_Handler38_1412AF228>(s);
}

// @decomp va=0x1410ba8d0 symbol=Origin_EventHandler_DtorB_ba8d0 status=cleaned name=Origin_EventHandler_DtorB_ba8d0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_EventHandler_DtorB_ba8d0(OriginEventHandlerRaw* s)
{
    EventHandler_DtorBImpl<
        EventDeque, DestroyEventDeque_1410BB1A0,
        &g_OriginVft_Handler0_1412AF000, &g_OriginVft_Handler38_1412AF078>(s);
}

// ---------------------------------------------------------------------------
// Origin vector destructors (9 x 107B + 2 x 110B)
// ---------------------------------------------------------------------------

// @decomp va=0x1410bb900 symbol=Origin_VecDtor_18_bb900 status=cleaned name=Origin_VecDtor_18_bb900 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_18_bb900(OriginVecRaw* s) { OriginVec_DtorImpl<0x18, Origin_DestroyElem_1410D1DE0>(s); }

// @decomp va=0x1410bb9b0 symbol=Origin_VecDtor_68_bb9b0 status=cleaned name=Origin_VecDtor_68_bb9b0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_68_bb9b0(OriginVecRaw* s) { OriginVec_DtorImpl<0x68, Origin_SSO3_Dtor_a7380>(s); }

// @decomp va=0x1410bba20 symbol=Origin_VecDtor_68_bba20 status=cleaned name=Origin_VecDtor_68_bba20 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_68_bba20(OriginVecRaw* s) { OriginVec_DtorImpl<0x68, Origin_SSO2_Dtor_bbe30>(s); }

// @decomp va=0x1410bba90 symbol=Origin_VecDtor_18_bba90 status=cleaned name=Origin_VecDtor_18_bba90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_18_bba90(OriginVecRaw* s) { OriginVec_DtorImpl<0x18, Origin_DestroyElem_1410D21A0>(s); }

// @decomp va=0x1410bbb00 symbol=Origin_VecDtor_110_bbb00 status=cleaned name=Origin_VecDtor_110_bbb00 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_110_bbb00(OriginVecRaw* s) { OriginVec_DtorImpl<0x110, Origin_SSO8_Dtor>(s); }

// @decomp va=0x1410bbb70 symbol=Origin_VecDtor_40_bbb70 status=cleaned name=Origin_VecDtor_40_bbb70 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_40_bbb70(OriginVecRaw* s) { OriginVec_DtorImpl<0x40, Origin_SSO2_Dtor_a7c40>(s); }

// @decomp va=0x1410bbbe0 symbol=Origin_VecDtor_50_bbbe0 status=cleaned name=Origin_VecDtor_50_bbbe0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_50_bbbe0(OriginVecRaw* s) { OriginVec_DtorImpl<0x50, Origin_SSO2_Dtor_a7c40>(s); }

// @decomp va=0x1410bbc50 symbol=Origin_VecDtor_18_bbc50 status=cleaned name=Origin_VecDtor_18_bbc50 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_18_bbc50(OriginVecRaw* s) { OriginVec_DtorImpl<0x18, Origin_DestroyElem_1410D2140>(s); }

// @decomp va=0x1410bbcc0 symbol=Origin_VecDtor_68_bbcc0 status=cleaned name=Origin_VecDtor_68_bbcc0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_68_bbcc0(OriginVecRaw* s) { OriginVec_DtorImpl<0x68, Origin_SSO3_Dtor_a7a70>(s); }

// @decomp va=0x1410bbd30 symbol=Origin_VecDtor_90_bbd30 status=cleaned name=Origin_VecDtor_90_bbd30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_90_bbd30(OriginVecRaw* s) { OriginVec_DtorImpl<0x90, Origin_SSO4_Dtor_bc260>(s); }

// @decomp va=0x1410bbda0 symbol=Origin_VecDtor_18_bbda0 status=cleaned name=Origin_VecDtor_18_bbda0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_VecDtor_18_bbda0(OriginVecRaw* s) { OriginVec_DtorImpl<0x18, Origin_DestroyElem_1410D1FD0>(s); }

// ---------------------------------------------------------------------------
// Origin SSO-string struct destructors (22 functions)
// ---------------------------------------------------------------------------

// @decomp va=0x1410a7610 symbol=Origin_SSO1_Dtor_a7610 status=cleaned name=Origin_SSO1_Dtor_a7610 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO1_Dtor_a7610(u8* s) { OriginSSO_DtorAt(s, 0x00); }

// @decomp va=0x1410a78f0 symbol=Origin_SSO1_Dtor_a78f0 status=cleaned name=Origin_SSO1_Dtor_a78f0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO1_Dtor_a78f0(u8* s) { OriginSSO_DtorAt(s, 0x00); }

// @decomp va=0x1410a7a70 symbol=Origin_SSO3_Dtor_a7a70 status=cleaned name=Origin_SSO3_Dtor_a7a70 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_Dtor_a7a70(u8* s) { OriginSSO3_DtorImpl<0x40, 0x20, 0x00>(s); }

// @decomp va=0x1410a7380 symbol=Origin_SSO3_Dtor_a7380 status=cleaned name=Origin_SSO3_Dtor_a7380 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_Dtor_a7380(u8* s) { OriginSSO3_DtorImpl<0x48, 0x28, 0x08>(s); }

// @decomp va=0x1410baaf0 symbol=Origin_SSO3_Dtor_baaf0 status=cleaned name=Origin_SSO3_Dtor_baaf0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_Dtor_baaf0(u8* s) { OriginSSO3_DtorImpl<0x50, 0x30, 0x10>(s); }

// @decomp va=0x1410a6ff0 symbol=Origin_SSO4_Dtor_a6ff0 status=cleaned name=Origin_SSO4_Dtor_a6ff0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO4_Dtor_a6ff0(u8* s) { OriginSSO4_DtorImpl<0x60, 0x40, 0x20, 0x00>(s); }

// @decomp va=0x1410a7210 symbol=Origin_SSO4_Dtor_a7210 status=cleaned name=Origin_SSO4_Dtor_a7210 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO4_Dtor_a7210(u8* s) { OriginSSO4_DtorImpl<0x68, 0x48, 0x28, 0x08>(s); }

// @decomp va=0x1410a7b40 symbol=Origin_SSO5_Dtor_a7b40 status=cleaned name=Origin_SSO5_Dtor_a7b40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO5_Dtor_a7b40(u8* s) { OriginSSO5_DtorImpl<0xC0, 0xA0, 0x80, 0x60, 0x08>(s); }

// @decomp va=0x1410a70a0 symbol=Origin_SSO3_TailDtor_a70a0 status=cleaned name=Origin_SSO3_TailDtor_a70a0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_a70a0(u8* s) { OriginSSO3_TailDtorImpl<0x120, 0x100, 0xE0, Origin_SSO7_Dtor>(s); }

// @decomp va=0x1410a7160 symbol=Origin_SSO3_TailDtor_a7160 status=cleaned name=Origin_SSO3_TailDtor_a7160 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_a7160(u8* s) { OriginSSO3_TailDtorImpl<0xA0, 0x80, 0x60, Origin_SSO3_Dtor_a7a70>(s); }

// @decomp va=0x1410a72c0 symbol=Origin_SSO3_TailDtor_a72c0 status=cleaned name=Origin_SSO3_TailDtor_a72c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_a72c0(u8* s) { OriginSSO3_TailDtorImpl<0x128, 0x108, 0xE8, Origin_SSO5_Dtor_a7b40>(s); }

// @decomp va=0x1410a7410 symbol=Origin_SSO3_TailDtor_a7410 status=cleaned name=Origin_SSO3_TailDtor_a7410 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_a7410(u8* s) { OriginSSO3_TailDtorImpl<0x80, 0x60, 0x40, Origin_SSO2_Dtor_a7c40>(s); }

// @decomp va=0x1410baa30 symbol=Origin_SSO3_TailDtor_baa30 status=cleaned name=Origin_SSO3_TailDtor_baa30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_baa30(u8* s) { OriginSSO3_TailDtorImpl<0xA8, 0x88, 0x68, Origin_SSO3_Dtor_a7380>(s); }

// @decomp va=0x1410bab80 symbol=Origin_SSO3_TailDtor_bab80 status=cleaned name=Origin_SSO3_TailDtor_bab80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_bab80(u8* s) { OriginSSO3_TailDtorImpl<0xA8, 0x88, 0x68, Origin_SSO2_Dtor_bbe30>(s); }

// @decomp va=0x1410bacd0 symbol=Origin_SSO3_TailDtor_bacd0 status=cleaned name=Origin_SSO3_TailDtor_bacd0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_bacd0(u8* s) { OriginSSO3_TailDtorImpl<0x150, 0x130, 0x110, Origin_SSO8_Dtor>(s); }

// @decomp va=0x1410bad90 symbol=Origin_SSO3_TailDtor_bad90 status=cleaned name=Origin_SSO3_TailDtor_bad90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_bad90(u8* s) { OriginSSO3_TailDtorImpl<0x90, 0x70, 0x50, Origin_SSO2_Dtor_a7c40>(s); }

// @decomp va=0x1410baed0 symbol=Origin_SSO3_TailDtor_baed0 status=cleaned name=Origin_SSO3_TailDtor_baed0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_baed0(u8* s) { OriginSSO3_TailDtorImpl<0xA8, 0x88, 0x68, Origin_SSO3_Dtor_a7a70>(s); }

// @decomp va=0x1410baf90 symbol=Origin_SSO3_TailDtor_baf90 status=cleaned name=Origin_SSO3_TailDtor_baf90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_TailDtor_baf90(u8* s) { OriginSSO3_TailDtorImpl<0xD0, 0xB0, 0x90, Origin_SSO4_Dtor_bc260>(s); }

// @decomp va=0x1410ba9a0 symbol=Origin_SSO3_CallDtor_ba9a0 status=cleaned name=Origin_SSO3_CallDtor_ba9a0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_CallDtor_ba9a0(u8* s) { OriginSSO3_CallDtorImpl<0x58, 0x38, 0x18, Origin_DestroyElem_1410D1DE0>(s); }

// @decomp va=0x1410bac40 symbol=Origin_SSO3_CallDtor_bac40 status=cleaned name=Origin_SSO3_CallDtor_bac40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_CallDtor_bac40(u8* s) { OriginSSO3_CallDtorImpl<0x58, 0x38, 0x18, Origin_DestroyElem_1410D21A0>(s); }

// @decomp va=0x1410bae40 symbol=Origin_SSO3_CallDtor_bae40 status=cleaned name=Origin_SSO3_CallDtor_bae40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_CallDtor_bae40(u8* s) { OriginSSO3_CallDtorImpl<0x58, 0x38, 0x18, Origin_DestroyElem_1410D2140>(s); }

// @decomp va=0x1410bb050 symbol=Origin_SSO3_CallDtor_bb050 status=cleaned name=Origin_SSO3_CallDtor_bb050 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3_CallDtor_bb050(u8* s) { OriginSSO3_CallDtorImpl<0x58, 0x38, 0x18, Origin_DestroyElem_1410D1FD0>(s); }

// ---------------------------------------------------------------------------
// Pass 2: Additional Origin SDK destructors & factories
// ---------------------------------------------------------------------------

struct OriginVFunc2Guard
{
    IOriginVFunc2* _p;
    FORCEINLINE ~OriginVFunc2Guard() noexcept
    {
        if (_p)
            _p->V02();
    }
};

struct OriginMtxUnlockCallGuard
{
    void* _mtx;
    s32* _out;
    FORCEINLINE ~OriginMtxUnlockCallGuard() noexcept
    {
        *_out = Origin_MtxUnlock_1411590E0(_mtx);
    }
};

struct OriginThrowSysErrGuard
{
    s32 _err;
    FORCEINLINE ~OriginThrowSysErrGuard() noexcept
    {
        Origin_ThrowSysErr_141158BA8(_err);
    }
};

static DECOMP_FORCEINLINE void Origin_UnlockWithCheck(void* mtx)
{
    s32 r;
    { OriginMtxUnlockCallGuard g{ mtx, &r }; }
    if (r != 0)
    {
        OriginThrowSysErrGuard g{ r };
    }
}

template <void (*Erase)(void*, void*, void*, void*)>
struct OriginClearListGuard
{
    void* _list;
    void* _out;
    void* _first;
    void* _last;
    FORCEINLINE ~OriginClearListGuard() noexcept
    {
        Erase(_list, _out, _first, _last);
    }
};

struct OriginMtxInitGuard
{
    void* _mtx;
    FORCEINLINE ~OriginMtxInitGuard() noexcept
    {
        Origin_MtxInit(_mtx, 0x102);
    }
};

struct OriginMtxScopeCleanup
{
    void* _mtx;
    FORCEINLINE ~OriginMtxScopeCleanup() noexcept
    {
        Origin_SyncCleanup_141158FCC(_mtx);
    }
};

// @decomp va=0x1410a6fc0 symbol=Origin_PtrVFunc2_Dtor status=cleaned name=Origin_PtrVFunc2_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_PtrVFunc2_Dtor(IOriginVFunc2** self)
{
    OriginVFunc2Guard g{ *self };
}

// @decomp va=0x1410a7760 symbol=Origin_LockGuard_Dtor status=cleaned name=Origin_LockGuard_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LockGuard_Dtor(void** self)
{
    Origin_UnlockWithCheck(*self);
}

// @decomp va=0x1410a7810 symbol=Origin_UniqueLock_Dtor status=cleaned name=Origin_UniqueLock_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_UniqueLock_Dtor(OriginLockFlag* self)
{
    if (self->_locked)
    {
        Origin_UnlockWithCheck(self->_mtx);
    }
}

// @decomp va=0x1410a7650 symbol=Origin_Tree_Dtor status=cleaned name=Origin_Tree_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_Tree_Dtor(void** self)
{
    { OriginCallGuard g{ Origin_ClearTree_1410B1C00, self }; }
    { OriginCallGuard g{ OriginFree_1410E8670, *self }; }
    *self = nullptr;
}

// @decomp va=0x1410a7790 symbol=Origin_List_Dtor_a7790 status=cleaned name=Origin_List_Dtor_a7790 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_List_Dtor_a7790(void*** self)
{
    void* tmp;
    void** node = *self;
    { OriginClearListGuard<Origin_ClearList_1410B1DE0> g{ self, &tmp, *node, node }; }
    { OriginCallGuard g{ OriginFree_1410E8670, *self }; }
}

// @decomp va=0x1410a77d0 symbol=Origin_List_Dtor_a77d0 status=cleaned name=Origin_List_Dtor_a77d0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_List_Dtor_a77d0(void*** self)
{
    void* tmp;
    void** node = *self;
    { OriginClearListGuard<Origin_ClearList_1410B1F70> g{ self, &tmp, *node, node }; }
    { OriginCallGuard g{ OriginFree_1410E8670, *self }; }
}

// @decomp va=0x1410bb970 symbol=Origin_PodVec_Dtor status=cleaned name=Origin_PodVec_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_PodVec_Dtor(OriginVecRaw* self)
{
    if (self->_first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_first }; }
        self->_first = nullptr;
        self->_last = nullptr;
        self->_end = nullptr;
    }
}

// @decomp va=0x1410bc220 symbol=Origin_BasePodVec_Dtor status=cleaned name=Origin_BasePodVec_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_BasePodVec_Dtor(OriginEventHandlerRaw* self)
{
    self->_vft0 = &g_OriginVft_Base0_1412AC370;
    if (self->_vec0._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vec0._first }; }
        self->_vec0._first = nullptr;
        self->_vec0._last = nullptr;
        self->_vec0._end = nullptr;
    }
}

// @decomp va=0x1410a7c40 symbol=Origin_SSO2_Dtor_a7c40 status=cleaned name=Origin_SSO2_Dtor_a7c40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO2_Dtor_a7c40(u8* s)
{
    OriginSSO_DtorAt(s, 0x20);
    OriginSSO_DtorAt(s, 0x00);
}

// @decomp va=0x1410bbe30 symbol=Origin_SSO2_Dtor_bbe30 status=cleaned name=Origin_SSO2_Dtor_bbe30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO2_Dtor_bbe30(u8* s)
{
    OriginSSO_DtorAt(s, 0x28);
    OriginSSO_DtorAt(s, 0x08);
}

// @decomp va=0x1410a75a0 symbol=Origin_CondMtxWrap_Dtor status=cleaned name=Origin_CondMtxWrap_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_CondMtxWrap_Dtor(OriginCondMtxWrap* self)
{
    if (self->_ptr20)
    {
        OriginCall2Guard g{ Origin_DeleteSized_14117FCF0, self->_ptr20, 8 };
    }
    self->_vft = &g_OriginVft_CondWrap_1412A72D8;
    void* cond = self->_cond;
    void* mtx = self->_mtx;
    Origin_UnlockWithCheck(mtx);
    { OriginCallGuard g{ Origin_MtxDestroyRaw_141158F84, mtx }; }
    { OriginCallGuard g{ Origin_CondDestroyRaw_14115FEE8, cond }; }
}

// @decomp va=0x1410bc500 symbol=Origin_EventEnumPod_vfunc0 status=cleaned name=Origin_EventEnumPod_vfunc0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* Origin_EventEnumPod_vfunc0(OriginEnumPodRaw* self, u32 flags)
{
    if (self->_vec18._first)
    {
        { OriginCallGuard g{ OriginFree_1410E8670, self->_vec18._first }; }
        self->_vec18._first = nullptr;
        self->_vec18._last = nullptr;
        self->_vec18._end = nullptr;
    }
    self->_vft = &g_OriginVft_EnumBase_1412A73B0;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            { OriginCallGuard g{ OriginFree_1410E8670, self }; }
            return self;
        }
        { OriginCall2Guard g{ Origin_FreeSized_1401B3280, self, 0x38 }; }
    }
    return self;
}

// @decomp va=0x1410a7860 symbol=Origin_SSOVec_Dtor status=cleaned name=Origin_SSOVec_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSOVec_Dtor(OriginVecRaw* self)
{
    u8* cur = self->_first;
    if (cur)
    {
        u8* end = self->_last;
        if (cur != end)
        {
            do
            {
                OriginSSO_DtorAt(cur, 0);
                cur += 0x20;
            } while (cur != end);
            cur = self->_first;
        }
        { OriginCallGuard g{ OriginFree_1410E8670, cur }; }
        self->_first = nullptr;
        self->_last = nullptr;
        self->_end = nullptr;
    }
}

// @decomp va=0x1410bc260 symbol=Origin_SSO4_Dtor_bc260 status=cleaned name=Origin_SSO4_Dtor_bc260 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO4_Dtor_bc260(u8* s) { OriginSSO4_DtorImpl<0x70, 0x40, 0x20, 0x00>(s); }

// --- Pass 2 Cluster Prototypes ---

#define DEFINE_RB_HEAD_ALLOC(SYM, SZ) \
extern "C" DECOMP_NOINLINE OriginRBHeadNode* SYM(void* self) \
{ \
    OriginRBHeadNode* p = static_cast<OriginRBHeadNode*>(Origin_AllocMem_1410E8660(SZ)); \
    try \
    { \
        p->_left = p; \
        p->_parent = p; \
        p->_right = p; \
    } \
    catch (...) \
    { \
        SQ_DeallocThunk_b1dd0(self, p, 1); \
        throw; \
    } \
    p->_color = 1; \
    p->_isNil = 1; \
    return p; \
}

#define DEFINE_RB_NODE_ALLOC(SYM, SZ) \
extern "C" DECOMP_NOINLINE OriginRBHeadNode* SYM(OriginRBHeadNode** self) \
{ \
    OriginRBHeadNode* p = static_cast<OriginRBHeadNode*>(Origin_AllocMem_1410E8660(SZ)); \
    try \
    { \
        p->_left = *self; \
        p->_parent = *self; \
        p->_right = *self; \
    } \
    catch (...) \
    { \
        SQ_DeallocThunk_b1dd0(self, p, 1); \
        throw; \
    } \
    return p; \
}

// @decomp va=0x1410b0fd0 symbol=Origin_RBHeadAlloc_40 status=cleaned name=Origin_RBHeadAlloc_40 subsys=squirrel_vm
DEFINE_RB_HEAD_ALLOC(Origin_RBHeadAlloc_40, 0x40)

// @decomp va=0x1410b1010 symbol=Origin_RBHeadAlloc_30 status=cleaned name=Origin_RBHeadAlloc_30 subsys=squirrel_vm
DEFINE_RB_HEAD_ALLOC(Origin_RBHeadAlloc_30, 0x30)

// @decomp va=0x1410b1050 symbol=Origin_RBNodeAlloc_40 status=cleaned name=Origin_RBNodeAlloc_40 subsys=squirrel_vm
DEFINE_RB_NODE_ALLOC(Origin_RBNodeAlloc_40, 0x40)

// @decomp va=0x1410b1090 symbol=Origin_RBNodeAlloc_30 status=cleaned name=Origin_RBNodeAlloc_30 subsys=squirrel_vm
DEFINE_RB_NODE_ALLOC(Origin_RBNodeAlloc_30, 0x30)

// ---------------------------------------------------------------------------
// Squirrel VM stack, table, memory, compiler, and Origin helper operations
// ---------------------------------------------------------------------------

struct SQRefCounted
{
    virtual void V00() noexcept = 0;
    virtual void Release() noexcept = 0; // +0x08
    u32 _uiRef;                          // +0x08
};

struct SQObjSlot
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        u32 _uInt;
        f32 _fFloat;
        SQRefCounted* _pRef;
        void* _pPtr;
        u64 _u64;
    };
};

struct SQSharedStateRaw
{
    u8 _pad00[0x40E8];
    SQObjSlot _constTable; // +0x40E8
};

struct SQVMState
{
    u8 _pad00[0x18];
    s32 _allocTag;               // +0x18
    u8 _pad1C[0x44];
    SQSharedStateRaw* _shared;   // +0x60
    u8 _pad68[0x10];
    u32 _top;                    // +0x78
    u32 _pad7C;
    void* _f80;                  // +0x80
    SQObjSlot* _stack;           // +0x88
    u8 _pad90[0x10];
    SQObjSlot* _callVars;        // +0xA0
    u32 _callVarTop;             // +0xA8
    u8 _padAC[0x34];
    SQObjSlot _roottable;        // +0xE0
};

struct IMemAllocSQ
{
    virtual void V00() noexcept = 0;
    virtual void V01() noexcept = 0;
    virtual void V02() noexcept = 0;
    virtual void* Realloc(void* p, u64 size) noexcept = 0; // +0x18
    virtual void V04() noexcept = 0;
    virtual void Free(void* p) noexcept = 0;               // +0x28
};

struct ISQVMRelease
{
    virtual void Destroy(u32 flags) noexcept = 0;          // +0x00
    u8 _pad08[0x10];
    s32 _allocTag;                                         // +0x18
};

struct SQHashSlot
{
    void* key;
    void* val;
};

struct OriginRBNodeKey
{
    OriginRBNodeKey* _left;
    OriginRBNodeKey* _parent;
    OriginRBNodeKey* _right;
    u8 _color;
    u8 _isNil;
    u8 _pad1A[6];
    s64 _key;
};

struct OriginRBTreeWrap
{
    void* _alloc;
    OriginRBNodeKey* _head;
};

struct OriginSSOTableWrap
{
    u8 _pad00[0x4C0];
    OriginSSOString* _entries;
};

struct OriginLSXEventRaw
{
    u8 _pad00[0xD8];
    u64 _timerHandle; // +0xD8
    u8 _padE0[0xA8];
    s64 _deadline;    // +0x188
    void* _pManager;  // +0x190
};

struct SQLocalEntry24
{
    u32 _type;
    u32 _pad04;
    void* _ptr;
    s32 _pos;
    u32 _pad14;
};
static_assert(sizeof(SQLocalEntry24) == 0x18, "SQLocalEntry24 size");

struct SQFuncStateLocalTable
{
    SQLocalEntry24 _entries[256]; // +0x0000..+0x17FF
    s32 _count;                   // +0x1800
};

struct SQGeneratorRaw
{
    void* _vft;
    s32 _uiRef;
    u8 _pad0C[0x1C];
    SQObjSlot _closure; // +0x28
};

struct SQCompilerSharedRaw
{
    u8 _pad00[0x4430];
    s32 _allocTag; // +0x4430
};

struct SQCompilerRaw
{
    u8 _pad00[0x4510];
    SQCompilerSharedRaw* _shared; // +0x4510
    u8 _pad4518[0x08];
    void** _fsStack;              // +0x4520
    u32 _fsDepth;                 // +0x4528
};

extern "C" {
    extern SQHashSlot g_SQVMHashSlots[8192];
    extern s64 g_SQTotalMem;
    extern s64 g_SQTagMem[64];
    extern IMemAllocSQ* g_pSQMemAlloc;
    extern s64 g_SQGlobalBufSize;
    extern void* g_SQGlobalBufPtr;
    extern void* g_pSQGenSerializeVft;

    IMemAllocSQ* SQ_GetMemAlloc();
    void SQVM_DestructRaw(void* self);
    void SQ_FreeSizedMem(void* p, u64 size);
    s32 SQ_StdFormat(void* vm, void* fmtSpec, s32 idx, s32* outLen, char** outPtr);
    s64 Origin_GetTimeTicksRaw();
    u64 Origin_ScheduleEventRaw(void* mgr, void* ev, s32 flags);
    void SQGen_SerializeBase(void* dst, void* src, void* ctx, s32 flags);
    void SQObj_SerializeField(SQObjSlot* dst, SQObjSlot* src, void* ctx, s32 flags);
    void SQFuncState_DtorRaw(void* fs);
    bool SQTable_GetSlot(void* tbl, const void* key, SQObjSlot* outVal);
    void SQTable_NewSlotRaw(void* tbl, const void* key, const SQObjSlot* val);
}

// @decomp va=0x141098c90 symbol=SQObj_ClearToNull40000 status=cleaned name=SQObj_ClearToNull40000 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQObj_ClearToNull40000(SQObjSlot* obj)
{
    u32 oldType = obj->_type;
    obj->_type = 0x40000u;
    if (oldType & 0x08000000u)
    {
        if (--obj->_pRef->_uiRef == 0)
        {
            obj->_pRef->Release();
        }
    }
}

// ---------------------------------------------------------------------------
// Origin SDK FH3 destructors, copy constructors, and RB-tree/deque helpers
// ---------------------------------------------------------------------------

void* Origin_RBNodeAlloc30_Ext(void* tree);
void* Origin_RBNodeAlloc40_Ext(void* tree);
void Origin_CancelEventTimer_1410A9220(void* mgr, void** outRef, u64 handle);
void Origin_DestroyReqBase7160_1410A7160(void* p);
void Origin_SDK_Shutdown(void* p);
void Origin_SDK_Disconnect(void* p);
void Origin_SDK_CleanupGlobal();
void Origin_SDK_DestroySSOVec(void* p);
void Origin_SDK_ClearMap340(void* p);
void Origin_SDK_DestroyDeque(void* p);
void Origin_SDK_DestroyObj1B0(void* p);
void Origin_SDK_DestroyObjE0(void* p);
void Origin_SDK_ClearList18(void* list, void* outIt, void* first, void* last);
void Origin_SDK_ClearList08(void* list, void* outIt, void* first, void* last);
void Origin_Terminate();

extern "C" {
    extern void* g_OriginVft_LSXEventDerived_1412A74E8;
    extern void* g_OriginVft_LSXEventBase_1412A73B0;
    extern void* g_pOriginSDKInstance;
}

struct OriginV2CallGuard
{
    IOriginVFunc2* _p;
    FORCEINLINE ~OriginV2CallGuard() noexcept
    {
        _p->V02();
    }
};

struct OriginCall3Guard
{
    void (*_fn)(void*, void**, u64);
    void* _a;
    void** _b;
    u64 _c;
    FORCEINLINE ~OriginCall3Guard() noexcept
    {
        _fn(_a, _b, _c);
    }
};

struct OriginCall0Guard
{
    void (*_fn)();
    FORCEINLINE ~OriginCall0Guard() noexcept
    {
        _fn();
    }
};

void* Origin_MemcpyRaw2(void* dst, const void* src, u64 n);
struct OriginClearListFnGuard
{
    void (*_fn)(void*, void*, void*, void*);
    void* _list;
    void* _outIt;
    void* _first;
    void* _last;
    FORCEINLINE ~OriginClearListFnGuard() noexcept
    {
        _fn(_list, _outIt, _first, _last);
    }
};

// @decomp va=0x1410b1220 symbol=Origin_RBNodeV2_Free status=cleaned name=Origin_RBNodeV2_Free subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_RBNodeV2_Free(void* unused, u8* node)
{
    (void)unused;
    IOriginVFunc2* obj = *reinterpret_cast<IOriginVFunc2**>(node + 0x28);
    if (obj)
    {
        OriginV2CallGuard g{ obj };
    }
    { OriginCallGuard g{ OriginFree_1410E8670, node }; }
}

struct OriginStruct4SSO_b92a0
{
    OriginStlW5J::OriginStr _s00;
    OriginStlW5J::OriginStr _s20;
    OriginStlW5J::OriginStr _s40;
    u8 _b60;
    u8 _pad61[7];
    u64 _f68;
    OriginStlW5J::OriginStr _s70;
    DECOMP_NOINLINE OriginStruct4SSO_b92a0(const OriginStruct4SSO_b92a0& o);
};

// @decomp va=0x1410b92a0 symbol=??0OriginStruct4SSO_b92a0@@QEAA@AEBU0@@Z status=cleaned name=OriginStruct4SSO_b92a0::OriginStruct4SSO_b92a0 subsys=squirrel_vm
DECOMP_NOINLINE OriginStruct4SSO_b92a0::OriginStruct4SSO_b92a0(const OriginStruct4SSO_b92a0& o)
    : _s00(o._s00)
    , _s20(o._s20)
    , _s40(o._s40)
    , _b60(o._b60)
    , _f68(o._f68)
    , _s70(o._s70)
{
}

struct OriginStruct2SSO_b9160
{
    u32 _f00;
    u32 _pad04;
    OriginStlW5J::OriginStr _s08;
    OriginStlW5J::OriginStr _s28;
    u32 _f48;
    u32 _f4C;
    u32 _f50;
    u32 _pad54;
    u64 _f58;
    u32 _f60;
    u32 _f64;
    DECOMP_NOINLINE OriginStruct2SSO_b9160(const OriginStruct2SSO_b9160& o);
};

// @decomp va=0x1410b9160 symbol=??0OriginStruct2SSO_b9160@@QEAA@AEBU0@@Z status=cleaned name=OriginStruct2SSO_b9160::OriginStruct2SSO_b9160 subsys=squirrel_vm
DECOMP_NOINLINE OriginStruct2SSO_b9160::OriginStruct2SSO_b9160(const OriginStruct2SSO_b9160& o)
    : _f00(o._f00)
    , _s08(o._s08)
    , _s28(o._s28)
    , _f48(o._f48)
    , _f4C(o._f4C)
    , _f50(o._f50)
    , _f58(o._f58)
    , _f60(o._f60)
    , _f64(o._f64)
{
}

struct OriginStruct8SSO_b91e0
{
    u64 _f00;
    u32 _f08;
    u32 _pad0C;
    OriginStlW5J::OriginStr _s10;
    OriginStlW5J::OriginStr _s30;
    OriginStlW5J::OriginStr _s50;
    OriginStlW5J::OriginStr _s70;
    OriginStlW5J::OriginStr _s90;
    OriginStlW5J::OriginStr _sB0;
    OriginStlW5J::OriginStr _sD0;
    OriginStlW5J::OriginStr _sF0;
    DECOMP_NOINLINE OriginStruct8SSO_b91e0(const OriginStruct8SSO_b91e0& o);
};

// @decomp va=0x1410b91e0 symbol=??0OriginStruct8SSO_b91e0@@QEAA@AEBU0@@Z status=cleaned name=OriginStruct8SSO_b91e0::OriginStruct8SSO_b91e0 subsys=squirrel_vm
DECOMP_NOINLINE OriginStruct8SSO_b91e0::OriginStruct8SSO_b91e0(const OriginStruct8SSO_b91e0& o)
    : _f00(o._f00)
    , _f08(o._f08)
    , _s10(o._s10)
    , _s30(o._s30)
    , _s50(o._s50)
    , _s70(o._s70)
    , _s90(o._s90)
    , _sB0(o._sB0)
    , _sD0(o._sD0)
    , _sF0(o._sF0)
{
}

static FORCEINLINE void DestroyOriginString(OriginSSOString* s) noexcept
{
    if (s->_cap >= 0x10)
    {
        OriginFree_1410E8670(s->_ptr);
    }
    s->_size = 0;
    s->_cap = 0xF;
    s->_buf[0] = '\0';
}

// @decomp va=0x1410a5550 symbol=Origin_AllocDestroySSO status=cleaned name=Origin_AllocDestroySSO subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_AllocDestroySSO(void* unused, OriginSSOString* s)
{
    (void)unused;
    DestroyOriginString(s);
}

// @decomp va=0x1410a7ca0 symbol=Origin_SSOVec28_Dtor status=cleaned name=Origin_SSOVec28_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSOVec28_Dtor(OriginVecRaw* self)
{
    u8* cur = self->_first;
    if (cur != nullptr)
    {
        u8* end = self->_last;
        if (cur != end)
        {
            do
            {
                OriginSSO_DtorAt(cur, 0);
                cur += 0x28;
            } while (cur != end);
            cur = self->_first;
        }
        { OriginCallGuard g{ OriginFree_1410E8670, cur }; }
        self->_first = nullptr;
        self->_last = nullptr;
        self->_end = nullptr;
    }
}

// @decomp va=0x1410a7f20 symbol=Origin_LSXEvent_vfunc0 status=cleaned name=LSXEvent::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u8* Origin_LSXEvent_vfunc0(u8* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = &g_OriginVft_LSXEventDerived_1412A74E8;
    void* tmpRef;
    { OriginCall3Guard g{ Origin_CancelEventTimer_1410A9220, *reinterpret_cast<void**>(self + 0x190), &tmpRef, *reinterpret_cast<u64*>(self + 0xD8) }; }
    if (tmpRef != nullptr)
    {
        OriginV2CallGuard g{ static_cast<IOriginVFunc2*>(tmpRef) };
    }
    { OriginCallGuard g{ Origin_SyncCleanup_14115FF24, self + 0x138 }; }
    { OriginCallGuard g{ Origin_SyncCleanup_141158FCC, self + 0xE8 }; }
    { OriginCallGuard g{ Origin_DestroyReqBase7160_1410A7160, self + 0x10 }; }
    *reinterpret_cast<void**>(self) = &g_OriginVft_LSXEventBase_1412A73B0;
    if (flags & 1u)
    {
        if (!(flags & 4u))
        {
            { OriginCallGuard g{ OriginFree_1410E8670, self }; }
            return self;
        }
        { OriginCall2Guard g{ Origin_FreeSized_1401B3280, self, 0x1A0 }; }
    }
    return self;
}

// @decomp va=0x1410a74b0 symbol=Origin_SSO3Vec28_Dtor status=cleaned name=Origin_SSO3Vec28_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO3Vec28_Dtor(u8* self)
{
    OriginSSO_DtorAt(self, 0x58);
    OriginSSO_DtorAt(self, 0x38);
    OriginSSO_DtorAt(self, 0x18);
    OriginVecRaw* vec = reinterpret_cast<OriginVecRaw*>(self);
    u8* cur = vec->_first;
    if (cur != nullptr)
    {
        u8* end = vec->_last;
        if (cur != end)
        {
            do
            {
                OriginSSO_DtorAt(cur, 0);
                cur += 0x28;
            } while (cur != end);
            cur = vec->_first;
        }
        { OriginCallGuard g{ OriginFree_1410E8670, cur }; }
        vec->_first = nullptr;
        vec->_last = nullptr;
        vec->_end = nullptr;
    }
}

// @decomp va=0x1410a7930 symbol=Origin_SSO7_Dtor status=cleaned name=Origin_SSO7_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO7_Dtor(u8* self)
{
    OriginSSO_DtorAt(self, 0xC0);
    OriginSSO_DtorAt(self, 0xA0);
    OriginSSO_DtorAt(self, 0x80);
    OriginSSO_DtorAt(self, 0x60);
    OriginSSO_DtorAt(self, 0x40);
    OriginSSO_DtorAt(self, 0x20);
    OriginSSO_DtorAt(self, 0x00);
}

// @decomp va=0x1410bbec0 symbol=Origin_SSO8_Dtor status=cleaned name=Origin_SSO8_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO8_Dtor(u8* self)
{
    OriginSSO_DtorAt(self, 0xF0);
    OriginSSO_DtorAt(self, 0xD0);
    OriginSSO_DtorAt(self, 0xB0);
    OriginSSO_DtorAt(self, 0x90);
    OriginSSO_DtorAt(self, 0x70);
    OriginSSO_DtorAt(self, 0x50);
    OriginSSO_DtorAt(self, 0x30);
    OriginSSO_DtorAt(self, 0x10);
}

// @decomp va=0x1410bc040 symbol=Origin_SSO9_Dtor status=cleaned name=Origin_SSO9_Dtor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_SSO9_Dtor(u8* self)
{
    OriginSSO_DtorAt(self, 0x118);
    OriginSSO_DtorAt(self, 0xF8);
    OriginSSO_DtorAt(self, 0xD8);
    OriginSSO_DtorAt(self, 0xB8);
    OriginSSO_DtorAt(self, 0x98);
    OriginSSO_DtorAt(self, 0x70);
    OriginSSO_DtorAt(self, 0x50);
    OriginSSO_DtorAt(self, 0x30);
    OriginSSO_DtorAt(self, 0x10);
}

void Origin_SDK_PostEvent_1410AB720(void* p);
void Origin_SDK_StopWorker_1410A9790(void* p);
bool Origin_SDK_StartThread_1410E8C80(void* p);
const char* Origin_GetErrStr_SDK_1410E8530(u32 err);
s32 Origin_LogErr_SDK_1410E8560(u32 err, const char* msg, const char* file, s32 line, const char* func);

extern "C" {
    extern s32 g_OriginSDKLineBase_1417100C8;
    extern const char g_szOriginSDKFile_1412A73D0[];
    extern const char g_szOriginSDKFunc_1412A7A78[];
}

extern "C" s32 Origin_MtxUnlock_Noexcept_1411590E0(void* mtx) noexcept;

struct OriginMtxLockGuardNoexcept
{
    void* _mtx;
    FORCEINLINE OriginMtxLockGuardNoexcept(void* mtx) : _mtx(mtx)
    {
        s32 r = Origin_MtxLock_141159080(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_141158BA8(r);
    }
    FORCEINLINE ~OriginMtxLockGuardNoexcept() noexcept
    {
        s32 r = Origin_MtxUnlock_Noexcept_1411590E0(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_141158BA8(r);
    }
};

// @decomp va=0x1410b0d70 symbol=?Origin_SDK_Reconnect_Cpp@@YAHPEAE@Z status=cleaned name=Origin_SDK_Reconnect_Cpp subsys=squirrel_vm
DECOMP_NOINLINE s32 Origin_SDK_Reconnect_Cpp(u8* self)
{
    {
        OriginMtxLockGuardNoexcept lock(self + 0x90);
        Origin_SDK_PostEvent_1410AB720(self);
    }
    Origin_SDK_StopWorker_1410A9790(self);
    if (!Origin_SDK_StartThread_1410E8C80(self + 0x1B0))
    {
        return Origin_LogErr_SDK_1410E8560(0xA0020000u, Origin_GetErrStr_SDK_1410E8530(0xA0020000u), g_szOriginSDKFile_1412A73D0, g_OriginSDKLineBase_1417100C8 + 0x0D, g_szOriginSDKFunc_1412A7A78);
    }
    return 0;
}

// ============================================================================
// Origin SDK STL uninitialized_copy / vector copy / vector emplace_back
// ============================================================================

#include <new>
#include <intrin.h>

void Origin_SSOCopyFn(void* dst, const void* src);
void Origin_DestroyRangeStub(void* first, void* last, void* al);
[[noreturn]] void Origin_ThrowVecLengthErr();
void* Origin_Buynode40_1410B1050(void* tree);
void* Origin_Buynode30_1410B1090(void* tree);

struct OriginUnwindBase
{
    FORCEINLINE OriginUnwindBase() noexcept {}
    ~OriginUnwindBase() noexcept;
};

struct OriginSSOVal : OriginUnwindBase
{
    u8 _data[0x20];
    FORCEINLINE OriginSSOVal() noexcept
    {
        *reinterpret_cast<u64*>(_data + 0x10) = 0;
        *reinterpret_cast<u64*>(_data + 0x18) = 0xF;
        _data[0] = 0;
    }
    FORCEINLINE OriginSSOVal(const OriginSSOVal& o)
    {
        Origin_SSOCopyFn(this, &o);
    }
    FORCEINLINE ~OriginSSOVal() noexcept
    {
        if (*reinterpret_cast<u64*>(_data + 0x18) >= 0x10)
            OriginFree_1410E8670(*reinterpret_cast<void**>(_data));
        *reinterpret_cast<u64*>(_data + 0x10) = 0;
        *reinterpret_cast<u64*>(_data + 0x18) = 0xF;
        _data[0] = 0;
    }
};

// ============================================================================
// Origin SDK Core C++ Methods (FH3)
// ============================================================================

extern "C" {
    extern s32 g_OriginSDKInstCount;
    extern s32* g_pOriginSDKCurrent;
    extern s32* g_OriginSDKInstTable[16];
    extern s32 g_OriginSDKStartupLine;
    extern const char g_szOriginStartupFile[];
    extern const char g_szOriginStartupFunc[];
    extern s32 g_OriginSDKShutdownLine;
    extern const char g_szOriginShutdownFile[];
    extern const char g_szOriginShutdownFunc[];
    extern s32 g_OriginSDKReleaseLine;
    extern const char g_szOriginReleaseFile[];
    extern const char g_szOriginReleaseFunc[];
}

struct OriginSDKInner
{
    OriginSDKInner();
};

struct OriginSDKObj : OriginSDKInner
{
    u8 _data[0x4D8];
    FORCEINLINE OriginSDKObj()
    {
        memset(this, 0, 0x4D8);
        ::new (static_cast<void*>(this)) OriginSDKInner();
    }
};
struct OriginStruct88 : OriginUnwindBase
{
    OriginStlW5J::OriginStr s0;
    u32 u20;
    u32 u24;
    OriginStlW5J::OriginStr s28;
    OriginStlW5J::OriginStr s48;
    OriginStlW5J::OriginStr s68;
};

#pragma optimize("s", on)
// @decomp va=0x1410b4400 symbol=?UninitCopy_Struct88@@YAPEAUOriginStruct88@@PEAU1@00PEAX@Z status=cleaned name=UninitCopy_Struct88 subsys=squirrel_vm
DECOMP_NOINLINE OriginStruct88* UninitCopy_Struct88(OriginStruct88* first, OriginStruct88* last, OriginStruct88* dest, void* al)
{
    OriginStruct88* orig = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (static_cast<void*>(dest)) OriginStruct88(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRangeStub(orig, dest, al);
        throw;
    }
    return dest;
}

#pragma optimize("", on)

void Origin_AllocConstruct50_1410D22C0(void* al, void* dst, const void* src);
struct OriginStruct50 { u8 _data[0x50]; };

// @decomp va=0x1410b47c0 symbol=?UninitCopy_Struct50_Al@@YAPEAUOriginStruct50@@PEAU1@00PEAX@Z status=cleaned name=UninitCopy_Struct50_Al subsys=squirrel_vm
DECOMP_NOINLINE OriginStruct50* UninitCopy_Struct50_Al(OriginStruct50* first, OriginStruct50* last, OriginStruct50* dest, void* al)
{
    OriginStruct50* orig = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            Origin_AllocConstruct50_1410D22C0(al, dest, first);
        }
    }
    catch (...)
    {
        Origin_DestroyRangeStub(orig, dest, al);
        throw;
    }
    return dest;
}

// @decomp va=0x1410a54f0 symbol=?UninitDefaultFillN_SSO@@YAPEAUOriginSSOVal@@PEAU1@_KPEAX@Z status=cleaned name=UninitDefaultFillN_SSO subsys=squirrel_vm
DECOMP_NOINLINE OriginSSOVal* UninitDefaultFillN_SSO(OriginSSOVal* first, u64 count, void* al)
{
    OriginSSOVal* orig = first;
    try
    {
        for (; count > 0; --count, ++first)
        {
            ::new (static_cast<void*>(first)) OriginSSOVal();
        }
    }
    catch (...)
    {
        Origin_DestroyRangeStub(orig, first, al);
        throw;
    }
    return first;
}

struct OriginRBNode40
{
    void* _left;
    void* _parent;
    void* _right;
    u8 _color;
    u8 _isNil;
    u16 _pad;
    u32 _pad2;
    u64 _key;
    u32 _val0;
    u32 _pad3;
    u64 _val1;
    u64 _val2;
};

void Origin_RBDeallocNode(void* tree, void* node);

// @decomp va=0x1410a4340 symbol=?Origin_RBTree_Buynode40@@YAPEAUOriginRBNode40@@PEAX0PEAPEA_KPEAU1@@Z status=cleaned name=Origin_RBTree_Buynode40 subsys=squirrel_vm
DECOMP_NOINLINE OriginRBNode40* Origin_RBTree_Buynode40(void* tree, void* unused1, u64** keyPtr, OriginRBNode40* node)
{
    (void)unused1;
    try
    {
        node = static_cast<OriginRBNode40*>(Origin_Buynode40_1410B1050(tree));
        node->_color = 0;
        node->_isNil = 0;
        node->_key = **keyPtr;
        node->_val0 = 0;
        node->_val1 = 0;
        node->_val2 = 0;
    }
    catch (...)
    {
        Origin_RBDeallocNode(tree, node);
        throw;
    }
    return node;
}

struct OriginRBNode30
{
    void* _left;
    void* _parent;
    void* _right;
    u8 _color;
    u8 _isNil;
    u16 _pad;
    u32 _pad2;
    u64 _key;
    u64 _val;
};

// @decomp va=0x1410a4390 symbol=?Origin_RBTree_Buynode30@@YAPEAUOriginRBNode30@@PEAX0PEAPEA_KPEAU1@@Z status=cleaned name=Origin_RBTree_Buynode30 subsys=squirrel_vm
DECOMP_NOINLINE OriginRBNode30* Origin_RBTree_Buynode30(void* tree, void* unused1, u64** keyPtr, OriginRBNode30* node)
{
    (void)unused1;
    try
    {
        node = static_cast<OriginRBNode30*>(Origin_Buynode30_1410B1090(tree));
        node->_color = 0;
        node->_isNil = 0;
        node->_key = **keyPtr;
        node->_val = 0;
    }
    catch (...)
    {
        Origin_RBDeallocNode(tree, node);
        throw;
    }
    return node;
}

// @decomp va=0x1410b4500 symbol=?UninitCopy_Empty@@YAPEAEPEAE00PEAX@Z status=cleaned name=UninitCopy_Empty subsys=squirrel_vm
DECOMP_NOINLINE u8* UninitCopy_Empty(u8* first, u8* last, u8* dest, void* al)
{
    (void)al;
    try
    {
        for (; first != last; ++dest, ++first)
        {
        }
    }
    catch (...)
    {
        throw;
    }
    return dest;
}

struct OriginPod16 { u64 a; u64 b; };

// @decomp va=0x1410b4570 symbol=?UninitCopy_Pod16@@YAPEAUOriginPod16@@PEAU1@00PEAX@Z status=cleaned name=UninitCopy_Pod16 subsys=squirrel_vm
DECOMP_NOINLINE OriginPod16* UninitCopy_Pod16(OriginPod16* first, OriginPod16* last, OriginPod16* dest, void* al)
{
    (void)al;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            *dest = *first;
        }
    }
    catch (...)
    {
        throw;
    }
    return dest;
}

// ============================================================================
// Origin SDK & Squirrel VM Clean Non-EH Functions
// ============================================================================

struct OriginLSXEventObj
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool v5_IsDone();
    virtual void v6();
    virtual bool v7_IsPending();
    u8 _pad08[0x08];
    u8 _payload[0x180];
    void* _cbCtx;
    s32 (*_pfnCb)(void* ctx, void* payload);
};

extern "C" {
    extern const char g_szLSXEv9File_1412A8720[];
    extern const char g_szLSXEv9Func_1412A86E0[];
    extern const char g_szLSXReq9File[];
    extern const char g_szLSXReq9Func[];
    extern const char g_szAddRefFile[];
    extern const char g_szAddRefFunc[];
    extern s32 g_OriginAddRefLine;
    void Origin_LSXFinish_102(void* req) noexcept;
}

// @decomp va=0x1410a9e30 symbol=Origin_LSXEvent_vfunc9 status=cleaned name=LSXEvent::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 Origin_LSXEvent_vfunc9(OriginLSXEventObj* self)
{
    if (self->v7_IsPending())
    {
        if (self->v5_IsDone())
            return self->_pfnCb(self->_cbCtx, self->_payload);
        return 1;
    }
    return Origin_LogErr_SDK_1410E8560(0u, Origin_GetErrStr_SDK_1410E8530(0u), g_szLSXEv9File_1412A8720, 0x75, g_szLSXEv9Func_1412A86E0);
}

// ============================================================================
// Origin SDK FH3 Constructors, Destructors, RB-Tree, Deque, and Allocator Helpers
// ============================================================================

struct OriginRBNodePtr
{
    OriginRBNodePtr* _left;
    OriginRBNodePtr* _parent;
    OriginRBNodePtr* _right;
    u8 _color;
    u8 _isNil;
    u16 _pad1A;
    u32 _pad1C;
    u64 _key;
    struct IOriginRelease2
    {
        virtual void v0();
        virtual void AddRef();
        virtual void Release();
    }* _val;
};

void Origin_OpDelete_Cpp(void* p, u64 sz);
OriginRBNodePtr* Origin_RBTree_Extract_b1350(void* tree, OriginRBNodePtr* where) noexcept;
void Origin_SSOAssign_b1cf0(void* sso, const char* src, u64 len);
void Origin_SubObj_ea790_Ctor(void* p);
void Origin_SubObj_ea730_Ctor(void* p);
void Origin_SubObj_eacd0_Ctor(void* p);
void Origin_SubObj_ead20_Ctor(void* p);
void Origin_SubObj_eae40_Ctor(void* p);
void Origin_SubObj_ea790_Dtor(void* p) noexcept;
void Origin_SubObj_ea730_Dtor(void* p) noexcept;
void Origin_SubObj_eacd0_Dtor(void* p) noexcept;
void Origin_SubObj_ead20_Dtor(void* p) noexcept;
void Origin_SubObj_eae40_Dtor(void* p) noexcept;

void Origin_MtxDestroy_158fcc(void* p);
void Origin_SSOVec_Dtor_a7860(void* p);
void Origin_Deque340_Dtor_b1c00(void* p);
void Origin_DequeSSO_Dtor_a7680(void* p);
void Origin_LSXConn_Dtor_e8900(void* p);
void Origin_Pipe_Dtor_f93c0(void* p);
void Origin_RBTree_Clear30_b1f70(void* tree, void* outIt, void* first, void* last);
void Origin_RBTree_Clear40_b1de0(void* tree, void* outIt, void* first, void* last);
[[noreturn]] void Origin_Terminate_1c3a14();

extern "C" {
    extern void* g_pOriginGlobalPtr;
}

struct OriginFreeGuardCpp
{
    void* _p;
    FORCEINLINE ~OriginFreeGuardCpp() noexcept
    {
        OriginFree_1410E8670(_p);
    }
};

// @decomp va=0x1410b1260 symbol=?Origin_RBTree_EraseSubtree_POD@@YAXPEAXPEAUOriginRBNodePtr@@@Z status=cleaned name=Origin_RBTree_EraseSubtree_POD subsys=squirrel_vm
DECOMP_NOINLINE void Origin_RBTree_EraseSubtree_POD(void* tree, OriginRBNodePtr* root)
{
    OriginRBNodePtr* prev = root;
    for (OriginRBNodePtr* cur = root; !cur->_isNil; prev = cur)
    {
        Origin_RBTree_EraseSubtree_POD(tree, cur->_right);
        cur = cur->_left;
        { OriginFreeGuardCpp g{ prev }; }
    }
}

struct OriginReleaseGuardCpp
{
    OriginRBNodePtr::IOriginRelease2* _p;
    FORCEINLINE ~OriginReleaseGuardCpp() noexcept
    {
        if (_p)
            _p->Release();
    }
};

// @decomp va=0x1410b12d0 symbol=?Origin_RBTree_EraseSubtree_Ref@@YAXPEAXPEAUOriginRBNodePtr@@@Z status=cleaned name=Origin_RBTree_EraseSubtree_Ref subsys=squirrel_vm
DECOMP_NOINLINE void Origin_RBTree_EraseSubtree_Ref(void* tree, OriginRBNodePtr* root)
{
    OriginRBNodePtr* prev = root;
    for (OriginRBNodePtr* cur = root; !cur->_isNil; prev = cur)
    {
        Origin_RBTree_EraseSubtree_Ref(tree, cur->_right);
        cur = cur->_left;
        { OriginReleaseGuardCpp r{ prev->_val }; }
        { OriginFreeGuardCpp g{ prev }; }
    }
}

// ============================================================================
// Batch 1: Clean Squirrel VM & Origin SDK Plain + FH3 Functions
// ============================================================================

struct SQRefObjB1
{
    virtual void v0() noexcept;
    virtual void Release() noexcept;
    u32 _uiRef;
};

struct SQObjB1
{
    u32 _type;
    u32 _pad;
    union
    {
        s32 nInt;
        f32 fFloat;
        SQRefObjB1* pRef;
        void* pRaw;
        u64 nRaw;
    } _unVal;
};

FORCEINLINE void SQObjB1_Assign(SQObjB1* dst, const SQObjB1* src) noexcept
{
    if (src->_type & 0x08000000u)
        ++src->_unVal.pRef->_uiRef;
    if (dst->_type & 0x08000000u)
    {
        SQRefObjB1* old = dst->_unVal.pRef;
        *dst = *src;
        if (--old->_uiRef == 0)
            old->Release();
    }
    else
    {
        *dst = *src;
    }
}

FORCEINLINE void SQObjB1_AssignNoSrcRef(SQObjB1* dst, const SQObjB1* src) noexcept
{
    if (dst->_type & 0x08000000u)
    {
        SQRefObjB1* old = dst->_unVal.pRef;
        *dst = *src;
        if (--old->_uiRef == 0)
            old->Release();
    }
    else
    {
        *dst = *src;
    }
}

FORCEINLINE void SQObjB1_Release(SQObjB1* o) noexcept
{
    if (o->_type & 0x08000000u)
    {
        if (--o->_unVal.pRef->_uiRef == 0)
            o->_unVal.pRef->Release();
    }
}

struct SQVecB1
{
    s32 _tag;
    u32 _pad04;
    void* _vals;
    u32 _size;
    u32 _allocated;
};

struct SQEntry24B1
{
    u64 q0;
    u64 q1;
    u64 q2;
};

struct SQStackInfosB1
{
    const char* funcname;
    const char* source;
    s32 line;
};

struct SQHashEntry16B1
{
    void* key;
    void* val;
};

extern "C" {
    SQRefObjB1* SQTable_Create_B1(void* ss, s32 initialSize, s32 tag) noexcept;
    SQRefObjB1* SQArray_Create_B1(void* ss, s32 initialSize) noexcept;
    void* SQ_VmRealloc_B1(void* p, u32 oldSize, u32 newSize, s32 tag) noexcept;
    bool SQTable_Get_B1(void* tbl, const SQObjB1* key, SQObjB1* out) noexcept;
    bool SQTable_NewSlot_B1(void* tbl, const SQObjB1* key, const SQObjB1* val) noexcept;
    void SQClosure_CloneBase_B1(void* dst, void* src, void* ctx, s32 flags) noexcept;
    void SQObj_CloneField_B1(void* dst, void* src, void* ctx, s32 flags) noexcept;
    void SQVM_RaiseError_B1(void* vm, const char* fmt, ...) noexcept;
    void* Origin_AllocMem_B1(u64 sz) noexcept;
    void* Origin_Memcpy_B1(void* dst, const void* src, u64 n) noexcept;
    s64 Origin_GetTimeNow_B1() noexcept;
    u64 OriginSDK_RegisterReq_B1(void* sdk, void* req, u64 id) noexcept;
    s32 OriginSDK_Shutdown_B1(void* sdk) noexcept;

    extern const char g_szSQNativeSrc_B1[];
    extern const char g_szSQNativeFunc_B1[];
    extern const char g_szSQAstOverflow_B1[];
    extern const char g_szSQScopeOverflow_B1[];
    extern const char g_szSQLexerCharErr_B1[];
    extern void* g_pSQClosureVt_B1;
    extern SQHashEntry16B1 g_SQPtrHashTable_B1[];
    extern const char g_szSQArgFmtMin_B1[];
    extern const char g_szSQArgFmtExact_B1[];
    extern s32 g_OriginAddRefLine_B1;
    extern s32 g_OriginSDKInstCount_B1;
    extern void* g_OriginSDKInstTable_B1[];
    extern void* g_pOriginSDKActive_B1;
    extern s32 g_OriginRelLine_B1;
    extern const char g_szOriginSdkFile_B1[];
    extern const char g_szOriginAddRefFunc_B1[];
    extern const char g_szOriginRelFunc_B1[];
}

void OriginSDK_Dtor_Cpp(void* sdk);
