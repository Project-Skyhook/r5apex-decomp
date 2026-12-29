// Client entity netvar int getter.
#include "tier0/platform.h"

namespace AgW6kNetvar
{
struct EntInfo20
{
    void* entity;
    s32 serial;
    u8 pad[0x14];
};
static_assert(sizeof(EntInfo20) == 0x20, "EntInfo20 size");

extern "C"
{
    extern EntInfo20 g_entList_141f33f58[]; // 0x141f33f58
    void* GetNetVarTbl_1407bee60(void* self);
    s32 FindNetVar_1408894e0(const char* name, void* tbl, s32 a, s32 b, void* c);
    void ReadNetVar_140889920(void* ent, const char* name, s32 idx, s32* out);
}
} // namespace AgW6kNetvar

using namespace AgW6kNetvar;

// @decomp va=0x1407bf020 symbol=sub_1407bf020 status=cleaned name=sub_1407bf020 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1407bf020(u8* self, const char* name)
{
    void* tbl = GetNetVarTbl_1407bee60(self);
    s32 idx = FindNetVar_1408894e0(name, tbl, 3, -1, nullptr);
    if (idx < 0)
        return 0;
    s32 out = 0;
    u32 hdl = *reinterpret_cast<u32*>(self + 0xa08);
    void* ent = nullptr;
    if (hdl != 0xffffffffu)
    {
        u16 slot = static_cast<u16>(hdl);
        u32 serial = hdl >> 16;
        if (g_entList_141f33f58[slot].serial == static_cast<s32>(serial))
            ent = g_entList_141f33f58[slot].entity;
    }
    ReadNetVar_140889920(ent, name, idx, &out);
    return out;
}
