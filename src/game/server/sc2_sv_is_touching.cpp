// Server script helper checking whether an entity is touching another entity.
#include "vscript/script_instance.h"

namespace ServerIsTouching
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool GetReceiver_1410586E0(VM*, u8**);
extern "C" int Touching_140C7C040(u8*, const u32*);
}
using namespace ServerIsTouching;

// @decomp va=0x140e66b00 symbol=SQ_IsTouching_140E66B00 status=cleaned name=sub_140e66b00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsTouching_140E66B00(VM* vm)
{
    u8* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    bool touching;
    if (!entity)
    {
        ReportError_1408DDB70("IsTouching: invalid entity");
        touching = false;
    }
    else
    {
        const u32 handle = *reinterpret_cast<const volatile u32*>(static_cast<u8*>(entity) + 8);
        const u32 copy = handle;
        touching = Touching_140C7C040(receiver + 0xc88, &copy) != -1;
    }
    PushBool_141061CD0(vm, touching);
    return Finish(vm, 1);
}
