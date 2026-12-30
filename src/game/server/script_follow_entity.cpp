// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
namespace ServerParenting
{
using namespace ScriptBinding;
struct Entity;
struct Methods
{
    void* reserved[31];
    void (*parent)(Entity*, Entity*, int);
};
struct Collision
{
    byte pad[0x28];
    int flags;
};
struct Entity
{
    Methods* methods;
    byte base[0x230 - 8];
    unsigned flags;
    byte reserved[0x2dc - 0x234];
    float endTime;
    byte gap[0x18];
    int parentMode, attachment, bone;
    byte gap2[12];
    unsigned parentHandle;
    byte gap3[0x14];
    Collision collision;
};
extern "C" SQTypeTag g_Class_1423A29D0;
extern "C" void UpdateMode_140CFA4A0(Entity*, int, int);
extern "C" void SetEffect_140B59DB0(Entity*, int);
extern "C" void SetFlags_140B72A90(Collision*, int);
extern "C" void SetLocal_140D02400(Entity*, const float*, const float*);
extern "C" void ClearParent_140CE4F70(Entity*);
extern "C" float g_Origin_167215060[], g_Angles_167215070[];
}
using namespace ServerParenting;

// @decomp va=0x140d19330 symbol=SQ_FollowEntity_140D19330 status=cleaned name=SQ_FollowEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_FollowEntity_140D19330(VM* vm)
{
    Entity* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&receiver)))
        return -1;
    Value arg = vm->args[1];
    Entity* other = static_cast<Entity*>(SQ_GetInstance_141056980(arg.tagLane, &arg, &g_Class_1423A29D0));
    Entity* self = receiver;
    if (other)
    {
        self->methods->parent(self, other, -1);
        UpdateMode_140CFA4A0(self, 0, 0);
        SetEffect_140B59DB0(self, 1);
        Collision* collision = &self->collision;
        SetFlags_140B72A90(collision, collision->flags | 4);
        SetLocal_140D02400(self, g_Origin_167215060, g_Angles_167215070);
    }
    else
        ClearParent_140CE4F70(self);
    u64 address;
    _addcarry_u64(0, 0, u64(self), &address);
    SetEffect_140B59DB0(reinterpret_cast<Entity*>(address), 128);
    int result = -1;
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        result = 0;
    else
        SQ_HandleError_141055B50(shared->errorHandler, vm);
    return result;
}
