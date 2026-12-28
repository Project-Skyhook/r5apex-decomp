// Origin SDK bridge, LSX event/enumeration handlers, and container helpers (squirrel_vm subsystem range)

#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

struct OriginStdString
{
    union
    {
        char buf[16];
        char* ptr;
    };
    u64 size;
    u64 capacity;

    FORCEINLINE const char* c_str() const
    {
        return (capacity < 16) ? buf : ptr;
    }
};

struct OriginSDKInstance
{
    u8 _pad00[0x4B0];
    u64 m_DefaultUser;
    u64 m_DefaultPersona;
    OriginStdString* m_Settings;
};

class IOriginRefCounted
{
public:
    virtual ~IOriginRefCounted() = 0;

    long m_RefCount;
};

class IOriginLSXEvent
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual bool IsComplete() = 0;
    virtual void Slot6() = 0;
    virtual bool HasCallback() = 0;
};

struct OriginLSXEventChallenge
{
    void* vftable;
    u8 _pad08[0x88];
    OriginStdString m_PacketId;
    u8 _padB0[0x30];
    u32 m_ErrorCode;
    u8 _padE4[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXEnumContent
{
    void* vftable;
    u8 _pad08[0x158];
    u32 m_ErrorCode;
    u8 _pad164[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXEnumFriends
{
    void* vftable;
    u8 _pad08[0x118];
    u32 m_ErrorCode;
    u8 _pad124[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXRequest200
{
    void* vftable;
    u8 _pad08[0x1F8];
    u32 m_ErrorCode;
    u8 _pad204[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXRequest1F0
{
    void* vftable;
    u8 _pad08[0x1E8];
    u32 m_ErrorCode;
    u8 _pad1F4[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXRequest128
{
    void* vftable;
    u8 _pad08[0x120];
    u32 m_ErrorCode;
    u8 _pad12C[0xA4];
    s64 m_TimeoutTime;
};

struct OriginLSXRequest110
{
    void* vftable;
    u8 _pad08[0x108];
    u32 m_ErrorCode;
    u8 _pad114[0xA4];
    s64 m_TimeoutTime;
};

struct OriginRBTreeNode
{
    OriginRBTreeNode* left;
    OriginRBTreeNode* parent;
    OriginRBTreeNode* right;
    u8 color;
    u8 isNil;
    u8 _pad1A[6];
    s64 key;
};

struct OriginRBTree
{
    void* _pad00;
    OriginRBTreeNode* head;
};

struct OriginListContainer
{
    void** proxy;
    u64 f08;
    u64 f10;
    u64 f18;
    u64 f20;
};

struct OriginElem68 { u8 data[0x68]; };
struct OriginElem40 { u8 data[0x40]; };
struct OriginElem50 { u8 data[0x50]; };
struct OriginElem110 { u8 data[0x110]; };
struct OriginElem138 { u8 data[0x138]; };
struct OriginElem90 { u8 data[0x90]; };

// ---------------------------------------------------------------------------
// External runtime / Origin SDK symbols
// ---------------------------------------------------------------------------

extern "C" {
    OriginSDKInstance* g_pOriginSDK;

    void Origin_TraceLog(u32 level, const char* msg);
    const char* Origin_GetErrorString(u32 errCode);
    bool Origin_IsSDKInitialized();
    OriginSDKInstance* Origin_GetSDKInstance();
    u32 Origin_HashString(const char* str);
    s64 Origin_GetTimeMs();
    void Origin_AssignResponse(void* dst, void** src);
    void* Origin_AllocMem(size_t size);
    void Origin_DestroyElemA(void* elem);
    void Origin_DestroyElemB(void* elem);
    void Origin_DestroyElemC(void* elem);
    void Origin_DestroyElemD(void* elem);
    void Origin_DestroyElemE(void* elem);
    void Origin_DestroyElemF(void* elem);
    void Origin_DestroyElemG(void* elem);
}

// ---------------------------------------------------------------------------
// Origin SDK core accessors & refcounting
// ---------------------------------------------------------------------------

// @decomp va=0x1410abf80 symbol=OriginSDK_Instance status=cleaned name=Origin::OriginSDK::Instance subsys=squirrel_vm
extern "C" DECOMP_NOINLINE OriginSDKInstance* OriginSDK_Instance()
{
    return g_pOriginSDK;
}

// @decomp va=0x1410ab710 symbol=OriginSDK_IsInitialized status=cleaned name=Origin::OriginSDK::IsInitialized subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool OriginSDK_IsInitialized()
{
    return g_pOriginSDK != nullptr;
}

// @decomp va=0x1410a89a0 symbol=Origin_RefCounted_AddRef status=cleaned name=Origin::RefCounted::AddRef subsys=squirrel_vm
extern "C" DECOMP_NOINLINE long Origin_RefCounted_AddRef(IOriginRefCounted* self)
{
    return _InterlockedExchangeAdd(&self->m_RefCount, 1);
}

// @decomp va=0x1410af570 symbol=Origin_RefCounted_Release status=cleaned name=Origin::RefCounted::Release subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_RefCounted_Release(IOriginRefCounted* self)
{
    if (_InterlockedExchangeAdd(&self->m_RefCount, -1) == 1)
    {
        if (self)
        {
            delete self;
        }
    }
}

// @decomp va=0x1410a2d70 symbol=OriginGetErrorDescription status=cleaned name=OriginGetErrorDescription subsys=squirrel_vm
extern "C" DECOMP_NOINLINE const char* OriginGetErrorDescription(u32 errCode)
{
    Origin_TraceLog(0x03000000u, "OriginGetErrorDescription entered");
    return Origin_GetErrorString(errCode);
}

// @decomp va=0x1410a2cf0 symbol=OriginGetDefaultPersona status=cleaned name=OriginGetDefaultPersona subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 OriginGetDefaultPersona()
{
    Origin_TraceLog(0x03000000u, "OriginGetDefaultPersona entered");
    if (Origin_IsSDKInitialized())
    {
        return Origin_GetSDKInstance()->m_DefaultPersona;
    }
    return 0;
}

// @decomp va=0x1410a2d30 symbol=OriginGetDefaultUser status=cleaned name=OriginGetDefaultUser subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 OriginGetDefaultUser()
{
    Origin_TraceLog(0x03000000u, "OriginGetDefaultUser entered");
    if (Origin_IsSDKInitialized())
    {
        return Origin_GetSDKInstance()->m_DefaultUser;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Origin LSXEvent / LSXEnumeration / LSXRequest methods
// ---------------------------------------------------------------------------

// @decomp va=0x1410ac7d0 symbol=Origin_LSXEvent_Challenge_GetPacketIdHash status=cleaned name=Origin::LSXEvent<lsx::ChallengeT>::GetPacketIdHash subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 Origin_LSXEvent_Challenge_GetPacketIdHash(OriginLSXEventChallenge* self)
{
    return Origin_HashString(self->m_PacketId.c_str()) + 0x5A2566BEu;
}

// @decomp va=0x1410aef00 symbol=Origin_LSXEvent_Challenge_IsTimedOut status=cleaned name=Origin::LSXEvent<lsx::ChallengeT>::IsTimedOut subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXEvent_Challenge_IsTimedOut(OriginLSXEventChallenge* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410aef50 symbol=Origin_LSXRequest200_IsTimedOut status=cleaned name=LSXRequest::IsTimedOut_200 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXRequest200_IsTimedOut(OriginLSXRequest200* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410aefa0 symbol=Origin_LSXRequest1F0_IsTimedOut status=cleaned name=LSXRequest::IsTimedOut_1F0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXRequest1F0_IsTimedOut(OriginLSXRequest1F0* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410aeff0 symbol=Origin_LSXEnum_Content_IsTimedOut status=cleaned name=Origin::LSXEnumeration<lsx::QueryContentT,lsx::QueryContentResponseT,OriginContentT>::IsTimedOut subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXEnum_Content_IsTimedOut(OriginLSXEnumContent* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410af040 symbol=Origin_LSXEnum_Friends_IsTimedOut status=cleaned name=Origin::LSXEnumeration<lsx::QueryFriendsT,lsx::QueryFriendsResponseT,OriginFriendT>::IsTimedOut subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXEnum_Friends_IsTimedOut(OriginLSXEnumFriends* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410af090 symbol=Origin_LSXRequest128_IsTimedOut status=cleaned name=LSXRequest::IsTimedOut_128 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXRequest128_IsTimedOut(OriginLSXRequest128* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410af0e0 symbol=Origin_LSXRequest110_IsTimedOut status=cleaned name=LSXRequest::IsTimedOut_110 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Origin_LSXRequest110_IsTimedOut(OriginLSXRequest110* self)
{
    IOriginLSXEvent* ev = reinterpret_cast<IOriginLSXEvent*>(self);
    if (!ev->IsComplete())
    {
        s64 now = Origin_GetTimeMs();
        if (self->m_TimeoutTime < now)
        {
            if (self->m_ErrorCode == 0)
            {
                self->m_ErrorCode = 0xA1080001u;
            }
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410b0220 symbol=Origin_LSXRequest_SetResp1E0 status=cleaned name=LSXRequest::SetResponse_1E0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetResp1E0(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0x1E0, &resp);
}

// @decomp va=0x1410b0240 symbol=Origin_LSXRequest_SetResp1D0 status=cleaned name=LSXRequest::SetResponse_1D0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetResp1D0(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0x1D0, &resp);
}

// @decomp va=0x1410b0260 symbol=Origin_LSXRequest_SetResp140 status=cleaned name=LSXRequest::SetResponse_140 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetResp140(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0x140, &resp);
}

// @decomp va=0x1410b0280 symbol=Origin_LSXRequest_SetResp100 status=cleaned name=LSXRequest::SetResponse_100 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetResp100(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0x100, &resp);
}

// @decomp va=0x1410b02a0 symbol=Origin_LSXRequest_SetResp108 status=cleaned name=LSXRequest::SetResponse_108 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetResp108(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0x108, &resp);
}

// @decomp va=0x1410b02c0 symbol=Origin_LSXRequest_SetRespF0 status=cleaned name=LSXRequest::SetResponse_F0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_LSXRequest_SetRespF0(u8* self, void* resp)
{
    Origin_AssignResponse(self + 0xF0, &resp);
}

// ---------------------------------------------------------------------------
// Origin vector range destructors
// ---------------------------------------------------------------------------

// @decomp va=0x1410b3bb0 symbol=Origin_DestroyRange_68A status=cleaned name=Origin::DestroyRange_68A subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_68A(OriginElem68* first, OriginElem68* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemA(first);
    }
}

// @decomp va=0x1410b3bf0 symbol=Origin_DestroyRange_68B status=cleaned name=Origin::DestroyRange_68B subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_68B(OriginElem68* first, OriginElem68* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemB(first);
    }
}

// @decomp va=0x1410b3e20 symbol=Origin_DestroyRange_40 status=cleaned name=Origin::DestroyRange_40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_40(OriginElem40* first, OriginElem40* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemC(first);
    }
}

// @decomp va=0x1410b3f40 symbol=Origin_DestroyRange_50 status=cleaned name=Origin::DestroyRange_50 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_50(OriginElem50* first, OriginElem50* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemC(first);
    }
}

// @decomp va=0x1410b3fc0 symbol=Origin_DestroyRange_68D status=cleaned name=Origin::DestroyRange_68D subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_68D(OriginElem68* first, OriginElem68* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemD(first);
    }
}

// @decomp va=0x1410b3c70 symbol=Origin_DestroyRange_110 status=cleaned name=Origin::DestroyRange_110 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_110(OriginElem110* first, OriginElem110* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemE(first);
    }
}

// @decomp va=0x1410b3de0 symbol=Origin_DestroyRange_138 status=cleaned name=Origin::DestroyRange_138 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_138(OriginElem138* first, OriginElem138* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemF(first);
    }
}

// @decomp va=0x1410b4000 symbol=Origin_DestroyRange_90 status=cleaned name=Origin::DestroyRange_90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyRange_90(OriginElem90* first, OriginElem90* last)
{
    for (; first != last; ++first)
    {
        Origin_DestroyElemG(first);
    }
}
