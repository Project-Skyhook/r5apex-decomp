// Server CColorCorrection lookup table setter.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerText
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


extern "C" char* CopyBounded_1411BD6D0(char*, const char*, size_t);
}
using namespace ServerText;

// @decomp va=0x140d32a40 symbol=ColorCorrection_SetLookup_140D32A40 status=cleaned name=CColorCorrection::ColorCorrection_SetLookup subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrection_SetLookup_140D32A40(u8* entity)
{
    const char* name = *reinterpret_cast<const char**>(entity + 0xc48);
    const char* text = name ? name : "";
    char* field = reinterpret_cast<char*>(entity + 0xb40);
    NetworkStateChanged(reinterpret_cast<u8*>(field) - 0xb40);
    CopyBounded_1411BD6D0(field, text, 260);
    field[259] = 0;
}
