// @decomp-flags /EHsc /GS /fp:precise
// Origin LSX XML serialization, request transmission, and response parsing.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// Origin SDK LSX XML message serializers and readers


namespace OriginXml
{
    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        String(const String&);
        const char* c_str() const { const char* p = _buf; if (_cap >= 16) p = _ptr; return p; }
        bool empty() const { return _size == 0; }
    };

    s32 FormatSprintf(char* dst, const char* fmt, ...);
    char* Itoa(s32 val, char* buf, u64 size, s32 radix);

    struct XmlWriter
    {
        u8 _buf[0x100D0];

        FORCEINLINE XmlWriter() { memset(this, 0, sizeof(*this)); Init(); }
        void Init();
        ~XmlWriter() noexcept;

        void BeginElem(const char* name);
        void AddAttr(const char* name, const char* val);
        bool HasVersionAttr();
        void EndElem();
        const String& GetOutput();
    };

    void WriteBody_F79D0(XmlWriter* w, const void* msg);
    void WriteBody_F7A00(XmlWriter* w, const void* msg);
    void WriteBody_F7A90(XmlWriter* w, const void* msg);
    void WriteBody_F7AC0(XmlWriter* w, const void* msg);
    void WriteBody_F7B20(XmlWriter* w, const void* msg);
    void WriteBody_F7BA0(XmlWriter* w, const void* msg);

    struct LSXReqHeader
    {
        u64 _f00;
        String _elemName;    // +0x08
        String _recipient;   // +0x28
        String _recipAttr;   // +0x48
    };

    template<void (*WriteBodyFn)(XmlWriter*, const void*), u64 HeaderOff = 0>
    struct LSXSerializer
    {
        u8 _prefix[HeaderOff];
        LSXReqHeader h;

        DECOMP_NOINLINE String Serialize(u64 id) const
        {
            XmlWriter w;
            w.BeginElem("LSX");
            w.BeginElem(h._elemName.c_str());
            const char* attrName = h._recipAttr.empty() ? "recipient" : h._recipAttr.c_str();
            w.AddAttr(attrName, h._recipient.c_str());
            char idBuf[56];
            FormatSprintf(idBuf, "%llu", id);
            w.AddAttr("id", idBuf);
            WriteBodyFn(&w, this);
            char verBuf[16];
            Itoa(3, verBuf, 16, 10);
            if (w.HasVersionAttr())
                w.AddAttr("version", verBuf);
            w.EndElem();
            return w.GetOutput();
        }
    };

    template<void (*WriteBodyFn)(XmlWriter*, const void*)>
    struct LSXSerializer0
    {
        LSXReqHeader h;

        DECOMP_NOINLINE String Serialize(u64 id) const
        {
            XmlWriter w;
            w.BeginElem("LSX");
            w.BeginElem(h._elemName.c_str());
            const char* attrName = h._recipAttr.empty() ? "recipient" : h._recipAttr.c_str();
            w.AddAttr(attrName, h._recipient.c_str());
            char idBuf[56];
            FormatSprintf(idBuf, "%llu", id);
            w.AddAttr("id", idBuf);
            WriteBodyFn(&w, this);
            char verBuf[16];
            Itoa(3, verBuf, 16, 10);
            if (w.HasVersionAttr())
                w.AddAttr("version", verBuf);
            w.EndElem();
            return w.GetOutput();
        }
    };
}

namespace OriginXml {

// @decomp va=0x1410b0470 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F79D0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F79D0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F79D0>::Serialize(u64) const;
// @decomp va=0x1410b05f0 symbol=?Serialize@?$LSXSerializer@$1?WriteBody_F7A00@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z$0DI@@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F7A00 subsys=squirrel_vm
template String LSXSerializer<WriteBody_F7A00, 0x38>::Serialize(u64) const;
// @decomp va=0x1410b0770 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7A90@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F7A90 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7A90>::Serialize(u64) const;
// @decomp va=0x1410b08f0 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7AC0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F7AC0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7AC0>::Serialize(u64) const;
// @decomp va=0x1410b0a70 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7B20@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F7B20 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7B20>::Serialize(u64) const;
// @decomp va=0x1410b0bf0 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7BA0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=cleaned name=SerializeLSXMessage_F7BA0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7BA0>::Serialize(u64) const;
} // namespace OriginXml

