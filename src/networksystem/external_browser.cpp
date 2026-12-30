#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
extern "C" {
    extern bool g_OverlayAvailable_1634F1699;
    extern bool g_OverlayEnabled_1634F169A;
    extern ConVar* g_MuteOnOverlay_141871428;
    int OpenOverlay_1410A3D00(int, const char*, int, int);
    __declspec(dllimport) void* ShellExecuteA(void*, const char*, const char*, const char*, const char*, int);
}
}

// @decomp va=0x1403307c0 symbol=LaunchExternalWebBrowser status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void LaunchExternalWebBrowser(const char* url, int flags)
{
    if (!g_OverlayAvailable_1634F1699 || !g_OverlayEnabled_1634F169A || (flags & 2))
    {
        ShellExecuteA(nullptr, "open", url, nullptr, nullptr, 1);
        return;
    }
    if (!OpenOverlay_1410A3D00(8, url, 0, 0) && (flags & 1) && g_MuteOnOverlay_141871428->value)
    {
        ConVarRef muted("origin_igo_muting_sound");
        muted.object->methods->SetInt(muted.object, 1);
    }
}
