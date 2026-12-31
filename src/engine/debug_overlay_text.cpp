#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

struct OverlayDisplay
{
    struct Methods
    {
        void* reserved[37];
        void (*Flush)(OverlayDisplay*);
    }* methods;
};
extern "C" byte g_OverlaySuppressed_14180A1F0;
extern "C" byte g_OverlayReady_14B37D969;
extern "C" OverlayDisplay g_Display_141741310;

struct IOverlayOutput
{
    virtual void Output0() = 0;
    virtual void Output1() = 0;
    virtual void Output2() = 0;
    virtual void Output3() = 0;
    virtual void Output4() = 0;
    virtual void Output5() = 0;
    virtual void Output6() = 0;
    virtual void Output7() = 0;
    virtual void AddText_140208FC0(int, int, int, const char*, ...) = 0;
};

struct IDebugText
{
    virtual void Text0() = 0;
    virtual void Text1() = 0;
    virtual void Text2() = 0;
    virtual void Text3() = 0;
    virtual void AddText_140208FC0(int, int, int, const char*, ...) = 0;
};

// The text interface follows the primary overlay interface. The compiler
// adjusts the receiver and forwards the original variable argument list.
// @decomp va=0x140229218 symbol=?AddText_140208FC0@CIVDebugOverlay@@W7EAAXHHHPEBDZZ status=cleaned name=CIVDebugOverlay::AddText subsys=engine_core
struct __declspec(dllexport) CIVDebugOverlay : IOverlayOutput, IDebugText
{
    void AddText_140208FC0(int, int, int, const char*, ...) override;
    char text[0x400];
    va_list args;
};

static FORCEINLINE void FormatOverlayText(CIVDebugOverlay* overlay, const char* format, va_list args)
{
    overlay->args = args;
    const int written = _vsnprintf(overlay->text, sizeof(overlay->text), format, args);
    if (static_cast<unsigned>(written) > sizeof(overlay->text) - 1)
        PointerOps::ThroughSimd(overlay->text)[sizeof(overlay->text) - 1] = 0;
    overlay->args = nullptr;
    if (!g_OverlaySuppressed_14180A1F0 && g_OverlayReady_14B37D969)
        g_Display_141741310.methods->Flush(&g_Display_141741310);
}

// @decomp va=0x1402086d0 symbol=DebugOverlay_AddEntityTextOverlay status=cleaned name=DebugOverlay_AddEntityTextOverlay subsys=engine_core
extern "C" DECOMP_NOINLINE void DebugOverlay_AddEntityTextOverlay(CIVDebugOverlay* self, int, int, float, int, int, int, int, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FormatOverlayText(self, format, args);
    va_end(args);
}

// @decomp va=0x140208f20 symbol=CIVDebugOverlay_vfunc_9 status=cleaned name=CIVDebugOverlay::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_vfunc_9(CIVDebugOverlay* self, int, int, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FormatOverlayText(self, format, args);
    va_end(args);
}

// @decomp va=0x140208fc0 symbol=?AddText_140208FC0@CIVDebugOverlay@@UEAAXHHHPEBDZZ status=cleaned subsys=engine_core
DECOMP_NOINLINE void CIVDebugOverlay::AddText_140208FC0(int, int, int, const char* format, ...)
{
    va_list values;
    va_start(values, format);
    FormatOverlayText(this, format, values);
    va_end(values);
}
