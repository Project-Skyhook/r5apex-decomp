// @decomp-flags /EHsc /GS /fp:precise
// Origin SDK LSXRequest SendXml wait helpers

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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

using namespace OriginSend;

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