// ---------------------------------------------------------------------------

// Origin SDK LSXRequest response handlers with inlined XML envelope parsing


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

namespace OriginReq811 {

// @decomp va=0x1410acf30 symbol=?OnResponse@?$LSXReqInlined@$0BFI@$0BJI@$0CAA@$0BPI@$0CLA@$0IA@$1?Elem_ChallengeAccepted@OriginReq811@@YAPEBDXZ$1?ReadBody_ECBA0@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_ACF30@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_ACF30 subsys=squirrel_vm
template s32 LSXReqInlined<0x158, 0x198, 0x200, 0x1F8, 0x2B0, 0x80, Elem_ChallengeAccepted, ReadBody_ECBA0, Func_ACF30>::OnResponse(IXmlReader*);
// @decomp va=0x1410ad6c0 symbol=?OnResponse@?$LSXReqInlined@$0IA@$0LI@$0BCA@$0BBI@$0BNA@$0HI@$1?Elem_GetConfigResponse@OriginReq811@@YAPEBDXZ$1?ReadBody_ECC60@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_AD6C0@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_AD6C0 subsys=squirrel_vm
template s32 LSXReqInlined<0x80, 0xB8, 0x120, 0x118, 0x1D0, 0x78, Elem_GetConfigResponse, ReadBody_ECC60, Func_AD6C0>::OnResponse(IXmlReader*);
// @decomp va=0x1410ade50 symbol=?OnResponse@?$LSXReqInlined@$0IA@$0KI@$0BBA@$0BAI@$0BMA@$0GI@$1?Elem_InternetConnectedState@OriginReq811@@YAPEBDXZ$1?ReadBody_ECD10@2@YA_NPEAVIXmlReader@2@PEAX@Z$1?Func_ADE50@2@YAPEBDXZ@OriginReq811@@QEAAHPEAVIXmlReader@2@@Z status=cleaned name=LSXReq_OnResp_ADE50 subsys=squirrel_vm
template s32 LSXReqInlined<0x80, 0xA8, 0x110, 0x108, 0x1C0, 0x68, Elem_InternetConnectedState, ReadBody_ECD10, Func_ADE50>::OnResponse(IXmlReader*);
} // namespace OriginReq811

// ---------------------------------------------------------------------------

// Origin SDK LSXRequest response handlers


namespace OriginReq
{
    void* Alloc(u64 sz);
    void Free(void* p);

