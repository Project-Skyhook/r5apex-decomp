#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ScriptHud
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* head[24];
        const char* (*Name)(Panel*);
        void* reserved[14];
        bool (*IsVisible)(Panel*);
        void* pad[157];
        bool (*HasColor)(Panel*);
        void* gap[44];
        void (*GetColor)(Panel*, byte*);
    }* methods;
    byte pad[0xd8];
    Color color;
};
struct Element
{
    void* methods;
    void* links[3];
    void* reserved;
    Panel* panel;
    s64 script;
    void* hud;
    void* data[4];
    char name[64];
    bool visible;
    int z;
    u32 flags;
    byte pad[4];
    float angle, scaleX, scaleY;
    bool clamp, enabled;
    float size[4];
    byte gap[48];
    float position[4];
    byte gap2[12];
    bool hasEntity, pending, hidden, active;
    byte gap3[20];
    union
    {
        u32 color;
        byte rgba[4];
    };
    int handle;
    float offset[3], center[2];
    void* other;
    void* autoText;
    float alpha;
    struct Channel { void* fields[4]; } channels[7];
    void* extra[5];
};
static_assert(offsetof(Element, channels)==0x168 && offsetof(Element, extra)==0x248, "HUD element layout");
static_assert(offsetof(Panel::Methods, HasColor)==0x628 && offsetof(Panel::Methods, GetColor)==0x790, "Panel color methods");
extern "C" byte Methods_1414912D0[];
extern "C" void CClientScriptHudElement_SetPanel(Element*, Panel*);
}
using namespace ScriptHud;

// @decomp va=0x14097d590 symbol=ConstructHudElement_14097D590 status=cleaned name=ConstructHudElement subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Element* ConstructHudElement_14097D590(Element* e, Panel* panel, void* hud)
{
    e->methods = Methods_1414912D0;
    e->links[0] = nullptr;
    e->links[1] = nullptr;
    e->links[2] = nullptr;
    e->color = 0;
    e->handle = -1;
    e->autoText = nullptr;
    e->hud = hud;
    e->panel = nullptr;
    CClientScriptHudElement_SetPanel(e, panel);
    Panel* p = e->panel;
    e->data[0] = nullptr;
    e->data[1] = nullptr;
    e->data[2] = nullptr;
    e->data[3] = nullptr;
    strcpy(e->name, p->methods->Name(p));
    e->script = -1;
    e->angle = 0.f;
    e->scaleX = .85f;
    e->scaleY = .85f;
    e->clamp = false;
    e->enabled = true;
    e->alpha = 1.f;
    e->size[0] = 1.f;
    e->size[1] = 1.f;
    e->size[2] = 0.f;
    e->size[3] = 0.f;
    e->position[0] = 1.f;
    e->position[1] = 1.f;
    e->position[2] = 0.f;
    e->position[3] = 0.f;
    e->flags = 0;
    e->offset[0] = 0.f;
    e->offset[1] = 0.f;
    e->offset[2] = 0.f;
    p = e->panel;
    e->center[0] = .5f;
    e->center[1] = .5f;
    byte alpha;
    if (p->methods->HasColor(p))
    {
        byte color[4];
        e->panel->methods->GetColor(e->panel, color);
        e->rgba[0] = color[0];
        e->rgba[1] = color[1];
        e->rgba[2] = color[2];
        _ReadWriteBarrier();
        alpha = color[3];
    }
    else
    {
        Color c = e->panel->color;
        e->rgba[0] = c.r;
        e->rgba[1] = c.g;
        e->rgba[2] = c.b;
        alpha = c.a;
    }
    e->rgba[3] = alpha;
    e->visible = e->panel->methods->IsVisible(e->panel);
    e->z = -1;
    for (int i = 0; i < 7; ++i)
    {
        auto& channel = e->channels[i];
        channel.fields[0] = nullptr;
        channel.fields[1] = nullptr;
        channel.fields[2] = nullptr;
        channel.fields[3] = nullptr;
    }
    e->extra[0] = nullptr;
    e->extra[1] = nullptr;
    e->extra[2] = nullptr;
    e->extra[3] = nullptr;
    e->pending = false;
    e->hidden = false;
    e->hasEntity = false;
    e->active = false;
    e->extra[4] = nullptr;
    return e;
}
