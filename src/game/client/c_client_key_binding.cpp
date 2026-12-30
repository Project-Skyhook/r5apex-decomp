#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Engine
{
    struct Methods
    {
        void* reserved[0x878 / 8];
        void (*SetKey)(Engine*, const char*, int);
    }* vtbl;
};
extern "C" Engine* g_pEngine_14D415040;
}

// @decomp va=0x140701dc0 symbol=ApplyKeyBinding_140701DC0 status=cleaned name=ApplyKeyBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyKeyBinding_140701DC0(u8* base, s32 row, s32 col, s32 flag, s32 sub, s32 val)
{
    u8* rowPtr = (row == -1) ? base : (base + static_cast<s64>(row) * 0xe30);
    struct BindingCell
    {
        char strs[0xe00];
        u8 flags[8][2];
    };
    BindingCell* cell = reinterpret_cast<BindingCell*>(rowPtr + 0x18);
    const char* str = reinterpret_cast<const char*>(cell->strs + ((static_cast<s64>(sub) + 8 + static_cast<s64>(col) * 2) * 2 + flag) * 32);
    if (*str)
        g_pEngine_14D415040->vtbl->SetKey(g_pEngine_14D415040, str, val);
    u32 value;
    _addcarry_u32(0, flag == 0, 0, &value);
    u64 offset;
    _addcarry_u64(0, reinterpret_cast<u64>(cell) + s64(col) * 2, 0, &offset);
    auto* address = reinterpret_cast<u8*>(offset);
    address[0xe00 + s64(sub)] = static_cast<u8>(value);
}
