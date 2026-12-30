#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

namespace Fn14_6F4460 {

struct SpeechStatus {
    u8 pad0[0x0C];
    u32 dwRunningState; // +0x0C (1 = SPRS_DONE)
    u8 pad10[0x30];
};

struct SpeechQueueEntry {
    char szText[0x100]; // +0x00
    u32  nParam;        // +0x100
};

struct ISpVoice {
    void** vtbl;
    long Speak(const wchar_t* pwcs, u32 dwFlags, u32* pulStreamNumber) {
        return ((long (*)(ISpVoice*, const wchar_t*, u32, u32*))vtbl[0xA0 / 8])(this, pwcs, dwFlags, pulStreamNumber);
    }
    long GetStatus(SpeechStatus* pStatus, wchar_t** ppszLastBookmark) {
        return ((long (*)(ISpVoice*, SpeechStatus*, wchar_t**))vtbl[0xB0 / 8])(this, pStatus, ppszLastBookmark);
    }
};

struct ILocalize {
    void** vtbl;
    int ConvertANSIToUnicode(const char* ansi, wchar_t* unicode, int unicodeBufferSizeInBytes) {
        return ((int (*)(ILocalize*, const char*, wchar_t*, int))vtbl[0x68 / 8])(this, ansi, unicode, unicodeBufferSizeInBytes);
    }
};

extern "C" {
    const char* EbisuSDK_GetLanguage(); // 0x140465100
    int sub_14047CBE0(char* dst, int size, const char* fmt, ...); // snprintf
    void sub_14091D210(const char* text); // TTS_Speak
    void sub_1411BD6D0(char* dst, const char* src, size_t count); // strncpy

    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
    __declspec(dllimport) long __stdcall CoCreateInstance(const void* rclsid, void* pUnkOuter, u32 dwClsContext, const void* riid, void** ppv);

    extern u8 g_Global_1412EF638[]; // IID_ISpVoice
    extern u8 g_Global_1412EF648[]; // CLSID_SpVoice
    extern ILocalize* g_Global_14D40B388;
    extern SpeechQueueEntry g_Global_1693B4CA0[]; // 128 entries
    extern ISpVoice* g_Global_14D4DCF90;
    extern u8 g_Global_1641E4900[]; // CRITICAL_SECTION
    extern int g_Global_1666EDE40; // TTS disabled flag
    extern u32 g_Global_1685B4A64; // last speaker/param
    extern u32 g_Global_1693B4C88; // queue write idx
    extern u32 g_Global_1693B4C8C; // queue read idx
}

static __forceinline bool EnsureVoice() {
    if (!g_Global_14D4DCF90) {
        long hr = CoCreateInstance(g_Global_1412EF648, 0, 0x17, g_Global_1412EF638, (void**)&g_Global_14D4DCF90);
        if (hr < 0) {
            g_Global_14D4DCF90 = 0;
            return false;
        }
    }
    return g_Global_14D4DCF90 != 0;
}

static __forceinline bool IsVoiceReady() {
    bool bEmpty = (g_Global_1693B4C8C == g_Global_1693B4C88);
    if (bEmpty && g_Global_14D4DCF90) {
        SpeechStatus status;
        g_Global_14D4DCF90->GetStatus(&status, 0);
        return status.dwRunningState == 1;
    }
    return false;
}

static __forceinline void EnqueueText(const char* text, u32 param) {
    size_t head = g_Global_1693B4C88;
    u32 next = ((u32)head + 1) & 0x7F;
    if (next == g_Global_1693B4C8C)
        return;
    sub_1411BD6D0(g_Global_1693B4CA0[head].szText, text, 0x100);
    size_t idx = g_Global_1693B4C88;
    g_Global_1693B4C88 = next;
    g_Global_1693B4CA0[idx].nParam = param;
}

} // namespace Fn14_6F4460

using namespace Fn14_6F4460;

// Queues or speaks a chat message using Windows SAPI when language is English.
// @decomp va=0x1406f4460 symbol=Func_1406F4460 status=cleaned name=TTS_SpeakChat subsys=client_entities
extern "C" DECOMP_NOINLINE void Func_1406F4460(const char* speaker, u32 param, const char* msg)
{
    EnterCriticalSection(g_Global_1641E4900);
    const char* lang = EbisuSDK_GetLanguage();
    LeaveCriticalSection(g_Global_1641E4900);

    if (strcmp(lang, "english") != 0)
        return;

    if (speaker) {
        char buf[0x400];
        sub_14047CBE0(buf, 0x400, "%s says:", speaker);
        if (g_Global_1666EDE40 == 1)
            return;
        if (EnsureVoice()) {
            if (IsVoiceReady()) {
                wchar_t wbuf[0x400];
                g_Global_14D40B388->ConvertANSIToUnicode(buf, wbuf, 0x800);
                g_Global_14D4DCF90->Speak(wbuf, 1, 0);
                g_Global_1685B4A64 = param;
            } else {
                EnqueueText(buf, param);
            }
        }
    }

    if (g_Global_1666EDE40 == 1)
        return;
    if (!EnsureVoice())
        return;
    if (IsVoiceReady()) {
        sub_14091D210(msg);
        g_Global_1685B4A64 = param;
    } else {
        EnqueueText(msg, param);
    }
}
