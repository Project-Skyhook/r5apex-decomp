// HUD/RUI: constructs a named message/event object with optional entity handle and flag.
#include "tier0/platform.h"
#include <cstring>

namespace HudEventObj
{
struct UtlBuffer
{
    u64 f0, f8, f10, f18;
    FORCEINLINE void Init() { f0 = 0; f8 = 0; f10 = 0; f18 = 0; }
};
struct Entity { u8 pad[8]; u32 handle; };
struct EventObj
{
    void* vtable;
    u8 active;
    u8 pad09[7];
    u64 f10;
    u64 f18;
    void* owner;
    UtlBuffer name;
    u32 handle;
    u8 flag;
};
extern "C" void* g_Vtable_141490B30[];
extern "C" void SetString_14047FA30(UtlBuffer*, const char*, size_t);
}
using namespace HudEventObj;

// @decomp va=0x140973290 symbol=HudEvent_Ctor_140973290 status=cleaned name=sub_140973290 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE EventObj* HudEvent_Ctor_140973290(EventObj* self, void* owner, const char* name, Entity* ent, bool flag)
{
    self->active = 1;
    self->f10 = 0;
    self->f18 = 0;
    self->vtable = g_Vtable_141490B30;
    self->owner = owner;
    self->name.Init();
    SetString_14047FA30(&self->name, name, name ? (static_cast<s64>(strlen(name)) + 1) : 0);
    self->handle = 0xffffffffu;
    self->handle = ent ? ent->handle : 0xffffffffu;
    self->flag = flag;
    return self;
}
