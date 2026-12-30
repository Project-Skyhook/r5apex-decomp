#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Slot { u8* object; int index; byte pad[12]; };
extern "C" int GetClientIndex_1407C84E0(u8*, int, u8*, int);
}

// @decomp va=0x14091e1f0 symbol=IsClientSlotActive_14091E1F0 status=cleaned name=IsClientSlotActive subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsClientSlotActive_14091E1F0(u8* self, int index, int id)
{
    auto& data = *reinterpret_cast<u8**>(self + 0x1c0);
    if (data[0x1424 + s64(index)])
    {
        Slot& slot = reinterpret_cast<Slot*>(data + 0x1310)[index];
        if (reinterpret_cast<int*>(slot.object + 0x1508)[slot.index] < 9 &&
            reinterpret_cast<int*>(self + 0x154)[s64(index) * 3] == id)
        {
            int valueInput = GetClientIndex_1407C84E0(data, id, self + 0xe2, *reinterpret_cast<int*>(self + 0x12c));
            unsigned valueBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(valueInput)));
            int value = static_cast<int>(valueBits);
            if (value > 0)
                return reinterpret_cast<int*>(data + 0x14c0)[index] == value;
        }
    }
    return false;
}
