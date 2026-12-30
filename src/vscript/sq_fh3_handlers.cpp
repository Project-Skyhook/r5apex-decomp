// @decomp-flags /EHsc /fp:precise
// Origin SDK event enumerator, event handler factory, deque cleanup, and FH3 container helpers

#include "tier0/platform.h"
#include <intrin.h>
#include <new>

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

struct OriginVecRawH
{
    u8* _first;
    u8* _last;
    u8* _end;
};

struct OriginDequeRawH
{
    void* _proxy;
    void** _map;
    u64 _mapsize;
    u64 _myoff;
    u64 _mysize;
};

struct OriginEventHandlerRawH
{
    void* _vft0;
    u64 _f08;
    OriginVecRawH _vec0;
    u8 _pad28[0x10];
    void* _vft38;
    u8 _pad40[0x18];
    u8 _mtx[0x50];
    u8 _deque[0x28];
    OriginVecRawH _vecD0;
    u8 _padE8[0x08];
    OriginVecRawH _vecF0;
};

class IOriginEventHandlerEnumH
{
public:
    virtual void V00() noexcept = 0;
    virtual void V01() noexcept = 0;
    virtual void V02() noexcept = 0;
    virtual void V03() noexcept = 0;
    virtual void V04() noexcept = 0;
    virtual void V05() noexcept = 0;
    virtual void V06() noexcept = 0;
    virtual void V07() noexcept = 0;
    virtual void V08() noexcept = 0;
    virtual void V09() noexcept = 0;
    virtual void V0A() noexcept = 0;
    virtual void V0B() noexcept = 0;
    virtual u64 GetItemCount(const void* ev) noexcept = 0;                      // +0x60
    virtual void CopyItem(const void* ev, u64 idx, void* outItem) noexcept = 0; // +0x68
};

struct OriginEventEnumStateH
{
    void* _vft;                         // +0x00
    u64 _f08;                           // +0x08
    IOriginEventHandlerEnumH* _handler; // +0x10
    u8* _eventsFirst;                   // +0x18
    u8* _eventsLast;                    // +0x20
    u8* _eventsEnd;                     // +0x28
    u64 _totalCount;                    // +0x30
};

// ---------------------------------------------------------------------------
// External symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern const char g_szOriginEventClassesFileH[];
    extern const char g_szOriginEnumReadFuncH[];
    extern void* g_OriginVft_BaseInit0H;
    extern void* g_OriginVft_BaseInit38H;
    extern void* g_OriginVft_Derived0H;
    extern void* g_OriginVft_Derived38H;

    const char* Origin_GetErrStr_H1(u32 err) noexcept;
    const char* Origin_GetErrStr_H2(u32 err) noexcept;
    const char* Origin_GetErrStr_H3(u32 err) noexcept;
    s32 Origin_LogErr_H1(u32 err, const char* msg, const char* file, s32 line, const char* func) noexcept;
    s32 Origin_LogErr_H2(u32 err, const char* msg, const char* file, s32 line, const char* func) noexcept;
    s32 Origin_LogErr_H3(u32 err, const char* msg, const char* file, s32 line, const char* func) noexcept;
    void* Origin_MemsetRaw_H(void* dst, s32 val, u64 n) noexcept;
}

void* Origin_AllocMem_H(u64 size);
void Origin_FreeMem_H(void* p);
void Origin_DestroyElem_H(void* p);
void Origin_DestroyElem_1410D1DE0(void* p);
void Origin_DestroyElem_1410D21A0(void* p);
void Origin_DestroyElem_1410D2140(void* p);
void Origin_DestroyElem_1410D1FD0(void* p);
void Origin_DestroyDeque_H(void* p);
void Origin_DestroyMutex_H(void* p);
void Origin_MtxInit_H(void* mtx, s32 flags);
s32 Origin_MtxLock_H(void* mtx);
s32 Origin_MtxUnlock_H(void* mtx);
void Origin_ThrowSysErr_H(s32 err);
void Origin_CopyElem_H(void* dst, const void* src);
void Origin_DestroyRange_H(void* first, void* last, void* alloc);

struct OriginCallGuardH
{
    void (*_fn)(void*);
    void* _p;
    FORCEINLINE ~OriginCallGuardH() noexcept
    {
        _fn(_p);
    }
};

