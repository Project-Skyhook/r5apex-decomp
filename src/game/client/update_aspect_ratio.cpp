#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_numeric.h"

namespace
{
static __forceinline unsigned char NarrowWord(unsigned char x)
{
    unsigned char n;
    _addcarry_u8(0, x, 0, &n);
    return n;
}
struct RenderSysVtbl
{
    u8 m_pad00[0x180];
    u8* (*GetMode)(void* self);
};

struct RenderSys
{
    RenderSysVtbl* vtbl;
};

struct DisplaySysVtbl
{
    u8 m_pad00[0x18];
    void (*GetDims)(void* self, s32* outW, s32* outH);
};

struct DisplaySys
{
    DisplaySysVtbl* vtbl;
};
extern "C" RenderSys* g_pRenderSys_14D40B378;
extern "C" DisplaySys* g_pDisplaySys_14D415018;
extern "C" s32 Display_GetRatio_1403684F0(s32 w, s32 h);
extern "C" void Display_SetMode_140948BB0(void* obj, const char* str);
extern "C" void Display_Apply_1409AD2F0(void* info);
struct Menu
{
    byte reserved[0x400];
    void* target;
};
extern "C" Menu* GetMenu_1407861B0(ScriptNumeric::Value*);
}
// @decomp va=0x140788f70 symbol=Display_UpdateAspectRatio_140788F70 status=cleaned name=Display_UpdateAspectRatio subsys=client_entities
extern "C" DECOMP_NOINLINE void Display_UpdateAspectRatio_140788F70(ScriptNumeric::Value* value)
{
    auto* info = GetMenu_1407861B0(value);
    if (!info)
        return;
    u8* mode = g_pRenderSys_14D40B378->vtbl->GetMode(g_pRenderSys_14D40B378);
    if (mode && (NarrowWord(mode[0x14] & 1)))
        return;
    s32 w, h;
    g_pDisplaySys_14D415018->vtbl->GetDims(g_pDisplaySys_14D415018, &w, &h);
    s32 ratio = Display_GetRatio_1403684F0(w, h);
    auto* target = info->target;
    char buf[2];
    buf[0] = static_cast<char>(ratio + '0');
    buf[1] = '\0';
    Display_SetMode_140948BB0(target, buf);
    Display_Apply_1409AD2F0(info);
}
