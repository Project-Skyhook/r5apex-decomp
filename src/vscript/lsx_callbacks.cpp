// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace OriginCallbacks
{
struct Request
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual bool IsReady() = 0;
    virtual void Slot6() = 0;
    virtual bool HasCallback() = 0;
};

template<size_t ResponseOffset, size_t ErrorOffset>
struct LSXRequest : Request
{
    u8 request[ResponseOffset - sizeof(Request)];
    u8 response[ErrorOffset - ResponseOffset];
    u32 error;
    u8 reserved[0xa4];
    s64 timeout;
    void* converter;
    u32 (*convert)(void*, Request*, void*, u64*, void*);
    void* callback;
    void* context;
    u64 count;
    u8 result[8];
};

extern "C" const char* Origin_GetErrorString(u32);
extern "C" s32 Origin_ReportError(u32, const char*, const char*, s32, const char*);
extern "C" const char RequestHeader_1412A7B30[];

template<class T>
static FORCEINLINE s32 DoCallback(T* self, s32 (*invoke)(Request*), const char* functionName)
{
    if (self->HasCallback())
    {
        const bool ready = self->IsReady();
        const u32 error = self->error;
        if (ready)
        {
            if (!error)
                self->error = self->convert(self->converter, self, self->result, &self->count, self->response);
        }
        else if (error <= 0u)
        {
            // With no error and no response yet, return the pending status.
            return error + 1;
        }
        invoke(self);
    }
    return Origin_ReportError(0, Origin_GetErrorString(0), RequestHeader_1412A7B30, 209, functionName);
}

extern "C" s32 Invoke_1410AA450(Request*);
extern "C" s32 Invoke_1410AA4C0(Request*);
extern "C" s32 Invoke_1410AA530(Request*);
extern "C" s32 Invoke_1410AA5A0(Request*);
extern "C" s32 Invoke_1410AA610(Request*);
extern "C" s32 Invoke_1410AA680(Request*);
extern "C" const char GetInternetConnectedStateLabel_1412A7BE0[];
extern "C" const char GetAllGameInfoLabel_1412A7D60[];
extern "C" const char GetGameInfoLabel_1412A7ED0[];
extern "C" const char GetGameInfoStringLabel_1412A8030[];
extern "C" const char GetSettingLabel_1412A8190[];
extern "C" const char GetSettingStringLabel_1412A82F0[];
extern "C" const char GetAuthCodeLabel_1412A8440[];
extern "C" const char GetConfigLabel_1412A8580[];
extern "C" const char ChallengeResponseLabel_1412A87A0[];
}

using namespace OriginCallbacks;

// @decomp va=0x1410a9eb0 symbol=LSXRequest_ChallengeResponse_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_ChallengeResponse_DoCallback(LSXRequest<0x158, 0x200>* self)
{
    return DoCallback(self, Invoke_1410AA450, ChallengeResponseLabel_1412A87A0);
}

// @decomp va=0x1410a9f50 symbol=LSXRequest_GetAllGameInfo_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetAllGameInfo_DoCallback(LSXRequest<0x80, 0x1f0>* self)
{
    return DoCallback(self, Invoke_1410AA4C0, GetAllGameInfoLabel_1412A7D60);
}

// @decomp va=0x1410a9ff0 symbol=LSXRequest_GetAuthCode_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetAuthCode_DoCallback(LSXRequest<0xb8, 0x160>* self)
{
    return DoCallback(self, Invoke_1410AA530, GetAuthCodeLabel_1412A8440);
}

// @decomp va=0x1410aa090 symbol=LSXRequest_GetConfig_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetConfig_DoCallback(LSXRequest<0x80, 0x120>* self)
{
    return DoCallback(self, Invoke_1410AA5A0, GetConfigLabel_1412A8580);
}

// @decomp va=0x1410aa130 symbol=LSXRequest_GetGameInfoString_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetGameInfoString_DoCallback(LSXRequest<0x80, 0x128>* self)
{
    return DoCallback(self, Invoke_1410AA610, GetGameInfoStringLabel_1412A8030);
}

// @decomp va=0x1410aa1d0 symbol=LSXRequest_GetGameInfo_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetGameInfo_DoCallback(LSXRequest<0x80, 0x128>* self)
{
    return DoCallback(self, Invoke_1410AA610, GetGameInfoLabel_1412A7ED0);
}

// @decomp va=0x1410aa270 symbol=LSXRequest_GetInternetConnectedState_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetInternetConnectedState_DoCallback(LSXRequest<0x80, 0x110>* self)
{
    return DoCallback(self, Invoke_1410AA680, GetInternetConnectedStateLabel_1412A7BE0);
}

// @decomp va=0x1410aa310 symbol=LSXRequest_GetSettingString_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetSettingString_DoCallback(LSXRequest<0x80, 0x128>* self)
{
    return DoCallback(self, Invoke_1410AA610, GetSettingStringLabel_1412A82F0);
}

// @decomp va=0x1410aa3b0 symbol=LSXRequest_GetSetting_DoCallback status=cleaned name=LSXRequest::vfunc_9 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 LSXRequest_GetSetting_DoCallback(LSXRequest<0x80, 0x128>* self)
{
    return DoCallback(self, Invoke_1410AA610, GetSettingLabel_1412A8190);
}
