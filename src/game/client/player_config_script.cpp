#include "vscript/script_instance.h"

namespace PlayerConfig
{
using namespace ScriptBinding;

struct Variable
{
    struct Methods
    {
        void* pad[16];
        void (*Set)(Variable*, int);
    };
    Methods* methods;
    u8 pad08[0x64];
    int value;
};

struct Engine
{
    struct Methods
    {
        void* pad[23];
        void (*Command)(Engine*, const char*);
    };
    Methods* methods;
};

extern "C" Variable* g_Setting_1422DB878;
extern "C" Engine* g_Engine_14D415040;

// @decomp va=0x1407ab800 symbol=Script_SavePlayerSetting status=cleaned subsys=client_entities
extern "C" int Script_SavePlayerSetting(VM* vm)
{
    bool enabled = vm->args[1].integer != 0;
    Variable* setting = g_Setting_1422DB878;
    bool oldValue = setting->value != 0;
    if (enabled != oldValue)
    {
        setting->methods->Set(setting, enabled);
        Engine* engine = g_Engine_14D415040;
        engine->methods->Command(engine, "savePlayerConfig");
    }
    return Finish(vm, 0);
}
}
