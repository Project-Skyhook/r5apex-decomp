#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CBaseHudChat::vfunc_37 (DeleteHudChat).
// ---------------------------------------------------------------------------

namespace
{
struct HudChat
{
    void* methods;
    byte reserved[0x330 - sizeof(void*)];
    HudChat* next;
    HudChat* previous;
};

extern "C" byte g_HudChatMethods_1413EED80;
extern "C" HudChat* g_HudChatList_14D415190;
extern "C" void DestroyEditablePanel_14049E930(HudChat*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1406f31c0 symbol=DeleteHudChat status=cleaned name=CBaseHudChat::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE HudChat* DeleteHudChat(HudChat* chat, unsigned flags)
{
    chat->methods = &g_HudChatMethods_1413EED80;
    auto* next = chat->next;
    if (next || chat->previous != next || g_HudChatList_14D415190 == chat)
    {
        u64 linked;
        _addcarry_u64(0, reinterpret_cast<u64>(next), 0, &linked);
        next = reinterpret_cast<HudChat*>(linked);
        if (next)
            next->previous = chat->previous;
        if (chat->previous)
            chat->previous->next = chat->next;
        if (g_HudChatList_14D415190 == chat)
            g_HudChatList_14D415190 = chat->next;
        u64 zero;
        _addcarry_u64(0, 0, 0, &zero);
        chat->next = reinterpret_cast<HudChat*>(zero);
        chat->previous = reinterpret_cast<HudChat*>(zero);
    }
    DestroyEditablePanel_14049E930(chat);
    if (flags & 1)
        SizedDelete_14117FCF0(chat, sizeof(HudChat));
    return chat;
}
