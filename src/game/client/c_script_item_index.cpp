// @decomp-ltcg
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::VM;
using ScriptNumeric::Value;
extern "C" int g_ItemCount_141746E20;
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x1408cace0 symbol=Client_Script_MTX_GetItemIdx_1408CACE0 status=cleaned name=Client_Script_MTX_GetItemIdx subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Script_MTX_GetItemIdx_1408CACE0(VM* vm, int index, u16* item)
{
    const Value* value = index >= 0 ? vm->args + index - 1 : vm->stack + (vm->top + index);
    if (value->type & 0x04000000)
    {
        int number = value->type == 0x05000004 ? int(value->number) : value->integer;
        if (number >= 0 && unsigned(number) <= 0xffff)
        {
            *item = u16(number);
            if (*item >= g_ItemCount_141746E20)
            {
                Error_1408DDB70("%s itemIdx %d is not in range", "Client_Script_MTX_GetItemIdx", *item);
                return false;
            }
            return true;
        }
    }
    Error_1408DDB70("%s parameter #%d should be an itemIdx (enum).", "Client_Script_MTX_GetItemIdx", index - 1);
    return false;
}
