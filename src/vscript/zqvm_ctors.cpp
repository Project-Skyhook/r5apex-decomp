// @decomp-flags /EHa /fp:precise
// Origin SDK LSXRequest constructors

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <type_traits>

namespace OriginSingle
{
    template<class T>
    FORCEINLINE T* AsPointer(T* value)
    {
        u64 ptr;
        _addcarry_u64(0, reinterpret_cast<u64>(value), 0, &ptr);
        return reinterpret_cast<T*>(ptr);
    }

    extern void StringAssign(void* str, const char* s, u64 len); // 0x1410b1cf0
    extern void MtxInit(void* mtx);                              // 0x14115ff98
    extern void CndInit(void* cnd, s32 type);                    // 0x141159050
    extern u64  GetClock();                                      // 0x141159228

    struct OriginString
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        FORCEINLINE OriginString() noexcept
        {
            _size = 0;
            _cap = 15;
            _buf[0] = '\0';
        }
        ~OriginString() noexcept;
        FORCEINLINE void Assign(const char* s, u64 len) { StringAssign(this, s, len); }
    };

    template<u64 BaseSz> struct Pad { u8 _p[BaseSz]; };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct SimpleBase : Pad<BaseSz>
    {
        FORCEINLINE SimpleBase() noexcept { CtorFn(this); }
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct OwnedBase : Pad<BaseSz>
    {
        FORCEINLINE OwnedBase() { CtorFn(this); }
        ~OwnedBase() noexcept;
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct SimpleMessage : SimpleBase<BaseSz, CtorFn>
    {
        OriginString m_type;
        OriginString m_name;
        OriginString m_extra;
        u32 m_flags;

        FORCEINLINE SimpleMessage(const char* typeName, u64 typeLen, const char* name)
            : SimpleBase<BaseSz, CtorFn>(), m_type(), m_name(), m_extra(), m_flags(0)
        {
            m_type.Assign(typeName, typeLen);
            m_name.Assign(name, strlen(name));
        }
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct OwnedMessage : OwnedBase<BaseSz, CtorFn>
    {
        OriginString m_type;
        OriginString m_name;
        OriginString m_extra;
        u32 m_flags;

        FORCEINLINE OwnedMessage(const char* typeName, u64 typeLen, const char* name)
            : OwnedBase<BaseSz, CtorFn>(), m_type(), m_name(), m_extra(), m_flags(0)
        {
            m_type.Assign(typeName, typeLen);
            m_name.Assign(name, strlen(name));
        }
    };

    struct VecEmpty
    {
        void* b;
        void* e;
        void* c;
        FORCEINLINE VecEmpty() noexcept : b(nullptr), e(nullptr), c(nullptr) {}
    };

    struct Mutex { u8 b[0x48]; FORCEINLINE Mutex() { MtxInit(b); } };
    struct Cond  { u8 b[0x50]; FORCEINLINE Cond()  { CndInit(b, 2); } };

    struct RefBase
    {
        const char* vtbl;
        s32 refCount;
        u8 pad[4];
        FORCEINLINE RefBase(const char* vt) noexcept : refCount(0) { vtbl = AsPointer(vt); }
        ~RefBase() noexcept;
    };

    template<
        const char* Vtbl,
        u64 ReqBaseSz, void (*ReqCtor)(void*),
        u64 RespBaseSz, void (*RespCtor)(void*)>
    struct ReqObj1 : RefBase
    {
        typename std::conditional<ReqBaseSz == 8, SimpleMessage<ReqBaseSz, ReqCtor>, OwnedMessage<ReqBaseSz, ReqCtor>>::type m_req;
        typename std::conditional<RespBaseSz == 8, SimpleMessage<RespBaseSz, RespCtor>, OwnedMessage<RespBaseSz, RespCtor>>::type m_resp;
        VecEmpty m_vec;
        u8 m_pad1[8];
        s32 m_status;
        u8 m_pad2[4];
        Mutex m_mtx;
        Cond m_cnd;
        u8 m_done;
        u64 m_time;
        void* m_cb;
        void* m_f1;
        void* m_f2;
        void* m_f3;
        void* m_f4;

        DECOMP_NOINLINE ReqObj1(const char* name, void* cb)
            : RefBase(Vtbl)
            , m_req("Request", 7, name)
            , m_resp("Response", 8, name)
            , m_vec()
            , m_status(0)
            , m_mtx()
            , m_cnd()
            , m_done(0)
            , m_time(GetClock())
            , m_cb(cb)
            , m_f1(nullptr), m_f2(nullptr), m_f3(nullptr), m_f4(nullptr)
        {
        }
    };

    extern void Ctor_1401f8f90(void*);
    extern void Ctor_1401f8f80(void*);
    extern void Ctor_1410ea730(void*);
    extern void Ctor_1410ea790(void*);
    extern void Ctor_1410ead20(void*);
    extern void Ctor_1410eae40(void*);

    extern const char vtbl_1412a7758[];
    // @decomp va=0x1410a6a70 symbol=??0?$ReqObj1@$1?vtbl_1412a7758@OriginSingle@@3QBDB$07$1?Ctor_1401f8f90@2@YAXPEAX@Z$0CA@$1?Ctor_1410ea730@2@YAX0@Z@OriginSingle@@QEAA@PEBDPEAX@Z status=cleaned name=Origin::LSXRequest::Ctor_a6a70 subsys=squirrel_vm
    template ReqObj1<vtbl_1412a7758, 0x8, Ctor_1401f8f90, 0x20, Ctor_1410ea730>::ReqObj1(const char*, void*);

    extern const char vtbl_1412a7978[];
    // @decomp va=0x1410a5d90 symbol=??0?$ReqObj1@$1?vtbl_1412a7978@OriginSingle@@3QBDB$07$1?Ctor_1401f8f80@2@YAXPEAX@Z$0OI@$1?Ctor_1410ead20@2@YAX0@Z@OriginSingle@@QEAA@PEBDPEAX@Z status=cleaned name=Origin::LSXRequest::Ctor_a5d90 subsys=squirrel_vm
    template ReqObj1<vtbl_1412a7978, 0x8, Ctor_1401f8f80, 0xe8, Ctor_1410ead20>::ReqObj1(const char*, void*);

    extern const char vtbl_1412a7558[];
    // @decomp va=0x1410a6160 symbol=??0?$ReqObj1@$1?vtbl_1412a7558@OriginSingle@@3QBDB$07$1?Ctor_1401f8f80@2@YAXPEAX@Z$0BI@$1?Ctor_1410eae40@2@YAX0@Z@OriginSingle@@QEAA@PEBDPEAX@Z status=cleaned name=Origin::LSXRequest::Ctor_a6160 subsys=squirrel_vm
    template ReqObj1<vtbl_1412a7558, 0x8, Ctor_1401f8f80, 0x18, Ctor_1410eae40>::ReqObj1(const char*, void*);

    extern const char vtbl_1412a7a00[];
    // @decomp va=0x1410a66d0 symbol=??0?$ReqObj1@$1?vtbl_1412a7a00@OriginSingle@@3QBDB$07$1?Ctor_1401f8f80@2@YAXPEAX@Z$07$1?Ctor_1401f8f90@2@YAX0@Z@OriginSingle@@QEAA@PEBDPEAX@Z status=cleaned name=Origin::LSXRequest::Ctor_a66d0 subsys=squirrel_vm
    template ReqObj1<vtbl_1412a7a00, 0x8, Ctor_1401f8f80, 0x8, Ctor_1401f8f90>::ReqObj1(const char*, void*);

    extern const char vtbl_1412a7470[];
    // @decomp va=0x1410a5ba0 symbol=??0?$ReqObj1@$1?vtbl_1412a7470@OriginSingle@@3QBDB$0OA@$1?Ctor_1410ea790@2@YAXPEAX@Z$0CA@$1?Ctor_1410ea730@2@YAX0@Z@OriginSingle@@QEAA@PEBDPEAX@Z status=cleaned name=Origin::LSXRequest::Ctor_a5ba0 subsys=squirrel_vm
    template ReqObj1<vtbl_1412a7470, 0xe0, Ctor_1410ea790, 0x20, Ctor_1410ea730>::ReqObj1(const char*, void*);
}
