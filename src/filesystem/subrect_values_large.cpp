// Source Engine filesystem: CMaterialSubRect::SetValues implementation.
#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct SubRect
{
    struct Methods
    {
        void* reserved[83];
        void (*refresh)(SubRect*);
        void* reserved2[51];
        void (*uncache)(SubRect*);
    }* ops;
    byte pad[0x30];
    int flags;
    byte pad3c[0x24];
    KeyValues* values;
};

struct KeyValuesSystem
{
    struct Methods
    {
        void* reserved[2];
        void (*free)(KeyValuesSystem*, KeyValues*);
    }* ops;
};

extern "C" void DestroyValues_140473210(KeyValues*);
extern "C" KeyValues* CopyValues_140475760(KeyValues*);
extern "C" KeyValuesSystem g_Keys_141F105C0;
extern "C" int g_LoadState_14171A9B4;
extern "C" bool g_Refresh_14D3F143C;
}

// @decomp va=0x1403b5a30 symbol=SubRect_SetValues_1403B5A30 status=cleaned name=CMaterialSubRect::SetValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SubRect_SetValues_1403B5A30(SubRect* self, KeyValues* values)
{
    self->ops->uncache(self);
    KeyValues* old = self->values;
    if (old)
    {
        DestroyValues_140473210(old);
        g_Keys_141F105C0.ops->free(&g_Keys_141F105C0, old);
        self->values = nullptr;
    }
    self->values = values ? CopyValues_140475760(values) : nullptr;
    if (self->values)
        self->flags |= 4;
    if (g_LoadState_14171A9B4 < 2 && g_Refresh_14D3F143C)
        self->ops->refresh(self);
}
