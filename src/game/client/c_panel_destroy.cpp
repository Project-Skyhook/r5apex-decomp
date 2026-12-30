// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct List { u8** entries; byte pad[16]; int count; };
extern "C" List g_List_1647B4FD8;
extern "C" byte g_PanelTable_141424D18[];
extern "C" void* g_PanelMgr_14C119A68;
extern "C" void* g_Surface_14D40B360;
extern "C" void DestroyBase_14049E930(u8*);
extern "C" void Free_14117FCF0(void*, size_t);
}

// @decomp va=0x14074ef20 symbol=DestroyClientPanel_14074EF20 status=cleaned name=DestroyClientPanel subsys=client_entities
extern "C" DECOMP_NOINLINE u8* DestroyClientPanel_14074EF20(u8* self, u32 flags)
{
    auto& handle = *reinterpret_cast<u16*>(self + 0x2d8);
    const u16 id = handle;
    *reinterpret_cast<void**>(self) = g_PanelTable_141424D18;
    if (id != 0xffff)
    {
        using Release = void (*)(void*, u16);
        if (g_PanelMgr_14C119A68)
            (*reinterpret_cast<Release**>(g_PanelMgr_14C119A68))[9](g_PanelMgr_14C119A68, id);
        handle = 0xffff;
    }
    auto& image = *reinterpret_cast<int*>(self + 0x300);
    if (image != -1)
    {
        using Release = void (*)(void*, int);
        (*reinterpret_cast<Release**>(g_Surface_14D40B360))[0x578 / 8](g_Surface_14D40B360, image);
        image = -1;
    }
    auto& list = g_List_1647B4FD8;
    int index = -1;
    int i = 0;
    if (list.count > 0)
    {
        u8** entry = list.entries;
        do
        {
            if (*entry == self)
            {
                index = i;
                break;
            }
            ++i;
            ++entry;
        } while (i < list.count);
    }
    if (index != -1)
    {
        s64 remaining = list.count - index - 1;
        if (remaining > 0)
            memmove(list.entries + index, list.entries + (index + 1), remaining * sizeof(void*));
        --list.count;
    }
    DestroyBase_14049E930(self);
    if (flags & 1)
        Free_14117FCF0(self, 0x318);
    return self;
}
