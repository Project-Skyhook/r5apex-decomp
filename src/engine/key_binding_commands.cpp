#include "tier0/platform.h"

extern "C" const char* g_Bindings_160676EE0[][5];
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Token_1411BC25C(char*, const char*);

// @decomp va=0x140241810 symbol=KeyHasCommand_140241810 status=cleaned name=KeyHasCommand subsys=engine_core
extern "C" DECOMP_NOINLINE bool KeyHasCommand_140241810(int key, const char* command, int slot)
{
    const char* binding = g_Bindings_160676EE0[key][slot];
    if (!binding || !*binding)
        return false;
    if (!FindChar_14119E744(binding, ';'))
    {
        if (Compare_140466D30(*binding == '+' ? binding + 1 : binding, command) == 0)
            return true;
    }
    else
    {
        char commands[256];
        CopyText_1411BD6D0(commands, binding, sizeof(commands));
        commands[sizeof(commands) - 1] = 0;
        for (char* item = Token_1411BC25C(commands, ";"); item; item = Token_1411BC25C(nullptr, ";"))
        {
            if (Compare_140466D30(*item == '+' ? item + 1 : item, command) == 0)
                return true;
        }
    }
    return false;
}
