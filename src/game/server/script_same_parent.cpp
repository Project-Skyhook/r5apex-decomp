// @decomp-flags /d2SSAOptimizer-
#include "vscript/native_calls.h"
#include "game/server/entity_handle_lookup.h"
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
};
struct Globals { byte pad[16]; float time; };
using namespace ServerHandles;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" SQTypeTag g_Class_1423A29D0;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void ParentToBone_140CE6680(Entity*, Entity*, int, int);
extern "C" void SetDelay_140CFBCC0(Entity*, float);
}
using namespace ServerParenting;

// @decomp va=0x140d18fa0 size=448 symbol=SQ_SetToSameParentAs_140D18FA0 status=cleaned name=sub_140d18fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetToSameParentAs_140D18FA0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    Entity* other = static_cast<Entity*>(SQ_GetInstance_141056980(arg.tagLane, &arg, &g_Class_1423A29D0));
    if (!other)
        DevWarning_8ddb70("SetToSameParentAs(): Given argument is not an entity.");
    else
    {
        Entity* self = static_cast<Entity*>(receiver);
        if (byte(self->flags >> 13) & 1)
            DevWarning_8ddb70("SetToSameParentAs(): Self is marked for kill");
        else if (self->flags & 1)
            DevWarning_8ddb70("SetToSameParentAs(): Self is marked for deletion");
        else if (*reinterpret_cast<byte*>(&other->flags) & 1)
            DevWarning_8ddb70("SetToSameParentAs(): Other entity is marked for deletion");
        else if (byte(other->flags >> 13) & 1)
            DevWarning_8ddb70("SetToSameParentAs(): Other entity is marked for kill");
        else
        {
            unsigned handle = other->parentHandle;
            Entity* parent = nullptr;
            if (handle != 0xffffffff)
            {
                if (g_EntInfoList_14241F1A8[u16(handle)].serial == handle >> 16)
                    parent = reinterpret_cast<Entity*>(g_EntInfoList_14241F1A8[u16(handle)].entity);
            }
            if (parent)
            {
                if (other->parentMode == 1)
                    ParentToBone_140CE6680(self, parent, 1, other->bone);
                else
                    self->methods->parent(self, parent, other->attachment);
                float delay = other->endTime - g_Globals_14D4EC368->time;
                SetDelay_140CFBCC0(self, _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(delay))));
            }
            else
                self->methods->parent(self, nullptr, -1);
        }
    }
    int result = -1;
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        result = 0;
    else
        ScriptNative::PopPendingError(shared->errorHandler, vm);
    return result;
}