struct OriginMtxGuardH
{
    void* _mtx;
    FORCEINLINE OriginMtxGuardH(void* mtx) : _mtx(mtx)
    {
        s32 r = Origin_MtxLock_H(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_H(r);
    }
    FORCEINLINE ~OriginMtxGuardH() noexcept
    {
        s32 r = Origin_MtxUnlock_H(_mtx);
        if (r != 0)
            Origin_ThrowSysErr_H(r);
    }
};

struct OriginMtxInitMemberH
{
    u8 _mtx[0x50];
    FORCEINLINE OriginMtxInitMemberH() noexcept
    {
        Origin_MtxInit_H(_mtx, 0x102);
    }
    FORCEINLINE ~OriginMtxInitMemberH() noexcept
    {
        Origin_DestroyMutex_H(_mtx);
    }
};

struct OriginDequeProxyH
{
    void* _mycont;
    void* _myfirstiter;
};

struct OriginDequeBaseH
{
    OriginDequeProxyH* _proxy;
    void** _map;
    u64 _mapsize;
    u64 _myoff;
    u64 _mysize;

    FORCEINLINE OriginDequeBaseH()
        : _proxy(nullptr), _map(nullptr), _mapsize(0), _myoff(0), _mysize(0)
    {
        void* p = Origin_AllocMem_H(0x10);
        _proxy = static_cast<OriginDequeProxyH*>(p);
        *reinterpret_cast<__m128*>(p) = _mm_setzero_ps();
        _proxy->_mycont = this;
    }
    FORCEINLINE ~OriginDequeBaseH() noexcept
    {
        Origin_DestroyDeque_H(this);
    }
};

struct OriginDequeMemberH : OriginDequeBaseH
{
    FORCEINLINE OriginDequeMemberH() : OriginDequeBaseH() {}
    FORCEINLINE ~OriginDequeMemberH() noexcept {}
};

class IOriginHandlerDispatchH
{
public:
    virtual void V00() noexcept = 0;
    virtual void V01() noexcept = 0;
    virtual void V02() noexcept = 0;
    virtual void V03() noexcept = 0;
    virtual void Dispatch(void* arg) noexcept = 0; // +0x20
};

struct OriginEventHandlerBaseFieldsH
{
    void* _vft0;                  // +0x00
    u32 _nState;                  // +0x08
    u32 _pad0C;
    OriginVecRawH _vec0;          // +0x10
    u64 _f28;                     // +0x28
    u64 _f30;                     // +0x30
    void* _vft38;                 // +0x38
    u32 _f40;                     // +0x40
    u32 _pad44;
    void* _f48;                   // +0x48
    u64 _f50;                     // +0x50

    FORCEINLINE OriginEventHandlerBaseFieldsH(u32 eventId, void* sdk) noexcept
    {
        Origin_MemsetRaw_H(this, 0, 0x108);
        _nState = eventId;
        _vec0._first = nullptr;
        _vec0._last = nullptr;
        _vec0._end = nullptr;
        _f28 = 0;
        _f30 = 0;
        _f40 = 0;
        _vft0 = &g_OriginVft_BaseInit0H;
        _vft38 = &g_OriginVft_BaseInit38H;
        _f48 = sdk;
        _f50 = 0;
    }
    FORCEINLINE ~OriginEventHandlerBaseFieldsH() noexcept
    {
        if (_vec0._first)
            Origin_FreeMem_H(_vec0._first);
    }
};

template <u32 EventId>
struct OriginEventHandlerFactoryObjH : OriginEventHandlerBaseFieldsH
{
    OriginMtxInitMemberH _mtx;    // +0x58
    OriginDequeMemberH _deque;    // +0xA8
    OriginVecRawH _vecD0;         // +0xD0
    u64 _fE8;                     // +0xE8
    OriginVecRawH _vecF0;         // +0xF0

    static FORCEINLINE void* operator new(size_t sz)
    {
        return Origin_AllocMem_H(sz);
    }
    static FORCEINLINE void operator delete(void* p) noexcept
    {
        Origin_FreeMem_H(p);
    }

