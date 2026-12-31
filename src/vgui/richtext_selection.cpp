// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Input
{
    struct Methods
    {
        void* reserved[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[160];
        u16 (*GetFont)(Surface*, const char*);
    }* methods;
};

struct RichText
{
    struct Methods
    {
        void* reserved[245];
        void (*SetFont)(RichText*, u16);
        void* reserved7B0[41];
        bool (*GetSelection)(RichText*, int*, int*);
    }* methods;
    byte panel[0x2f8];
    bool dragging;
    int selectionAnchor;
    byte reserved308[0xc0];
    byte lock[40];
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct CriticalGuard
{
    void* const lock;

    explicit FORCEINLINE CriticalGuard(void* value) : lock(value)
    {
        EnterCriticalSection(lock);
    }

    FORCEINLINE ~CriticalGuard()
    {
        LeaveCriticalSection(lock);
    }
};
}

// @decomp va=0x1404e0050 symbol=RichText_SetFontByName_1404E0050 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_SetFontByName_1404E0050(RichText* text, const char* name)
{
    CriticalGuard guard(text->lock);
    auto* surface = g_Surface_14D40B3B0;
    const auto* methods = text->methods;
    const u16 font = surface->methods->GetFont(surface, name);
    methods->SetFont(text, font);
}

// @decomp va=0x1404e1140 symbol=RichText_EndSelection_1404E1140 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_EndSelection_1404E1140(RichText* text)
{
    CriticalGuard guard(text->lock);
    {
        text->dragging = false;
        g_Input_14D40B3B8->methods->SetMouseCapture(g_Input_14D40B3B8, nullptr);
        alignas(16) int start;
        alignas(16) int end;
        if (text->methods->GetSelection(text, &start, &end))
        {
            const int last = end;
            _ReadBarrier();
            if (last == start)
                text->selectionAnchor = -1;
        }
    }
}
