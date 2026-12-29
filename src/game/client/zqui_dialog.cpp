// Client UI: activates a modal dialog and updates input capture state.
#include "tier0/platform.h"

namespace
{
struct Dialog
{
    struct Methods
    {
        void* (*Handle)(Dialog*);
        void* slots[140];
        void (*SetVisible)(Dialog*, bool);
        void (*SetEnabled)(Dialog*, bool);
        void* slots2[127];
        void (*SetActive)(Dialog*, bool);
    }* methods;

    template<class T> FORCEINLINE T& Field(unsigned offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
};

struct Surface
{
    struct Methods
    {
        void* slots[64];
        void (*CreatePopup)(Surface*, void*, bool, bool, bool, bool, bool);
        void* slots2[9];
        void (*SetCursorVisible)(Surface*, bool);
    }* methods;
};

struct DialogBuffer { byte data[0x408]; };
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" bool g_RestoreInput_14D4D975E;
extern "C" Dialog* g_Dialog_14D4DCFE8;
extern "C" int g_BufferIndex_14D4DCFB8;
extern "C" DialogBuffer g_Buffers_1693BE1B0[];
extern "C" DialogBuffer *g_WriteBuffer_14D4DCFC0, *g_ReadBuffer_14D4DCFD0;
extern "C" void ResetDialog_14094AFE0(Dialog*);
extern "C" void RefreshDialog_140949A90();
}

// @decomp va=0x14094ac10 symbol=ActivateDialog_14094AC10 status=cleaned name=ActivateDialog subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ActivateDialog_14094AC10(Dialog* __restrict self)
{
    auto surface = g_Surface_14D40B3B0;
    surface->methods->CreatePopup(surface, self->methods->Handle(self), false, false, false, true, true);
    self->methods->SetActive(self, true);
    self->methods->SetVisible(self, true);
    self->Field<bool>(0x713) = false;
    self->Field<u64>(0x778) = 0;
    self->Field<u64>(0x770) = 0;
    self->Field<u64>(0x758) = 0;
    self->Field<int>(0x768) = -1;
    self->Field<u16>(0x76c) = 0;
    self->Field<byte>(0x76e) = 0;
    self->Field<byte>(0x7a1) = 0;
    self->Field<u64>(0x7a4) = 0;
    self->Field<u64>(0x7ac) = 0;
    self->Field<u64>(0x7b4) = 0;
    self->Field<u64>(0x7c0) = 0;
    self->Field<u64>(0x7c8) = 0;
    self->Field<u64>(0x7d0) = 0;
    self->Field<u64>(0x7d8) = 0;
    self->Field<u64>(0x7e0) = 0;
    self->Field<u16>(0x7e8) = 0;
    self->Field<u32>(0x7ec) = 0;
    self->Field<u64>(0x7f0) = 0;
    if (g_RestoreInput_14D4D975E)
    {
        g_RestoreInput_14D4D975E = false;
        self->methods->SetEnabled(self, true);
        g_Surface_14D40B3B0->methods->SetCursorVisible(g_Surface_14D40B3B0, true);
        g_Dialog_14D4DCFE8->methods->SetEnabled(g_Dialog_14D4DCFE8, true);
    }
    self->Field<bool>(0x764) = false;
    ResetDialog_14094AFE0(self);
    g_BufferIndex_14D4DCFB8 = !g_BufferIndex_14D4DCFB8;
    g_WriteBuffer_14D4DCFC0 = &g_Buffers_1693BE1B0[g_BufferIndex_14D4DCFB8];
    g_ReadBuffer_14D4DCFD0 = &g_Buffers_1693BE1B0[g_BufferIndex_14D4DCFB8 ^ 1];
    RefreshDialog_140949A90();
}
