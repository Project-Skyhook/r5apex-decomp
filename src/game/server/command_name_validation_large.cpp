// Server console command name validation helper.
#include "tier0/platform.h"
#include <string.h>

extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140c45b60 symbol=ValidateCommandName_140C45B60 status=cleaned name=ValidateCommandName subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ValidateCommandName_140C45B60(const char* command)
{
    size_t length = strlen(command);
    if (length > 64)
    {
        ScriptError_1408DDB70("Command string \"%s\" too long (max 64 chars)\n", command);
        return false;
    }
    for (size_t i = 0; i < length; ++i)
    {
        char ch = command[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '.')
            continue;
        ScriptError_1408DDB70("Invalid character '%c' in command string \"%s\"\n", ch, command);
        return false;
    }
    return true;
}
