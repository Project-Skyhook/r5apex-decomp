// @decomp-flags /EHsc /GS /fp:precise
// Origin SDK LSXRequest response handlers with inlined XML envelope parsing

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace OriginReq811
{
    void Free(void* p);
    s32 MtxTryLock(void* mtx);
    s32 MtxUnlock(void* mtx);
    s32 CndBroadcast(void* cnd);
    void ThrowCErr(s32 err);
    s32 ParseInt(const char* s);
    const char* GetErrStr(s32 err);
    s32 LogErr(s32 err, const char* msg, const char* file, s32 line, const char* func);

    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        ~String() noexcept
        {
            if (_cap >= 16)
                Free(_ptr);
            _size = 0;
            _cap = 15;
            _buf[0] = '\0';
        }
        FORCEINLINE String() { _size = 0; _cap = 15; _buf[0] = '\0'; }
        void Assign(const char* s, u64 len);
        const char* c_str() const { const char* p = _buf; if (_cap >= 16) p = _ptr; return p; }
        bool empty() const { return _size == 0; }
    };

    class IXmlReader
    {
    public:
        virtual void V00();
        virtual void V01();
        virtual bool FirstChild();                          // +0x10
        virtual bool FirstChildNamed(const char* name);     // +0x18
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual bool FirstAttribute(const char* name);      // +0x50
        virtual const char* GetName();                      // +0x58
        virtual void V12();
        virtual const char* GetAttrValue();                 // +0x68
        virtual const char* GetAttrByName(const char* name);// +0x70
    };

    struct RefObj
    {
        virtual void V00();
        virtual void V01();
        virtual void Release(); // +0x10
    };

    struct RefGuard
    {
        RefObj* _p;
        FORCEINLINE ~RefGuard() noexcept
        {
            if (_p)
                _p->Release();
        }
    };

    struct OriginSDK
    {
        RefGuard* FindAndRemove(RefGuard* out, u64 id);
    };

    struct ErrorSuccessBase
    {
        s32 _code;          // +0x00
        u8 _pad04[0x24];
        ErrorSuccessBase() { InitBase(this); }
        static void InitBase(void* p);
        ~ErrorSuccessBase() noexcept;
    };

    struct ErrorSuccessMsg : public ErrorSuccessBase
    {
        String _elemName;   // +0x28
        String _sender;     // +0x48
        String _senderAttr; // +0x68
        u32 _flags;         // +0x88

        FORCEINLINE ErrorSuccessMsg(const char* elem, const char* sender)
            : ErrorSuccessBase(), _elemName(), _sender(), _senderAttr(), _flags(0)
        {
            _elemName.Assign(elem, 8);
            _sender.Assign(sender, strlen(sender));
        }
        ~ErrorSuccessMsg();
    };

    bool ReadErrorSuccess(ErrorSuccessMsg* msg, IXmlReader* reader);

    bool ReadBody_ECBA0(IXmlReader* r, void* resp);
    bool ReadBody_ECC60(IXmlReader* r, void* resp);
    bool ReadBody_ECD10(IXmlReader* r, void* resp);

    const char* Elem_ChallengeAccepted() { return "ChallengeAccepted"; }
    const char* Elem_GetConfigResponse() { return "GetConfigResponse"; }
    const char* Elem_InternetConnectedState() { return "InternetConnectedState"; }

    FORCEINLINE const char* Func_ACF30() { return "Origin::LSXRequest<struct lsx::ChallengeResponseT,struct lsx::ChallengeAcceptedT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_AD6C0() { return "Origin::LSXRequest<struct lsx::GetConfigT,struct lsx::GetConfigResponseT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_ADE50() { return "Origin::LSXRequest<struct lsx::GetInternetConnectedStateT,struct lsx::InternetConnectedStateT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }

    struct Mtx
    {
        u8 _b[0x50];
        FORCEINLINE bool TryLock()
        {
            s32 r = MtxTryLock(_b);
            if (r == 0) return true;
            if (r == 3) return false;
            ThrowCErr(r);
            return false;
        }
        FORCEINLINE void Unlock()
        {
            s32 r = MtxUnlock(_b);
            if (r != 0) ThrowCErr(r);
        }
    };

    struct Cnd
    {
        u8 _b[0x48];
        FORCEINLINE void NotifyAll() noexcept
        {
            s32 r = CndBroadcast(_b);
            if (r != 0) ThrowCErr(r);
        }
    };

    struct AtomicBool
    {
        volatile char _val;
        FORCEINLINE bool Load() const { return _val != 0; }
        FORCEINLINE void Store(bool v) { _InterlockedExchange8(&_val, v ? 1 : 0); }
    };

    template<
        u64 RespOff,
        u64 SenderOff,
        u64 ErrOff,
        u64 ReqIdOff,
        u64 SdkOff,
        u64 MsgIdOff,
        const char* (*ElemFn)(),
        bool (*BodyFn)(IXmlReader*, void*),
        const char* (*FuncFn)()>
    struct LSXReqInlined
    {
        FORCEINLINE bool ReadEnvelope(u8* resp, IXmlReader* reader)
        {
            const u64 h = MsgIdOff - 0x60;
            if (reader->FirstChild() && strcmp(reader->GetName(), "LSX") == 0)
            {
                if (reader->FirstChildNamed(reinterpret_cast<String*>(resp + h)->c_str()))
                {
                    if (reader->FirstAttribute("id"))
                        *reinterpret_cast<s32*>(resp + MsgIdOff) = ParseInt(reader->GetAttrValue());
                    const char* attrName = reinterpret_cast<String*>(resp + h + 0x40)->empty() ? "sender" : reinterpret_cast<String*>(resp + h + 0x40)->c_str();
                    const char* attrVal = reader->GetAttrByName(attrName);
                    if (attrVal && strcmp(attrVal, reinterpret_cast<String*>(resp + h + 0x20)->c_str()) == 0)
                    {
                        if (reader->FirstChildNamed(ElemFn()))
                            return BodyFn(reader, resp);
                    }
                }
            }
            return false;
        }

        DECOMP_NOINLINE s32 OnResponse(IXmlReader* reader)
        {
            u8* self = reinterpret_cast<u8*>(this);
            OriginSDK* sdk = *reinterpret_cast<OriginSDK**>(self + SdkOff);
            u64 reqId = *reinterpret_cast<u64*>(self + ReqIdOff);
            {
                RefGuard guard;
                sdk->FindAndRemove(&guard, reqId);
            }

            Mtx* mtx = reinterpret_cast<Mtx*>(self + ErrOff + 0x50);
            const char* kFile = "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\originlsxrequest.h";
            AtomicBool* done = reinterpret_cast<AtomicBool*>(self + ErrOff + 0xA0);
            if (!mtx->TryLock() || done->Load())
            {
                return LogErr(static_cast<s32>(0xA1080001u), GetErrStr(static_cast<s32>(0xA1080001u)), kFile, 0x78, FuncFn());
            }
            s32* pErr = reinterpret_cast<s32*>(self + ErrOff);
            *pErr = 0;

            bool ok = ReadEnvelope(self + RespOff, reader);
            if (!ok)
            {
                const char* sender = reinterpret_cast<String*>(self + SenderOff)->c_str();
                ErrorSuccessMsg errMsg("Response", sender);
                *pErr = ReadErrorSuccess(&errMsg, reader) ? errMsg._code : static_cast<s32>(0xA2080000u);
            }
            reinterpret_cast<Cnd*>(self + ErrOff + 0x08)->NotifyAll();
            done->Store(true);
            mtx->Unlock();
            return LogErr(*pErr, GetErrStr(*pErr), kFile, 0x74, FuncFn());
        }
    };
}

using namespace OriginReq811;

// @decomp va=0x1410acf30 symbol=?OnResponse@?$LSXReqInlined@$0BFI@$0BJI@$0CAA@$0BPI@$0CLA@$0IA@$1?Elem_ChallengeAccepted@OriginReq811@@YAPEBDXZ$1?ReadBody_ECBA0@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_ACF30@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_ACF30 subsys=squirrel_vm
template s32 LSXReqInlined<0x158, 0x198, 0x200, 0x1F8, 0x2B0, 0x80, Elem_ChallengeAccepted, ReadBody_ECBA0, Func_ACF30>::OnResponse(IXmlReader*);
// @decomp va=0x1410ad6c0 symbol=?OnResponse@?$LSXReqInlined@$0IA@$0LI@$0BCA@$0BBI@$0BNA@$0HI@$1?Elem_GetConfigResponse@OriginReq811@@YAPEBDXZ$1?ReadBody_ECC60@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_AD6C0@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_AD6C0 subsys=squirrel_vm
template s32 LSXReqInlined<0x80, 0xB8, 0x120, 0x118, 0x1D0, 0x78, Elem_GetConfigResponse, ReadBody_ECC60, Func_AD6C0>::OnResponse(IXmlReader*);
// @decomp va=0x1410ade50 symbol=?OnResponse@?$LSXReqInlined@$0IA@$0KI@$0BBA@$0BAI@$0BMA@$0GI@$1?Elem_InternetConnectedState@OriginReq811@@YAPEBDXZ$1?ReadBody_ECD10@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_ADE50@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_ADE50 subsys=squirrel_vm
template s32 LSXReqInlined<0x80, 0xA8, 0x110, 0x108, 0x1C0, 0x68, Elem_InternetConnectedState, ReadBody_ECD10, Func_ADE50>::OnResponse(IXmlReader*);
