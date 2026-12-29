// @decomp-flags /EHa /fp:precise
// Origin LSX request object constructors with async SEH exception handling.

#include "tier0/platform.h"
#include <string.h>

// Origin SDK LSXRequest constructors


namespace OriginReqCtors
{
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
    struct MsgBaseReq : Pad<BaseSz>
    {
        FORCEINLINE MsgBaseReq() noexcept { CtorFn(this); }
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct MsgBaseResp : Pad<BaseSz>
    {
        FORCEINLINE MsgBaseResp() { CtorFn(this); }
        ~MsgBaseResp() noexcept;
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct MsgBlockReq : MsgBaseReq<BaseSz, CtorFn>
    {
        OriginString m_type;
        OriginString m_name;
        OriginString m_extra;
        u32 m_flags;

        FORCEINLINE MsgBlockReq(const char* typeName, u64 typeLen, const char* name)
            : MsgBaseReq<BaseSz, CtorFn>(), m_type(), m_name(), m_extra(), m_flags(0)
        {
            m_type.Assign(typeName, typeLen);
            m_name.Assign(name, strlen(name));
        }
    };

    template<u64 BaseSz, void (*CtorFn)(void*)>
    struct MsgBlockResp : MsgBaseResp<BaseSz, CtorFn>
    {
        OriginString m_type;
        OriginString m_name;
        OriginString m_extra;
        u32 m_flags;

        FORCEINLINE MsgBlockResp(const char* typeName, u64 typeLen, const char* name)
            : MsgBaseResp<BaseSz, CtorFn>(), m_type(), m_name(), m_extra(), m_flags(0)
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
        FORCEINLINE RefBase(const char* vt) noexcept : refCount(0) { vtbl = vt; }
        ~RefBase() noexcept;
    };

    template<
        const char* Vtbl,
        u64 ReqBaseSz, void (*ReqCtor)(void*),
        u64 RespBaseSz, void (*RespCtor)(void*)>
    struct ReqObj4 : RefBase
    {
        MsgBlockReq<ReqBaseSz, ReqCtor> m_req;
        MsgBlockResp<RespBaseSz, RespCtor> m_resp;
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

        DECOMP_NOINLINE ReqObj4(const char* name, void* cb, void* f1, void* f2, void* f3)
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
            , m_f1(f1), m_f2(f2), m_f3(f3), m_f4(nullptr)
        {
        }
    };

    extern void Ctor_1401f8f90(void*);
    extern void Ctor_1410ea730(void*);

    extern const char vtbl_1412a7840[];
    extern const char vtbl_1412a76d8[];

    // @decomp va=0x1410a6320 symbol=??0?$ReqObj4@$1?vtbl_1412a7840@OriginReqCtors@@3QBDB$07$1?Ctor_1401f8f90@2@YAXPEAX@Z$0CA@$1?Ctor_1410ea730@2@YAX0@Z@OriginReqCtors@@QEAA@PEBDPEAX111@Z status=cleaned name=Origin::LSXRequest::Ctor_a6320 subsys=squirrel_vm
    template ReqObj4<vtbl_1412a7840, 0x08, Ctor_1401f8f90, 0x20, Ctor_1410ea730>::ReqObj4(const char*, void*, void*, void*, void*);
    // @decomp va=0x1410a6890 symbol=??0?$ReqObj4@$1?vtbl_1412a76d8@OriginReqCtors@@3QBDB$07$1?Ctor_1401f8f90@2@YAXPEAX@Z$0CA@$1?Ctor_1410ea730@2@YAX0@Z@OriginReqCtors@@QEAA@PEBDPEAX111@Z status=cleaned name=Origin::LSXRequest::Ctor_a6890 subsys=squirrel_vm
    template ReqObj4<vtbl_1412a76d8, 0x08, Ctor_1401f8f90, 0x20, Ctor_1410ea730>::ReqObj4(const char*, void*, void*, void*, void*);
}
