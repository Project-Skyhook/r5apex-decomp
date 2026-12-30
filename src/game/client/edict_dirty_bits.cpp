#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" u8 g_CritSec5C8_164323518[];
extern "C" u8 g_DirtyBase_16434FF20[];
extern "C" u32 g_nDirtyHigh_16434FF50;
extern "C" u32 g_nDirtyMin_16434FF4C;

// @decomp va=0x1405c8870 symbol=Edict_ClearBit_1405C8870 status=cleaned name=Edict_ClearBit subsys=client_entities
extern "C" DECOMP_NOINLINE void Edict_ClearBit_1405C8870(void*, u16 edict)
{
    EnterCriticalSection(g_CritSec5C8_164323518);
    *reinterpret_cast<u16*>(g_DirtyBase_16434FF20 + static_cast<size_t>(edict) * 16 + 0x2C40) = 0xFFFF;
    u32 word = edict >> 6;
    u64* bits = reinterpret_cast<u64*>(g_DirtyBase_16434FF20 + 0x38);
    u64 val = bits[word] & ~(1ull << (edict & 0x3F));
    u32 writeIndex;
    _addcarry_u32(0, word, 0, &writeIndex);
    bits[writeIndex] = val;
    if (word == g_nDirtyHigh_16434FF50 - 1 && val == 0)
    {
        do
        {
            g_nDirtyHigh_16434FF50 = word;
            if (word == 0)
                break;
            --word;
        } while (bits[word] == 0);
    }
    if (g_nDirtyMin_16434FF4C > edict)
        g_nDirtyMin_16434FF4C = edict;
    LeaveCriticalSection(g_CritSec5C8_164323518);
}
