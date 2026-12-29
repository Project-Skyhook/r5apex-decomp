#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall SetRectRgn(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetViewportOrgEx(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void*, void*);

namespace
{
struct Context
{
    byte reserved[8];
    void* dc;
    byte pad[0x18];
    void* clip;
};
struct Client
{
    struct Methods
    {
        void* slots[8];
        void (*GetInsets)(Client*, int*, int*, int*, int*);
        void (*GetClip)(Client*, int*, int*, int*, int*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots[2];
        Context* (*GetContext)(Panel*);
        void* gap[15];
        void (*GetSize)(Panel*, int*, int*);
        void* gap2[6];
        void (*GetPos)(Panel*, int*, int*);
        void* gap3[19];
        Panel* (*Parent)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct Surface
{
    struct Methods
    {
        void* slots[189];
        void (*SetPanel)(Surface*, Panel*);
    }* methods;
    byte reserved[0x50];
    Panel* current;
    byte pad[0xf0];
    void* texture;
};
struct Rect
{
    int x, y, right, bottom;
};
}

// @decomp va=0x140514e60 symbol=WinSurface_Push_140514E60 status=cleaned name=CWin32Surface::PushMakeCurrent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void WinSurface_Push_140514E60(Surface* self, Panel* panel, bool useInsets)
{
    Panel* root = panel;
    while (root && !root->methods->GetContext(root))
        root = root->methods->Parent(root);
    self->methods->SetPanel(self, root);
    self->texture = nullptr;
    Rect insets;
    panel->client->methods->GetInsets(panel->client, &insets.x, &insets.y, &insets.right, &insets.bottom);
    if (!useInsets)
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&insets), _mm_setzero_si128());
    Rect base, bounds, clip;
    self->current->methods->GetPos(self->current, &base.x, &base.y);
    self->current->methods->GetSize(self->current, &base.right, &base.bottom);
    base.right += base.x;
    base.bottom += base.y;
    panel->methods->GetPos(panel, &bounds.x, &bounds.y);
    panel->methods->GetSize(panel, &bounds.right, &bounds.bottom);
    bounds.right += bounds.x;
    bounds.bottom += bounds.y;
    panel->client->methods->GetClip(panel->client, &clip.x, &clip.y, &clip.right, &clip.bottom);
    if (self->current == panel)
        SetViewportOrgEx(self->current->methods->GetContext(self->current)->dc, insets.x, insets.y, nullptr);
    else
        SetViewportOrgEx(self->current->methods->GetContext(self->current)->dc,
            bounds.x - base.x + insets.x, bounds.y - base.y + insets.y, nullptr);
    int left = clip.x - base.x;
    int top = clip.y - base.y;
    int right = clip.right - insets.right - base.x;
    int bottom = clip.bottom - insets.bottom - base.y;
    SetRectRgn(self->current->methods->GetContext(self->current)->clip, left, top, right, bottom);
    union { u64 address; Panel* ptr; };
    _addcarry_u64(0, u64(self->current), 0, &address);
    Panel* current = reinterpret_cast<Panel*>(address);
    Context* ctx = self->current->methods->GetContext(reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(current)))));
    auto dc = current->methods->GetContext(current)->dc;
    SelectObject(dc, static_cast<volatile Context*>(ctx)->clip);
}
