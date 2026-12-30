// @decomp-ltcg
// Network system: Origin server token refresh helper.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace OriginRefreshServerToken
{
struct ConVarParent
{
    u8 pad00[0x58];
    const char* m_pszString;
};

struct ConVarIntParent
{
    u8 pad00[0x6C];
    int m_nValue;
};

struct ConVarRef
{
    int m_nFlags;
    u8 pad04[0x0c];
    ConVarParent* m_pParent;
};

struct CUtlBuffer
{
    u8* m_pMemory;
    ptrdiff_t m_nAllocationCount;
    ptrdiff_t m_nGrowSize;
    ptrdiff_t m_Get;
    ptrdiff_t m_Put;
    u8 m_Error;
    u8 m_Flags;
    int m_nTab;
    ptrdiff_t m_nMaxPut;
    ptrdiff_t m_nOffset;
};

extern "C"
{
extern ConVarRef g_HostCvar_141739D08;
extern ConVarIntParent* g_EnableCvar_141871B78;
extern u8 g_StateFlag_1634F1690;
extern u8 g_BusyFlag_1634F169C;
extern u8 g_SendFlag1_1634F169D;
extern u8 g_SendFlag2_1634F169E;
extern int g_Pending_1634F16A8;
extern u64 g_UserId_1634F16B0;
extern double g_LastTime_1634F16D0;
extern int g_Interval_1634F16D8;
extern u32 g_Handle1_1634F1710;
extern char g_Url1_1634F1714[];
extern u8* g_Buf1Mem_1634F1B18;
extern int g_Buf1Put_1634F1B38;
extern u32 g_Handle2_1634F1B70;
extern char g_Url2_1634F2B74[];
struct BufWrap { u8 pad[8]; CUtlBuffer buf; };
extern __declspec(align(16)) BufWrap g_Buf2Wrap_1634F2F70;
extern u8 g_Ready1_1634F30D8;
extern char g_NucleusToken_1634F31D8[];
extern char g_EnvStr_1634F375C[];

extern const char* sub_140234FA0();
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void ResponseCallback1_14032F400(void*);
extern void ResponseCallback2_14032F4F0(void*);
extern double Plat_FloatTime_140466C00();
extern int Format_14047CBE0(char*, size_t, const char*, ...);
extern void CUtlBuffer_SeekPut_14047F070(CUtlBuffer*, int);
}

extern "C" volatile uintptr_t g_LiveParamSink;
static DECOMP_NOINLINE void HttpSendRequest_14032A310(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    (void)unused2;
    (void)unused3;
    (void)unused4;
    uintptr_t s = 0;
    s ^= reinterpret_cast<uintptr_t>(handle);
    s ^= reinterpret_cast<uintptr_t>(host);
    s ^= reinterpret_cast<uintptr_t>(method);
    s ^= reinterpret_cast<uintptr_t>(url);
    s ^= static_cast<uintptr_t>(flags);
    s ^= reinterpret_cast<uintptr_t>(headers);
    s ^= reinterpret_cast<uintptr_t>(body);
    s ^= static_cast<uintptr_t>(bodyLen);
    s ^= static_cast<uintptr_t>(isMultipart);
    s ^= reinterpret_cast<uintptr_t>(callback);
    s ^= reinterpret_cast<uintptr_t>(userData);
    s ^= reinterpret_cast<uintptr_t>(userData2);
    s ^= static_cast<uintptr_t>(priority);
    s ^= static_cast<uintptr_t>(timeout);
    g_LiveParamSink = s;
}

static FORCEINLINE const char* GetConVarString(const ConVarRef& cv, const char* fallback)
{
    if (cv.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* s = cv.m_pParent->m_pszString;
    return s ? s : fallback;
}
} // namespace OriginRefreshServerToken

using namespace OriginRefreshServerToken;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    OriginRefreshServerToken::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x14032f5a0 symbol=Origin_RefreshServerToken_14032F5A0 status=cleaned name=Origin_RefreshServerToken subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Origin_RefreshServerToken_14032F5A0()
{
    if (g_SendFlag1_1634F169D)
    {
        const char* host = GetConVarString(g_HostCvar_141739D08, "");
        HttpSendRequest_14032A310(
            &g_Handle1_1634F1710, ResponseCallback1_14032F400, host, 0,
            "POST", nullptr, g_Url1_1634F1714,
            0, nullptr, g_Buf1Mem_1634F1B18, g_Buf1Put_1634F1B38,
            1, ResponseCallback1_14032F400, nullptr,
            nullptr, 0, 0, 0);
    }

    if (g_EnableCvar_141871B78->m_nValue != 0)
    {
        double now = Plat_FloatTime_140466C00();
        if (g_Ready1_1634F30D8 && g_NucleusToken_1634F31D8[0])
        {
            if (!g_SendFlag2_1634F169E)
            {
                if (now <= g_LastTime_1634F16D0 + static_cast<double>(g_Interval_1634F16D8))
                    return;
                if (!g_StateFlag_1634F1690 || g_Pending_1634F16A8 || g_BusyFlag_1634F169C || g_SendFlag1_1634F169D)
                    return;

                g_SendFlag2_1634F169E = 1;
                Format_14047CBE0(
                    g_Url2_1634F2B74, 0x400,
                    "nucleus-oauth.php?qt=origin-refreshtoken&type=refresh_token&token=%s&proto=0&json=1&&env=%s&userId=%llx",
                    g_NucleusToken_1634F31D8, g_EnvStr_1634F375C, g_UserId_1634F16B0);

                g_Buf2Wrap_1634F2F70.buf.m_Flags |= 5;
                g_Buf2Wrap_1634F2F70.buf.m_Error = 0;
                g_Buf2Wrap_1634F2F70.buf.m_Get = 0;
                g_Buf2Wrap_1634F2F70.buf.m_Put = 0;
                g_Buf2Wrap_1634F2F70.buf.m_nOffset = 0;
                g_Buf2Wrap_1634F2F70.buf.m_nMaxPut = -1;
                CUtlBuffer_SeekPut_14047F070(&g_Buf2Wrap_1634F2F70.buf, 0);

                AppendMultipartField_140328590(&g_Buf2Wrap_1634F2F70.buf, "entitlements", sub_140234FA0());
            }
        }
    }

    if (g_SendFlag2_1634F169E)
    {
        const char* host = GetConVarString(g_HostCvar_141739D08, "");
        HttpSendRequest_14032A310(
            &g_Handle2_1634F1B70, ResponseCallback2_14032F4F0, host, 0,
            "POST", nullptr, g_Url2_1634F2B74,
            0, nullptr, g_Buf2Wrap_1634F2F70.buf.m_pMemory, static_cast<int>(g_Buf2Wrap_1634F2F70.buf.m_Put),
            1, ResponseCallback2_14032F4F0, nullptr,
            nullptr, 0, 0, 5);
    }
}
