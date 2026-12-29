// @decomp-flags /fp:precise
// Server networked profile field update helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}

// @decomp va=0x140d35c90 symbol=SetNetworkProfile_140D35C90 status=cleaned name=SetNetworkProfile subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkProfile_140D35C90(u8* self)
{
    Set(self, 0xb14, 0.0f);
    Set(self, 0xb18, 1.0f);
    Set(self, 0xb1c, 1.9f);
    Set(self, 0xb20, 2.0f - 1.9f);
    Set(self, 0xb24, 2.0f);
    Set(self, 0xb28, 0.0f);

    int mode = *reinterpret_cast<int*>(self + 0xb3c);
    if (mode == 2)
    {
        Set(self, 0xb14, 0.0f);
        Set(self, 0xb24, 0.25f);
        Set(self, 0xb1c, 0.0f);
        Set(self, 0xb20, 0.35f);
        Set(self, 0xb18, 0.25f);
    }
    else if (mode == 4)
    {
        Set(self, 0xb14, 0.0f);
        Set(self, 0xb18, 0.0f);
        Set(self, 0xb1c, 0.0f);
        Set(self, 0xb20, 0.7f);
        Set(self, 0xb24, 0.0f);
        Set(self, 0xb28, 0.7f);
    }
}
