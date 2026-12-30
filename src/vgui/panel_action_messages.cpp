#include "panel_action_messages.h"

// @decomp va=0x1404bd320 size=380 symbol=MenuItem_FireActionSignal status=cleaned name=MenuItem_FireActionSignal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_FireActionSignal(u8* self) {
    if (!*reinterpret_cast<void**>(self + 0x470)) {
        KeyValues* kv = new KeyValues("MenuItemSelected");
        KeyValues* key = KeyValues_FindKey_1404744E0(kv, "panel", true);
        if (key) {
            key->m_pPeer = self;
            *reinterpret_cast<u8*>(&key->info) = 4;
        }
        VirtualObj* msg = g_pVGuiMsg_14D40B3C0;
        void** mv = msg->vtbl;
        u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
        u64 parentVp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0x178 / 8])(self);
        reinterpret_cast<void (*)(void*, u64, KeyValues*, u64, float)>(mv[0xB8 / 8])(msg, parentVp, kv, vp, 0.0f);
        Shared_140498F70(self);
        if (self[0x478]) {
            self[0x479] = !self[0x479];
        }
    } else {
        u8* parent = reinterpret_cast<u8* (*)(void*)>(VT(self)[0x170 / 8])(self);
        if (*reinterpret_cast<s32*>(parent + 0x35C) == 1) {
            MenuItem_1404BD4A0(self);
        }
    }
}

// @decomp va=0x140516f20 size=316 symbol=Win32Surface_MovePopupToFront status=cleaned name=Win32Surface_MovePopupToFront subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_MovePopupToFront(u8* self, u64 popup) {
    UtlVecPtr* popups = reinterpret_cast<UtlVecPtr*>(self + 0x68);
    s32 count = popups->m_Size;
    if (count != 0 && popups->m_pMemory[count - 1] != popup) {
        s32 idx = -1;
        for (s32 i = 0; i < count; ++i) {
            if (popups->m_pMemory[i] == popup) {
                idx = i;
                break;
            }
        }
        if (idx != -1) {
            UtlVecPtr_Remove_14038D5C0(popups, idx);
            s32 tail = popups->m_Size;
            UtlVecPtr_AddToTail_14029F440(popups);
            popups->m_pMemory[tail] = popup;
        }
    }
    KeyValues* kv = new KeyValues("OnMovedPopupToFront");
    reinterpret_cast<void (*)(void*, u64, KeyValues*, u64, float)>(g_VGuiMsg_1641E5740.vtbl[0xB8 / 8])(
        &g_VGuiMsg_1641E5740, popup, kv, 0, 0.0f);
}

// @decomp va=0x1404b9150 size=386 symbol=ListViewPanel_AddSelectedItem status=cleaned name=ListViewPanel_AddSelectedItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListViewPanel_AddSelectedItem(u8* self, s32 itemID) {
    UtlVecInt* sel = reinterpret_cast<UtlVecInt*>(self + 0x2F8);
    s32 count = sel->m_Size;
    s32 found = -1;
    for (s32 i = 0; i < count; ++i) {
        if (sel->m_pMemory[i] == itemID) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        return;
    }
    AddToTailInt(sel, itemID);
    u8* item = (*reinterpret_cast<ListViewItemSlot**>(self + 0x288))[itemID].item;
    if (item[0x348] != 1) {
        item[0x348] = 1;
        reinterpret_cast<void (*)(void*, s32)>(VT(item)[0x78 / 8])(item, 0);
        ListViewItem_Update_1404B7C00(item);
        reinterpret_cast<void (*)(void*, s32, s32)>(VT(item)[0x240 / 8])(item, 0, 0);
        reinterpret_cast<void (*)(void*)>(VT(item)[0x28 / 8])(item);
    }
    *reinterpret_cast<s32*>(self + 0x318) = itemID;
    *reinterpret_cast<s32*>(self + 0x31C) = itemID;
    KeyValues* kv = new KeyValues("ListViewItemSelected");
    reinterpret_cast<void (*)(void*, KeyValues*)>(VT(self)[0x1C0 / 8])(self, kv);
}

namespace
{
struct ListItemSlot {
    u8* p;
    s32 prev;
    s32 next;
}; // 0x10
}

