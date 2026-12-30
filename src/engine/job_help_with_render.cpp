#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x540 / 8];
        void (*BeginHelp)(MaterialSystem*);
        void (*EndHelp)(MaterialSystem*);
    }* methods;
};

struct FileSystem
{
    struct Methods
    {
        void* reserved[0x290 / 8];
        void (*FinishHelp)(FileSystem*, int);
        void* reserved1[4];
        bool (*CanFinishHelp)(FileSystem*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* reserved[11];
        void (*Transition)(Engine*, int, int);
    }* methods;
};

struct Lock
{
    u32 ownerAndFlags;
};

struct IntConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" FileSystem* g_FileSys_14D40B390;
extern "C" Engine g_Engine_141741310;
extern "C" IntConVar* g_JobHelpMode_141F075A8;
extern "C" bool g_DisableRenderHelp_16709DDDF;
extern "C" int g_JobsPending_1634F445C;
extern "C" unsigned g_GameThread_14171BC88;

extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" u64 g_Pending_167ED7BC0;
extern "C" u16 g_Read_167ED7C6C;
extern "C" u16 g_Write_167ED7C6E;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool WaitForLock_14045C070(Lock*);
extern "C" bool Help_14045BAC0(bool (*)(Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_140441220();
extern "C" void RefreshHelpState_140341D40();

__forceinline void ReleaseRenderHelpLock()
{
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}
}

// @decomp va=0x1403420b0 symbol=JT_HelpWithAnything status=cleaned name=JT_HelpWithAnything subsys=network
extern "C" DECOMP_NOINLINE void JT_HelpWithAnything(bool includeRenderHelp)
{
    const bool flushRender = !g_DisableRenderHelp_16709DDDF;
    g_MaterialSystem_14D40B378->methods->BeginHelp(g_MaterialSystem_14D40B378);
    for (;;)
    {
        if ((!includeRenderHelp || g_DisableRenderHelp_16709DDDF) &&
            g_FileSys_14D40B390->methods->CanFinishHelp(g_FileSys_14D40B390))
        {
            const int pending = g_JobsPending_1634F445C;
            _ReadWriteBarrier();
            if (!pending)
                break;
        }
        if (GetCurrentThreadId() != g_GameThread_14171BC88)
            g_Engine_141741310.methods->Transition(&g_Engine_141741310, -1, 0);
        if (!g_DisableRenderHelp_16709DDDF && (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E))
        {
            if (!g_LockHeld_167208B0C)
            {
                TryLock_14045C0A0(&g_RenderLock_167ED7BE0);
                g_LockHeld_167208B0C = true;
            }
            const u64 tlsOffset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(8));
            // Thread index is stored at byte 8 of the engine TLS block.
            auto* tls = reinterpret_cast<const volatile u64*>(__readgsqword(0x58));
            auto base = *tls;
            unsigned value;
            _addcarry_u32(0, g_RenderLock_167ED7BE0.ownerAndFlags, 0, &value);
            unsigned thread;
            _addcarry_u32(0, *reinterpret_cast<const unsigned*>(tlsOffset + base), 0, &thread);
            unsigned owner;
            _addcarry_u32(0, _mm_cvtsi128_si32(_mm_cvtsi32_si128(value)) & 63, 0, &owner);
            _ReadBarrier();
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owner)) == _mm_cvtsi128_si32(_mm_cvtsi32_si128(thread)))
            {
                Update_140441220();
                g_LockHeld_167208B0C = false;
                ReleaseRenderHelpLock();
            }
        }
        RefreshHelpState_140341D40();
        Help_14045BAC0(nullptr, nullptr, ~u64(0), g_JobHelpMode_141F075A8->value ? ~u64(0) : 0);
    }

    if (includeRenderHelp && flushRender && (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E))
    {
        if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
            !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
        {
            HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
        }
        Update_140441220();
        ReleaseRenderHelpLock();
    }
    g_FileSys_14D40B390->methods->FinishHelp(g_FileSys_14D40B390, 32);
    return g_MaterialSystem_14D40B378->methods->EndHelp(g_MaterialSystem_14D40B378);
}
