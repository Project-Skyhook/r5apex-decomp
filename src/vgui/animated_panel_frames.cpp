#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* pad[7];
        void* (*GetImage)(Surface*, const char*, bool);
    }* methods;
};
struct AnimatingImagePanel
{
    struct Methods
    {
        void* pad[239];
        void (*AddImage)(AnimatingImagePanel*, void*);
    }* methods;
    byte reserved[0x298];
    int m_nFrame;
    byte pad[13];
    bool m_bForce;
};
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" Surface* g_Surface_14D40B3A8;
}

// @decomp va=0x140484110 symbol=AnimatingImagePanel_LoadFrames status=cleaned name=vgui::AnimatingImagePanel::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnimatingImagePanel_LoadFrames(AnimatingImagePanel* self, const char* baseName, s32 count)
{
    self->m_nFrame = 0;
    for (s32 i = 1; i <= count; ++i)
    {
        char buf[512];
        Format_14047CBE0(buf, 0x200, "%s%d", baseName, i);
        auto surface = g_Surface_14D40B3A8;
        auto methods = self->methods;
        void* image = surface->methods->GetImage(surface, buf, self->m_bForce);
        methods->AddImage(self, image);
    }
}