// @decomp va=0x14050f420 size=366 symbol=Menu_DispatchHotkey status=cleaned name=Menu_DispatchHotkey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_DispatchHotkey(u8* self, u16 ch) {
    s32 cur = *reinterpret_cast<s32*>(self + 0x2B0);
    while (cur != -1) {
        VirtualObj* item = reinterpret_cast<VirtualObj*>((*reinterpret_cast<ListItemSlot**>(self + 0x298))[cur].p);
        if (reinterpret_cast<bool (*)(VirtualObj*)>(item->vtbl[0x138 / 8])(item)) {
            void* match = reinterpret_cast<void* (*)(VirtualObj*, u16)>(item->vtbl[0x2C0 / 8])(item, ch);
            if (match) {
                KeyValues* kv = new KeyValues("Hotkey");
                reinterpret_cast<void (*)(u8*, void*, KeyValues*, float)>(VT(self)[0x158 / 8])(self, match, kv, 0.0f);
                return;
            }
            VirtualObj* sub = *reinterpret_cast<VirtualObj**>(reinterpret_cast<u8*>(item) + 0x470);
            if (sub && reinterpret_cast<bool (*)(VirtualObj*)>(sub->vtbl[0x138 / 8])(sub)) {
                reinterpret_cast<void (*)(VirtualObj*, u16)>(sub->vtbl[0x410 / 8])(sub, ch);
            }
        }
        cur = (*reinterpret_cast<ListItemSlot**>(self + 0x298))[cur].next;
    }
}

// @decomp va=0x14049ef00 size=298 symbol=Panel_SetCurrentDefault status=cleaned name=Panel_SetCurrentDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetCurrentDefault(u8* self, void* btn) {
    VirtualObj* nav = reinterpret_cast<VirtualObj*>(self + 0x288);
    reinterpret_cast<void (*)(void*, void*, bool)>(VT(nav)[0x58 / 8])(nav, btn, false);
    if (!reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self)) {
        return;
    }
    KeyValues* kv = new KeyValues("CurrentDefaultButtonSet");
    u64 h = reinterpret_cast<u64 (*)(void*, void*)>(VT(g_pVGuiMsg_14D40B3C0)[0x90 / 8])(
        g_pVGuiMsg_14D40B3C0, btn);
    KeyValues* k = KeyValues_FindKey_1404744E0(kv, "button", true);
    if (k) {
        memcpy(&k->m_pPeer, &h, sizeof(s32));
        *reinterpret_cast<u8*>(&k->info) = 2;
    }
    auto methods = VT(self);
    void* parent = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
    reinterpret_cast<void (*)(void*, void*, KeyValues*, float)>(
        methods[0x160 / 8])(self, parent, kv, 0.0f);
}

// @decomp va=0x14049f0a0 size=301 symbol=Panel_FindDefaultButton status=cleaned name=Panel_FindDefaultButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_FindDefaultButton(u8* self) {
    VirtualObj* holder = reinterpret_cast<VirtualObj*>(self + 0x288);
    void* cur = reinterpret_cast<void* (*)(VirtualObj*)>(holder->vtbl[0x18 / 8])(holder);
    if (cur) {
        auto commands = holder->vtbl;
        void* p = reinterpret_cast<void* (*)(VirtualObj*)>(holder->vtbl[0x18 / 8])(holder);
        reinterpret_cast<void (*)(VirtualObj*, void*, bool)>(commands[0x58 / 8])(holder, p, true);
        return;
    }
    VirtualObj* selfP = reinterpret_cast<VirtualObj*>(self);
    if (reinterpret_cast<u64 (*)(VirtualObj*)>(selfP->vtbl[0x178 / 8])(selfP)) {
        KeyValues* kv = new KeyValues("FindDefaultButton");
        auto methods = selfP->vtbl;
        u64 to = reinterpret_cast<u64 (*)(VirtualObj*)>(selfP->vtbl[0x178 / 8])(selfP);
        reinterpret_cast<void (*)(VirtualObj*, u64, KeyValues*, float)>(methods[0x160 / 8])(selfP, to, kv, 0.0f);
    }
}
