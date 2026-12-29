// Exact-matched player float calculation helper (wave 6J).
#include "tier0/platform.h"

namespace AgW6jPlayerCalc
{
struct PlayerObj
{
    struct Vtbl
    {
        void* pad[0x550 / 8];
        u8* (*AsPlayer)(PlayerObj*);
    }* vtbl;
};

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
    float Call_140872960(float a, float b, float c, void* data, bool flag);
}
} // namespace AgW6jPlayerCalc

using namespace AgW6jPlayerCalc;

// @decomp va=0x140874450 symbol=PlayerCalc_874450 status=cleaned name=sub_140874450 subsys=client_entities
extern "C" DECOMP_NOINLINE float PlayerCalc_874450(PlayerObj* ent, float a, float b, float c)
{
    if (ent)
    {
        u8* pl = ent->vtbl->AsPlayer(ent);
        if (pl)
        {
            void* data = *reinterpret_cast<void**>(pl + 0x2240);
            bool flag = *reinterpret_cast<s32*>(pl + 0x4098) == 2;
            return Call_140872960(a, b, c, data, flag);
        }
    }
    Warning_1408DDB70("First argument was not a player\n");
    return b;
}
