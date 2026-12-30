#include "tier0/platform.h"

namespace
{
struct GroupItem
{
    u16 sym;                 // +0x00
    u8 pad02[0x06];
    void* items;             // +0x08 (stride 0x30)
    u8 pad10[0x10];
    s32 count;               // +0x20
    u8 pad24[0x04];
}; // size 0x28

struct AnimationController
{
    u8 pad0[0x27b];
    u8 bDirty;               // +0x27b
    u8 pad27c[0x04];
    GroupItem* groups;       // +0x280
    u8 pad288[0x10];
    s32 groupCount;          // +0x298
};

extern "C" byte g_SymTable_141F0A400[];
extern "C" void Viewport_ReloadPanels(void*);
extern "C" u16* FindSymbol_140480190(void*, u16*, const char*);
extern "C" void Animation_Cancel_1404879A0(void*, u16, void*);
extern "C" void Animation_Queue_140487DA0(void*, u16, void*, void*);
extern "C" void Animation_Finish_140486BD0(void*, int);
}

// @decomp va=0x140487680 symbol=Animation_StartSequence_140487680 status=cleaned name=AnimationController::StartSequence subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Animation_StartSequence_140487680(AnimationController* self, void* ctx, const char* name)
{
    if (self->bDirty)
        Viewport_ReloadPanels(self);

    u16 result;
    u16 sym = *FindSymbol_140480190(g_SymTable_141F0A400, &result, name);
    if (sym == 0xFFFF)
        return false;

    Animation_Cancel_1404879A0(self, sym, ctx);
    s32 found = 0;
    for (; found < self->groupCount; found++)
    {
        if (self->groups[found].sym == sym)
            break;
    }
    if (found >= self->groupCount)
        return false;

    for (s32 i = 0; i < self->groups[found].count; i++)
    {
        Animation_Queue_140487DA0(self, sym, (u8*)self->groups[found].items + (s64)i * 0x30, ctx);
    }
    Animation_Finish_140486BD0(self, 0);
    return true;
}
