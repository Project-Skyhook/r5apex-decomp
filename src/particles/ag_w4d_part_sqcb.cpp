// Source Engine particle/entity Squirrel callback helpers.
#include "tier0/platform.h"

namespace
{
struct SQVal
{
    union
    {
        u64   u;
        void* p;
        s32   i;
    };
    u32 pad_08;
    u32 type;
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");
} // namespace

extern "C" {
extern void* g_pScriptVM_14d4ea680;
void __fastcall sub_141055bf0(void* vm, void* cb, SQVal* args, s32 nargs, void* ret, void* err);
}

// @decomp va=0x140bc2950 symbol=sub_140bc2950 status=cleaned name=sub_140bc2950 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140bc2950(
    void* /*unused*/, void* cb, void* /*unused2*/, void* /*unused3*/,
    void* /*unused4*/, void* scriptEnt, s32 a, s32 b, s32 c, s32 d)
{
    SQVal args[5];
    args[0].type = 0x230000u; args[0].u = 0;
    args[1].type = 0x50000u;  args[1].u = 0;
    args[2].type = 0x50000u;  args[2].u = 0;
    args[3].type = 0x50000u;  args[3].u = 0;
    args[4].type = 0x50000u;  args[4].u = 0;
    args[0].p = scriptEnt;
    args[1].i = a;
    args[2].i = b;
    args[3].i = c;
    args[4].i = d;
    sub_141055bf0(g_pScriptVM_14d4ea680, cb, args, 5, nullptr, nullptr);
}
