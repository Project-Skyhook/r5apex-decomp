#include "tier1/utlvector.h"
#include <string.h>

namespace
{
struct MoviePanel
{
    void* methods;
    u8 pad08[0x2d4 - 8];
    u16 handle;
    u16 reserved;
    void* texture;
    u8 pad2e0[8];
    CUtlMemory<u8> buffer;
    s64 size;
    u8 pad308[0x480 - 0x308];
    void* movie;
};
static_assert(sizeof(MoviePanel) == 0x488, "Movie panel size");

extern "C" void* g_MoviePanelMethods_141424398;
extern "C" CUtlVector<MoviePanel*> g_MoviePanels_1647B4FB8;
extern "C" void* g_TextureManager_14C119A68;
extern "C" void DestroyPanel_14049E930(MoviePanel*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

static FORCEINLINE int FindPanel(CUtlVector<MoviePanel*>& list, MoviePanel* panel)
{
    int index = 0;
    if (index >= list.Count())
        return -1;
    MoviePanel** iter = list.Base();
    for (; index < list.Count(); ++index, ++iter)
        if (*iter == panel)
            return index;
    return -1;
}

// @decomp va=0x140750cc0 symbol=DeleteMoviePanel_140750CC0 status=cleaned name=DeleteMoviePanel subsys=client_entities
extern "C" DECOMP_NOINLINE MoviePanel* DeleteMoviePanel_140750CC0(MoviePanel* self, unsigned flags)
{
    self->methods = &g_MoviePanelMethods_141424398;
    using Stop = void (*)(void*, int);
    if (self->movie)
        (*reinterpret_cast<Stop**>(self->movie))[0x128 / 8](self->movie, 1);

    auto& list = g_MoviePanels_1647B4FB8;
    int i = FindPanel(list, self);
    if (i != -1)
    {
        s64 remaining = list.Count() - i - 1;
        if (remaining > 0)
            memmove(&list[i], &list[i + 1], sizeof(MoviePanel*) * remaining);
        --list.m_Size;
    }

    if (self->handle != 0xffff)
    {
        auto* manager = g_TextureManager_14C119A68;
        using Release = void (*)(void*, u16);
        (*reinterpret_cast<Release**>(manager))[0x48 / 8](manager, self->handle);
        self->handle = 0xffff;
        self->texture = nullptr;
    }
    self->size = 0;
    self->buffer.Purge();
    DestroyPanel_14049E930(self);
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(*self));
    return self;
}
