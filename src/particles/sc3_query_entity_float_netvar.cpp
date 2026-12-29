// Particle helper: queries a float network variable from the owner entity handle.
#include "tier0/platform.h"

namespace Sc3QueryNetVar
{
struct EntityEntry
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};

extern "C" EntityEntry g_EntInfo_14241F1A8[];
extern "C" u64 HashKey_1407BEE60(void* self, const char* name);
extern "C" int FindNetVar_140C18A70(const char* name, u64 key, int cat, int altCat, bool* primary);
extern "C" void ReadFloatNetVar_140C18F50(void* ent, const char* name, int idx, float* out);
}
using namespace Sc3QueryNetVar;

// @decomp va=0x140b3ff40 symbol=QueryEntityFloatNetVar_140B3FF40 status=cleaned name=sub_140b3ff40 subsys=particles
extern "C" DECOMP_NOINLINE float QueryEntityFloatNetVar_140B3FF40(u8* self, const char* name)
{
    u64 key = HashKey_1407BEE60(self, name);
    int idx = FindNetVar_140C18A70(name, key, 3, -1, nullptr);
    if (idx < 0)
        return 0.0f;
    float out = 0.0f;
    u32 handle = *reinterpret_cast<u32*>(self + 0xb10);
    void* ent = nullptr;
    if (handle != 0xffffffffu && g_EntInfo_14241F1A8[static_cast<u16>(handle)].serial == (handle >> 16))
        ent = g_EntInfo_14241F1A8[static_cast<u16>(handle)].entity;
    ReadFloatNetVar_140C18F50(ent, name, idx, &out);
    return out;
}
