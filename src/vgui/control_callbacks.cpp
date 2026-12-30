#include "tier0/platform.h"

struct Button;
struct ListItemRef;

extern "C" void Button_HandleActivation_140499B10(Button*, int);
extern "C" int FileList_SortByKey(void*, ListItemRef*, ListItemRef*, const char*);
extern "C" int FileList_SortByNumber_1404A0BD0(void*, ListItemRef*, ListItemRef*, const char*);

// @decomp va=0x1404a0d30 size=12 symbol=FileList_CompareSize status=cleaned
extern "C" DECOMP_NOINLINE int FileList_CompareSize(void* self, ListItemRef* a, ListItemRef* b)
{
    return FileList_SortByNumber_1404A0BD0(self, a, b, "filesizeint");
}

// @decomp va=0x1404a0d40 size=21 symbol=FileList_CompareModified status=cleaned
extern "C" DECOMP_NOINLINE int FileList_CompareModified(void* self, ListItemRef* a, ListItemRef* b)
{
    return FileList_SortByNumber_1404A0BD0(self, b, a, "modifiedint");
}

// @decomp va=0x1404a0d60 size=12 symbol=FileList_CompareAttributes status=cleaned
extern "C" DECOMP_NOINLINE int FileList_CompareAttributes(void* self, ListItemRef* a, ListItemRef* b)
{
    return FileList_SortByKey(self, a, b, "attributes");
}

// @decomp va=0x1404a0d70 size=12 symbol=FileList_CompareType status=cleaned
extern "C" DECOMP_NOINLINE int FileList_CompareType(void* self, ListItemRef* a, ListItemRef* b)
{
    return FileList_SortByKey(self, a, b, "type");
}

// @decomp va=0x1404a38a0 size=14 symbol=FrameSystemButton_Activate status=cleaned
extern "C" DECOMP_NOINLINE void FrameSystemButton_Activate(Button* self, int code)
{
    if (reinterpret_cast<byte*>(self)[0x4b8])
        Button_HandleActivation_140499B10(self, code);
}

namespace
{
struct Interface
{
    const void* const* methods;

    template<class Result, class... Args>
    FORCEINLINE Result Invoke(size_t slot, Args... args)
    {
        using Method = Result (*)(Interface*, Args...);
        return reinterpret_cast<Method>(methods[slot])(this, args...);
    }
};

struct ClientMode
{
    byte pad[0x10];
    Interface* viewport;
};
}

extern "C" Interface g_EngineVGui_141741310;
extern "C" Interface* g_ViewSetting_141742CA8;
extern "C" Interface* g_ClientUI_14D415040;
extern "C" Interface g_RenderTargets_164323250;
extern "C" void (*g_ClientCallback_14D410A38)();

// @decomp va=0x140281de0 size=18 symbol=EngineVGui_281de0 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281de0()
{
    g_EngineVGui_141741310.Invoke<void>(6);
}

// @decomp va=0x140281e00 size=23 symbol=EngineVGui_281e00 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281e00()
{
    g_EngineVGui_141741310.Invoke<void>(49, true);
}

// @decomp va=0x140281e20 size=23 symbol=EngineVGui_281e20 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281e20()
{
    g_EngineVGui_141741310.Invoke<void>(50, false);
}

// @decomp va=0x140281e40 size=23 symbol=EngineVGui_281e40 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281e40()
{
    g_EngineVGui_141741310.Invoke<void>(50, true);
}

// @decomp va=0x140281e60 size=23 symbol=EngineVGui_281e60 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281e60()
{
    g_EngineVGui_141741310.Invoke<void>(49, false);
}

// @decomp va=0x140281e80 size=21 symbol=EngineVGui_281e80 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_281e80()
{
    g_EngineVGui_141741310.Invoke<void>(31);
}

// @decomp va=0x140286a70 size=22 symbol=RenderView_Setting1 status=cleaned
extern "C" DECOMP_NOINLINE void RenderView_Setting1()
{
    g_ViewSetting_141742CA8->Invoke<void>(16, 1);
}

// @decomp va=0x140286a90 size=19 symbol=RenderView_Setting0 status=cleaned
extern "C" DECOMP_NOINLINE void RenderView_Setting0()
{
    g_ViewSetting_141742CA8->Invoke<void>(16, 0);
}

// @decomp va=0x1405b4a30 size=21 symbol=CBaseClientRenderTargets_ShutdownClientRenderTargets status=cleaned
extern "C" DECOMP_NOINLINE void CBaseClientRenderTargets_ShutdownClientRenderTargets()
{
    g_RenderTargets_164323250.Invoke<void>(21);
}

// @decomp va=0x1405b92f0 size=14 symbol=ClientModeShared_GetViewportAnimationController status=cleaned
extern "C" DECOMP_NOINLINE void* ClientModeShared_GetViewportAnimationController(ClientMode* self)
{
    return self->viewport->Invoke<void*>(275);
}

// @decomp va=0x1405b9300 size=7 symbol=ClientModeShared_RunCallback status=cleaned
extern "C" DECOMP_NOINLINE void ClientModeShared_RunCallback()
{
    g_ClientCallback_14D410A38();
}

// @decomp va=0x1405b9310 size=17 symbol=ClientModeShared_ForwardUI status=cleaned
extern "C" DECOMP_NOINLINE void ClientModeShared_ForwardUI()
{
    g_ClientUI_14D415040->Invoke<void>(310);
}
