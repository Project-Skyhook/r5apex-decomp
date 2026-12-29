// Server indexed networked field value setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace IndexedNetworkFields
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}
template<size_t Offset, unsigned Limit>
static FORCEINLINE void SetIndexedValue(u8* entity, int index, int& value)
{
    if (unsigned(index) <= 12)
    {
        if (unsigned(value) <= (Limit - 1))
        {
            int& field = reinterpret_cast<int*>(entity + Offset)[index];
            if (field != value)
            {
                int updated = value;
                if (NetworkStateChanged(entity))
                    updated = static_cast<volatile int&>(value);
                field = updated;
            }
        }
        else
            Warn_1408DDB70("Given index %d is not in range [0,%d).\n", value, Limit);
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, 13);
}
}
using namespace IndexedNetworkFields;

// @decomp va=0x140c03360 symbol=SetIndexedNetworkValue_140C03360 status=cleaned name=SetIndexedNetworkValue_140C03360 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedNetworkValue_140C03360(u8* entity, int index, int value)
{
    SetIndexedValue<0xb18, 16>(entity, index, value);
}

// @decomp va=0x140c03400 symbol=SetIndexedNetworkValue_140C03400 status=cleaned name=SetIndexedNetworkValue_140C03400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedNetworkValue_140C03400(u8* entity, int index, int value)
{
    SetIndexedValue<0xb4c, 16>(entity, index, value);
}

// @decomp va=0x140c034a0 symbol=SetIndexedNetworkValue_140C034A0 status=cleaned name=SetIndexedNetworkValue_140C034A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedNetworkValue_140C034A0(u8* entity, int index, int value)
{
    SetIndexedValue<0xb80, 256>(entity, index, value);
}

// @decomp va=0x140c03540 symbol=SetIndexedNetworkValue_140C03540 status=cleaned name=SetIndexedNetworkValue_140C03540 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedNetworkValue_140C03540(u8* entity, int index, int value)
{
    SetIndexedValue<0xbb4, 256>(entity, index, value);
}

// @decomp va=0x140c035e0 symbol=SetIndexedNetworkValue_140C035E0 status=cleaned name=SetIndexedNetworkValue_140C035E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedNetworkValue_140C035E0(u8* entity, int index, int value)
{
    SetIndexedValue<0xbe8, 256>(entity, index, value);
}