    FORCEINLINE OriginEventHandlerFactoryObjH(void* sdk)
        : OriginEventHandlerBaseFieldsH(EventId, sdk)
    {
        _vecD0._first = nullptr;
        _vecD0._last = nullptr;
        _vecD0._end = nullptr;
        _fE8 = 0;
        _vecF0._first = nullptr;
        _vecF0._last = nullptr;
        _vecF0._end = nullptr;
        _vft0 = &g_OriginVft_Derived0H;
        _vft38 = &g_OriginVft_Derived38H;
    }
};
static_assert(sizeof(OriginEventHandlerFactoryObjH<0x10>) == 0x108, "OriginEventHandlerFactoryObjH size");

struct OriginUnwindBaseH
{
    FORCEINLINE OriginUnwindBaseH() noexcept {}
    ~OriginUnwindBaseH() noexcept;
};

// ---------------------------------------------------------------------------
// Templates
// ---------------------------------------------------------------------------

template <size_t ItemSize, size_t EventSize>
static DECOMP_FORCEINLINE s32 EventEnumerator_ReadImpl(
    OriginEventEnumStateH* self,
    u8* pBuffer,
    u64 bufSize,
    u64 index,
    u64 count,
    u64* pRead)
{
    if (count * ItemSize > bufSize)
    {
        return Origin_LogErr_H1(0xA2000006u, Origin_GetErrStr_H1(0xA2000006u), g_szOriginEventClassesFileH, 0x43, g_szOriginEnumReadFuncH);
    }
    u64 total = self->_totalCount;
    if (index > total)
    {
        *pRead = 0;
        return Origin_LogErr_H2(0u, Origin_GetErrStr_H2(0u), g_szOriginEventClassesFileH, 0x48, g_szOriginEnumReadFuncH);
    }
    if (count > total - index)
    {
        count = total - index;
    }
    u64 read = 0;
    u64 curIdx = 0;
    u64 evIdx = 0;
    while (read < count)
    {
        u64 n = self->_handler->GetItemCount(self->_eventsFirst + evIdx * EventSize);
        u64 i = 0;
        while (i < n && read < count)
        {
            if (curIdx >= index && curIdx < index + count)
            {
                self->_handler->CopyItem(self->_eventsFirst + evIdx * EventSize, i, pBuffer + read * ItemSize);
                ++read;
            }
            ++i;
            ++curIdx;
        }
        ++evIdx;
    }
    *pRead = read;
    return Origin_LogErr_H3(0u, Origin_GetErrStr_H3(0u), g_szOriginEventClassesFileH, 0x64, g_szOriginEnumReadFuncH);
}

#define DEFINE_EVENT_HANDLER_FACTORY(SYM, EVID, SLOTOFF) \
extern "C" DECOMP_NOINLINE void SYM(void* arg, void* sdk, u8* holder) \
{ \
    OriginEventHandlerFactoryObjH<EVID>* p = new OriginEventHandlerFactoryObjH<EVID>(sdk); \
    *reinterpret_cast<void**>(holder + SLOTOFF) = p; \
    reinterpret_cast<IOriginHandlerDispatchH*>(p)->Dispatch(arg); \
}

static DECOMP_FORCEINLINE void OriginDeque_TidyImpl(OriginDequeRawH* self)
{
    while (self->_mysize != 0)
    {
        u64 off = self->_myoff - 1 + self->_mysize;
        u64 idx = (self->_mapsize - 1) & off;
        { OriginCallGuardH g{ Origin_DestroyElem_H, self->_map[idx] }; }
        if (--self->_mysize == 0)
        {
            self->_myoff = 0;
        }
        _ReadWriteBarrier();
    }
    for (u64 i = self->_mapsize; i > 0; )
    {
        --i;
        if (self->_map[i] != nullptr)
        {
            { OriginCallGuardH g{ Origin_FreeMem_H, self->_map[i] }; }
        }
    }
    if (self->_map != nullptr)
    {
        { OriginCallGuardH g{ Origin_FreeMem_H, self->_map }; }
    }
    self->_mapsize = 0;
    self->_map = nullptr;
    { OriginCallGuardH g{ Origin_FreeMem_H, self->_proxy }; }
    self->_proxy = nullptr;
}

template <size_t ElemSize>
struct OriginSizedPodH { u8 _b[ElemSize]; };

template <size_t ElemSize>
static DECOMP_FORCEINLINE bool EventHandler_HasEventsPow2Impl(OriginEventHandlerRawH* self)
{
    OriginMtxGuardH guard(self->_mtx);
    return (reinterpret_cast<const OriginSizedPodH<ElemSize>*>(self->_vecD0._last) -
            reinterpret_cast<const OriginSizedPodH<ElemSize>*>(self->_vecD0._first)) != 0;
}

template <>
DECOMP_FORCEINLINE bool EventHandler_HasEventsPow2Impl<1>(OriginEventHandlerRawH* self)
{
    OriginMtxGuardH guard(self->_mtx);
    return self->_vecD0._first != self->_vecD0._last;
}

template <size_t Stride>
struct OriginUninitElemH : OriginUnwindBaseH
{
    u8 _data[Stride];
    FORCEINLINE OriginUninitElemH(const OriginUninitElemH& o)
    {
        Origin_CopyElem_H(this, &o);
    }
};

#define DEFINE_UNINIT_COPY(SYM, STRIDE) \
extern "C" DECOMP_NOINLINE OriginUninitElemH<STRIDE>* SYM( \
    OriginUninitElemH<STRIDE>* first, \
    OriginUninitElemH<STRIDE>* last, \
    OriginUninitElemH<STRIDE>* dest, \
    void* al) \
{ \
    OriginUninitElemH<STRIDE>* orig = dest; \
    try \
    { \
        for (; first != last; ++dest, ++first) \
        { \
            ::new (static_cast<void*>(dest)) OriginUninitElemH<STRIDE>(*first); \
        } \
    } \
    catch (...) \
    { \
        Origin_DestroyRange_H(orig, dest, al); \
        throw; \
    } \
    return dest; \
}

// ---------------------------------------------------------------------------
// EventEnumerator::vfunc_15 (21 functions, 9,442 bytes)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// EventHandler factories (14 functions, 4,533 bytes)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// EventHandler HasEvents power-of-2 variants (6 functions, 629 bytes)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Uninitialized copy with stride (6 functions, 528 bytes)
// ---------------------------------------------------------------------------

// @decomp va=0x1410bbe10 symbol=Origin_FH3Dtor_bbe10 status=cleaned name=Origin::DtorGuard_bbe10 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor_bbe10(void* p) { OriginCallGuardH g{ Origin_DestroyElem_1410D1DE0, p }; }

// @decomp va=0x1410bbea0 symbol=Origin_FH3Dtor_bbea0 status=cleaned name=Origin::DtorGuard_bbea0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor_bbea0(void* p) { OriginCallGuardH g{ Origin_DestroyElem_1410D21A0, p }; }

// @decomp va=0x1410bc200 symbol=Origin_FH3Dtor_bc200 status=cleaned name=Origin::DtorGuard_bc200 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor_bc200(void* p) { OriginCallGuardH g{ Origin_DestroyElem_1410D2140, p }; }

// @decomp va=0x1410bc310 symbol=Origin_FH3Dtor_bc310 status=cleaned name=Origin::DtorGuard_bc310 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor_bc310(void* p) { OriginCallGuardH g{ Origin_DestroyElem_1410D1FD0, p }; }

// @decomp va=0x1410b1200 symbol=Origin_FH3Free2_b1200 status=cleaned name=Origin::AllocDestroy_b1200 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Free2_b1200(void* unused, void* p) { (void)unused; OriginCallGuardH g{ Origin_FreeMem_H, p }; }

// @decomp va=0x1410b4bc0 symbol=Origin_FH3Dtor2_b4bc0 status=cleaned name=Origin::AllocDestroy_b4bc0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor2_b4bc0(void* unused, void* p) { (void)unused; OriginCallGuardH g{ Origin_DestroyElem_1410D1DE0, p }; }

// @decomp va=0x1410b4c00 symbol=Origin_FH3Dtor2_b4c00 status=cleaned name=Origin::AllocDestroy_b4c00 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor2_b4c00(void* unused, void* p) { (void)unused; OriginCallGuardH g{ Origin_DestroyElem_1410D21A0, p }; }

// @decomp va=0x1410b4c40 symbol=Origin_FH3Dtor2_b4c40 status=cleaned name=Origin::AllocDestroy_b4c40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor2_b4c40(void* unused, void* p) { (void)unused; OriginCallGuardH g{ Origin_DestroyElem_1410D2140, p }; }

// @decomp va=0x1410b4c80 symbol=Origin_FH3Dtor2_b4c80 status=cleaned name=Origin::AllocDestroy_b4c80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FH3Dtor2_b4c80(void* unused, void* p) { (void)unused; OriginCallGuardH g{ Origin_DestroyElem_1410D1FD0, p }; }
