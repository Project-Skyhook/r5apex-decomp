#include "tier1/convar_registration.h"

using namespace ConsoleRegistration;

namespace
{
struct Command
{
    struct Methods
    {
        void* reserved;
        bool (*IsCommand)(Command*);
        void* flags[4];
        const char* (*GetName)(Command*);
    }* methods;
    byte data[0x38];
    struct Variable
    {
        struct Methods
        {
            void* reserved[3];
            void (*SetValue)(Variable*, const char*);
        }* methods;
    } variable;
};
}

// @decomp va=0x14041b3f0 symbol=ShaderLib_RegisterCommand status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE bool ShaderLib_RegisterCommand(void*, Command* command)
{
    g_Cvar_14D40B348->methods->RegisterCommand(g_Cvar_14D40B348, command);
    auto methods = g_Cvar_14D40B348->methods;
    const char* name = command->methods->GetName(command);
    const char* value = methods->GetCommandLineValue(g_Cvar_14D40B348, name);
    if (value && !command->methods->IsCommand(command))
        command->variable.methods->SetValue(&command->variable, value);
    return true;
}
