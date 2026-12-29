// Engine client: typed slot property accessors and slot enable query.
// @decomp-flags /Os
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientSlot
{
    struct Methods
    {
        void *pad[5];
        int (*GetActiveSlot)(ClientSlot *);
    } *methods;
    byte pad[0x170];
    int state;
    byte pad2[0x18b94];
    int first, second;
    byte pad3[0x1bd10];
};

extern "C" ClientSlot g_ClientSlots_14180A080[];

static FORCEINLINE ClientSlot &GetSlot(int index)
{
    ClientSlot *slots = reinterpret_cast<ClientSlot *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_ClientSlots_14180A080))));
    s64 slot = index == -1 ? s64(g_ClientSlots_14180A080->methods->GetActiveSlot(slots)) : s64(index);
    return slots[slot];
}
}


struct Property
{
    size_t offset;
    byte pad[24];
};
extern "C" Property g_Properties_1635172F0[];

// @decomp va=0x1401ff840 symbol=ReadProperty_1401FF840 status=cleaned name=ReadPropertyBool subsys=engine_core
extern "C" NOINLINE bool ReadProperty_1401FF840(void *, int index, size_t property)
{
    auto *base = reinterpret_cast<byte *>(&GetSlot(index));
    return *reinterpret_cast<byte *>(base + g_Properties_1635172F0[property].offset + 0x358) != 0;
}

// @decomp va=0x1401ff8a0 symbol=ReadProperty_1401FF8A0 status=cleaned name=ReadPropertyInt subsys=engine_core
extern "C" NOINLINE int ReadProperty_1401FF8A0(void *, int index, size_t property)
{
    auto *base = reinterpret_cast<byte *>(&GetSlot(index));
    return *reinterpret_cast<int *>(base + g_Properties_1635172F0[property].offset + 0x358);
}

// @decomp va=0x1401ff900 symbol=ReadProperty_1401FF900 status=cleaned name=ReadPropertyFloat subsys=engine_core
extern "C" NOINLINE float ReadProperty_1401FF900(void *, int index, size_t property)
{
    auto *base = reinterpret_cast<byte *>(&GetSlot(index));
    return *reinterpret_cast<float *>(base + g_Properties_1635172F0[property].offset + 0x358);
}

// @decomp va=0x1401ff780 symbol=SlotEnabled_1401FF780 status=cleaned name=SlotEnabled subsys=engine_core
extern "C" NOINLINE bool SlotEnabled_1401FF780(void *, int index)
{
    return *(reinterpret_cast<byte *>(&GetSlot(index)) + 0x18358) != 0;
}