    s32 MtxTryLock(void* mtx);
    s32 MtxUnlock(void* mtx);
    s32 CndBroadcast(void* cnd);
    void ThrowCErr(s32 err);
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
        void Assign(const char* s, u64 len); // 0x1410b1cf0
        const char* c_str() const { const char* p = _buf; if (_cap >= 16) p = _ptr; return p; }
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
        RefGuard* FindAndRemove(RefGuard* out, u64 id); // 0x1410a9220
    };

    struct ErrorSuccessBase
    {
        s32 _code;          // +0x00
        u8 _pad04[0x24];
        ErrorSuccessBase() { InitBase(this); } // 0x1410eaad0
        static void InitBase(void* p);
        ~ErrorSuccessBase() noexcept; // 0x1410a7210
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
        ~ErrorSuccessMsg(); // 0x1410a7210
    };

    bool ReadErrorSuccess(ErrorSuccessMsg* msg, void* reader); // 0x1410abab0

    bool ReadResp_ABBE0(void* resp, void* reader);
    bool ReadResp_AB980(void* resp, void* reader);
    bool ReadResp_ABD20(void* resp, void* reader);
    bool ReadResp_ABE50(void* resp, void* reader);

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

    struct RespHdr
    {
        u8 _pad00[0x40];
        String _sender; // +0x40 relative to resp
    };

    template<u64 RespOff, u64 ErrOff, bool (*ReadRespFn)(void*, void*)>
    struct LSXReq
    {
        u8 _pad00[RespOff];
        u8 _resp[ErrOff - RespOff]; // +RespOff (sender at +RespOff+0x40)
        s32 _nError;                // +ErrOff
        u32 _padErr;
        Cnd _cond;                  // +ErrOff + 0x08
        Mtx _mutex;                 // +ErrOff + 0x50
        AtomicBool _bDone;          // +ErrOff + 0xA0
        u8 _padDone[7];
        u64 _nReqId;                // +ErrOff - 0x08 (wait: offset varies!)
    };

    FORCEINLINE const char* Func_AD260() { return "Origin::LSXRequest<struct lsx::GetAllGameInfoT,struct lsx::GetAllGameInfoResponseT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_AD490() { return "Origin::LSXRequest<struct lsx::GetAuthCodeT,struct lsx::AuthCodeT,char const *,int (__cdecl*)(void *,char const * *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_AD9F0() { return "Origin::LSXRequest<struct lsx::GetGameInfoT,struct lsx::GetGameInfoResponseT,char const *,int (__cdecl*)(void *,char const * *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_ADC20() { return "Origin::LSXRequest<struct lsx::GetGameInfoT,struct lsx::GetGameInfoResponseT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_AE180() { return "Origin::LSXRequest<struct lsx::GetSettingT,struct lsx::GetSettingResponseT,char const *,int (__cdecl*)(void *,char const * *,unsigned __int64,int)>::HandleMessage"; }
    FORCEINLINE const char* Func_AE3B0() { return "Origin::LSXRequest<struct lsx::GetSettingT,struct lsx::GetSettingResponseT,class Origin::Request::Dummy,int (__cdecl*)(void *,void *,unsigned __int64,int)>::HandleMessage"; }

    // Exact offset layout per instantiation (matched to r5apex.exe)
    template<u64 RespOff, u64 SenderOff, u64 ErrOff, u64 ReqIdOff, u64 SdkOff, bool (*ReadRespFn)(void*, void*), const char* (*FuncFn)()>
    struct LSXReqExact
    {
        DECOMP_NOINLINE s32 OnResponse(void* reader)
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
            if (!ReadRespFn(self + RespOff, reader))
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

namespace OriginReq {

// @decomp va=0x1410ad260 symbol=?OnResponse@?$LSXReqExact@$0IA@$0BII@$0BPA@$0BOI@$0CKA@$1?ReadResp_ABBE0@OriginReq@@YA_NPEAX0@Z$1?Func_AD260@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_AD260 subsys=squirrel_vm
template s32 LSXReqExact<0x80, 0x188, 0x1F0, 0x1E8, 0x2A0, ReadResp_ABBE0, Func_AD260>::OnResponse(void*);
// @decomp va=0x1410ad490 symbol=?OnResponse@?$LSXReqExact@$0LI@$0PI@$0BGA@$0BFI@$0CBA@$1?ReadResp_AB980@OriginReq@@YA_NPEAX0@Z$1?Func_AD490@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_AD490 subsys=squirrel_vm
template s32 LSXReqExact<0xB8, 0xF8, 0x160, 0x158, 0x210, ReadResp_AB980, Func_AD490>::OnResponse(void*);
// @decomp va=0x1410ad9f0 symbol=?OnResponse@?$LSXReqExact@$0IA@$0MA@$0BCI@$0BCA@$0BNI@$1?ReadResp_ABD20@OriginReq@@YA_NPEAX0@Z$1?Func_AD9F0@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_AD9F0 subsys=squirrel_vm
template s32 LSXReqExact<0x80, 0xC0, 0x128, 0x120, 0x1D8, ReadResp_ABD20, Func_AD9F0>::OnResponse(void*);
// @decomp va=0x1410adc20 symbol=?OnResponse@?$LSXReqExact@$0IA@$0MA@$0BCI@$0BCA@$0BNI@$1?ReadResp_ABD20@OriginReq@@YA_NPEAX0@Z$1?Func_ADC20@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_ADC20 subsys=squirrel_vm
template s32 LSXReqExact<0x80, 0xC0, 0x128, 0x120, 0x1D8, ReadResp_ABD20, Func_ADC20>::OnResponse(void*);
// @decomp va=0x1410ae180 symbol=?OnResponse@?$LSXReqExact@$0IA@$0MA@$0BCI@$0BCA@$0BNI@$1?ReadResp_ABE50@OriginReq@@YA_NPEAX0@Z$1?Func_AE180@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_AE180 subsys=squirrel_vm
template s32 LSXReqExact<0x80, 0xC0, 0x128, 0x120, 0x1D8, ReadResp_ABE50, Func_AE180>::OnResponse(void*);
// @decomp va=0x1410ae3b0 symbol=?OnResponse@?$LSXReqExact@$0IA@$0MA@$0BCI@$0BCA@$0BNI@$1?ReadResp_ABE50@OriginReq@@YA_NPEAX0@Z$1?Func_AE3B0@2@YAPEBDXZ@OriginReq@@QEAAHPEAX@Z status=cleaned name=LSXReq_OnResp_AE3B0 subsys=squirrel_vm
template s32 LSXReqExact<0x80, 0xC0, 0x128, 0x120, 0x1D8, ReadResp_ABE50, Func_AE3B0>::OnResponse(void*);
} // namespace OriginReq

// ---------------------------------------------------------------------------

// Origin SDK LSXRequest SendXml wait helpers


namespace OriginSend
{
    void Free(void* p);

    s64 XtimeGetTicks();
    s32 MtxLock(void* mtx);
    s32 MtxUnlock(void* mtx);
    s32 MtxCurrentOwns(void* mtx);
    s32 CndTimedWait(void* cnd, void* mtx, const void* xtime);
    void ThrowCErr(s32 err);
    void ThrowCppErr(s32 err);
    const char* GetErrStr(s32 err);
    s32 LogErr(s32 err, const char* msg, const char* file, s32 line, const char* func);
    extern s32 g_nLogBase;

    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        String() {}
        String(const String&);
        FORCEINLINE ~String() noexcept
        {
            if (_cap >= 16)
                Free(_ptr);
        }
        const char* c_str() const { const char* p = _buf; if (_cap >= 16) p = _ptr; return p; }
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

    bool IsConnectedRaw(void* conn); // 0x1410e8c80

    struct ReqPayload
    {
        String Serialize(u64 seq); // 0x1410b02e0
    };

    struct OriginSDK
    {
        u8 _pad00[0x1B0];
        u8 _conn[8];
        bool IsConnected(); // 0x1410e8c80 on this+0x1b0
        u64 NextRequestId(); // 0x1410ac720
        u64 RegisterRequest(void* req, u64 id); // 0x1410af2f0
        void SendRawXml(const char* xml); // 0x1410afdf0
        RefGuard* FindAndRemove(RefGuard* out, u64 id); // 0x1410a9220
    };

    struct XTime
    {
        s64 sec;
        s32 nsec;
        s32 _pad;
    };

    struct UniqueLock
    {
        void* _mtx;
        u64 _owns; // 0 = false, 1 = true (wait: zeroed as qword!)
        FORCEINLINE UniqueLock(void* m)
        {
            memset(this, 0, sizeof(*this));
            _mtx = m;
            s32 r = MtxLock(_mtx);
            if (r != 0) ThrowCErr(r);
            *reinterpret_cast<bool*>(&_owns) = true;
        }
        FORCEINLINE ~UniqueLock() noexcept
        {
            if (*reinterpret_cast<bool*>(&_owns))
            {
                s32 r = MtxUnlock(_mtx);
                if (r != 0) ThrowCErr(r);
            }
        }
    };

    struct ReqBase
    {
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual bool IsDone(); // +0x28
    };

    template<u64 ErrOff, u64 SdkOff, s32 Tag = 0>
    struct SendReq
    {
        DECOMP_NOINLINE bool SendXml(u32 timeoutMs)
        {
            u8* self = reinterpret_cast<u8*>(this);
            if (IsConnectedRaw(reinterpret_cast<u8*>(*reinterpret_cast<OriginSDK**>(self + SdkOff)) + 0x1B0))
            {
                u64 seq = (*reinterpret_cast<OriginSDK**>(self + SdkOff))->NextRequestId();
                if (timeoutMs == 0xFFFFFFFFu)
                    *reinterpret_cast<s64*>(self + SdkOff - 8) = 0x7FFFFFFFFFFFFFFFll;
                else
                {
                    s64 t = XtimeGetTicks();
                    s64 d = static_cast<s64>(timeoutMs) * 10000ll + t;
                    *reinterpret_cast<s64*>(self + SdkOff - 8) = d;
                }
                u64 reqId = (*reinterpret_cast<OriginSDK**>(self + SdkOff))->RegisterRequest(this, seq);
                *reinterpret_cast<u64*>(self + ErrOff - 8) = reqId;
                ((*reinterpret_cast<OriginSDK**>(self + SdkOff))->SendRawXml(
                    reinterpret_cast<ReqPayload*>(self + 0x10)->Serialize(seq).c_str()),
                 *reinterpret_cast<s32*>(self + ErrOff) = LogErr(0, GetErrStr(0),
                    "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\originsdkimpl.cpp",
                    g_nLogBase + 2, "Origin::OriginSDK::SendXml"));

                UniqueLock lock(self + ErrOff + 0x50);
                struct Ticks { s64 v; };
                struct Nsecs { s64 v; };
                s64 rem = *reinterpret_cast<s64*>(self + SdkOff - 8) - XtimeGetTicks();
                XTime xt;
                if (rem <= 0)
                {
                    xt.sec = 0;
                    xt.nsec = 0;
                }
                else
                {
                    Ticks now{ XtimeGetTicks() };
                    Nsecs t0{ now.v * 100ll };
                    t0.v += Nsecs{ rem * 100ll }.v;
                    s64 s = t0.v / 1000000000ll;
                    xt.sec = s;
                    t0.v -= s * 1000000000ll;
                    xt.nsec = static_cast<long>(t0.v);
                }
                struct alignas(16) XTime16 { s64 sec; s32 nsec; s32 pad; } xtAligned;
                *reinterpret_cast<XTime*>(&xtAligned) = xt;
                ReqBase* base = reinterpret_cast<ReqBase*>(this);
                void* cond = self + ErrOff + 0x08;
                while (!base->IsDone())
                {
                    if (!MtxCurrentOwns(lock._mtx))
                        ThrowCppErr(4);
                    s32 w = CndTimedWait(cond, lock._mtx, &xtAligned);
                    if (w != 0 && w != 2)
                        ThrowCErr(w);
                    if (w == 2)
                    {
                        if (!base->IsDone())
                        {
                            {
                                RefGuard guard;
                                (*reinterpret_cast<OriginSDK**>(self + SdkOff))->FindAndRemove(&guard, *reinterpret_cast<u64*>(self + ErrOff - 8));
                            }
                            *reinterpret_cast<s32*>(self + ErrOff) = static_cast<s32>(0xA1080001u);
                            _InterlockedExchange8(reinterpret_cast<volatile char*>(self + ErrOff + 0xA0), 1);
                        }
                        break;
                    }
                }
                return *reinterpret_cast<s32*>(self + ErrOff) == 0;
            }
            *reinterpret_cast<s32*>(self + ErrOff) = static_cast<s32>(0xA0020000u);
            return false;
        }
    };
}

namespace OriginSend {

// @decomp va=0x1410aa6f0 symbol=?SendXml@?$SendReq@$0CAA@$0CLA@$0A@@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_200_2B0 subsys=squirrel_vm
template bool SendReq<0x200, 0x2B0>::SendXml(u32);
// @decomp va=0x1410aa9a0 symbol=?SendXml@?$SendReq@$0BPA@$0CKA@$0A@@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_1F0_2A0 subsys=squirrel_vm
template bool SendReq<0x1F0, 0x2A0>::SendXml(u32);
// @decomp va=0x1410aac50 symbol=?SendXml@?$SendReq@$0BCA@$0BNA@$0A@@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_120_1D0 subsys=squirrel_vm
template bool SendReq<0x120, 0x1D0>::SendXml(u32);
// @decomp va=0x1410aaf00 symbol=?SendXml@?$SendReq@$0BCI@$0BNI@$0A@@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_128_1D8 subsys=squirrel_vm
template bool SendReq<0x128, 0x1D8>::SendXml(u32);
// @decomp va=0x1410ab1b0 symbol=?SendXml@?$SendReq@$0BBA@$0BMA@$0A@@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_110_1C0 subsys=squirrel_vm
template bool SendReq<0x110, 0x1C0>::SendXml(u32);
// @decomp va=0x1410ab460 symbol=?SendXml@?$SendReq@$0BCI@$0BNI@$00@OriginSend@@QEAA_NI@Z status=cleaned name=SendXml_128_1D8_b subsys=squirrel_vm
template bool SendReq<0x128, 0x1D8, 1>::SendXml(u32);
} // namespace OriginSend