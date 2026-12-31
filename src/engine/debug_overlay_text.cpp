#include "tier0/platform.h"
#include <stdarg.h>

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
