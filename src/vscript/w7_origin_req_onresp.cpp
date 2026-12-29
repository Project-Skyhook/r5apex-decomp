// @decomp-flags /EHsc /GS /fp:precise
// Origin SDK LSXRequest response handlers

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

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

using namespace OriginReq;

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
