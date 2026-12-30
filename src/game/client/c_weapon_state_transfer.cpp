#include "tier0/platform.h"

namespace ClientWeaponTransfer
{
struct Argument
{
    void* instance;
    int pad;
    u16 flags;
    u16 kind;
};
extern "C" void* g_Callback_141721E88;
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* GetScriptInstance_1407D9330(byte*);
extern "C" void ScriptCall_141055BF0(void*, void*, Argument*, int, void*, void*);
extern "C" void BaseTransfer_140621930(byte*, bool, byte*);

// @decomp va=0x1409e6c00 size=212 symbol=TransferWeaponState_1409E6C00 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TransferWeaponState_1409E6C00(byte* self, bool created, byte* source)
{
    self[0x278c] = source[0x278c];
    self[0x2504] = source[0x2504];
    self[0x24c8] = source[0x24c8];
    if (void* callback = g_Callback_141721E88)
    {
        void* other = GetScriptInstance_1407D9330(source);
        void* instance = GetScriptInstance_1407D9330(self);
        Argument args[2];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[0].instance = instance;
        args[1].instance = other;
        ScriptCall_141055BF0(g_ClientVM_14D4D9700, callback, args, 2, nullptr, nullptr);
    }
    BaseTransfer_140621930(self, created, source);
}
}
