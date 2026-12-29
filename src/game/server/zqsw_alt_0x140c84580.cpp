// Server script binding: returns an entity's normalized health fraction.
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c84580 symbol=ScriptGetHealthFrac_140C84580 status=cleaned name=ScriptGetHealthFrac subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGetHealthFrac_140C84580(VM* vm)
{
    Value arg = vm->args[1];
    byte* entity = static_cast<byte*>(CastType(vm, &arg, &g_entityClass_1423A29D0));
    float fraction;
    if (!entity)
    {
        Error_1408DDB70("GetHealthFrac: invalid ent\n");
        fraction = 0.0f;
    }
    else
    {
        float maximum = float(*reinterpret_cast<int*>(entity + 0x488));
        if (maximum <= 0.0f)
            fraction = 1.0f;
        else
            fraction = float(*reinterpret_cast<int*>(entity + 0x48c)) / maximum;
    }
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = fraction;
    arg.tag = 0x05000004;
    return Push(vm, arg);
}
