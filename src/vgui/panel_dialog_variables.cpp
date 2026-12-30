#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void  (*Free)(KeySystem*, void*);
        void* slots[7];
        s32   (*InternName)(KeySystem*, s32*, const char*, bool);
    }* methods;
};

struct KeyValues
{
    u32        keyName;
    u32        reserved;
    void*      narrowValue;
    void*      wideValue;
    void*      data;
    u64        reserved2;
    u32        type;
    u32        reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64        reserved4;
};

struct DialogPanel
{
    u8         pad_00[0x2b8];
    KeyValues* dialogVars; // +0x2b8
};
extern "C" KeySystem g_KeySystem_141F105C0;
}

// @decomp va=0x1404a07c0 size=191 symbol=Panel_GetDialogVariables_1404A07C0 status=cleaned name=Panel_GetDialogVariables subsys=vgui_and_input
extern "C" DECOMP_NOINLINE KeyValues* Panel_GetDialogVariables_1404A07C0(DialogPanel* self)
{
    if (!self->dialogVars)
    {
        KeyValues* kvInput = static_cast<KeyValues*>(g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, sizeof(KeyValues)));
        u64 kvBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(kvInput)));
        KeyValues* kv = reinterpret_cast<KeyValues*>(kvBits);
        if (kv)
        {
            kv->keyName &= 0xff000000u;
            reinterpret_cast<u8*>(&kv->keyName)[3] = 0;
            kv->type = 0;
            kv->sibling = nullptr;
            kv->child = nullptr;
            kv->chain = nullptr;
            kv->narrowValue = nullptr;
            kv->wideValue = nullptr;
            kv->data = nullptr;
            s32 folded = -1;
            s32 sym = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &folded, "DialogVariables", true);
            kv->keyName = (kv->keyName & 0xff000000u) | (folded & 0xffffff);
            reinterpret_cast<u8*>(&kv->keyName)[3] = static_cast<u8>(sym);
            reinterpret_cast<u16*>(&kv->type)[1] = static_cast<u16>(sym >> 8);
        }
        else
        {
            kv = nullptr;
        }
        self->dialogVars = kv;
    }
    return self->dialogVars;
}
