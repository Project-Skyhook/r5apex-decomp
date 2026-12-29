// Server VScript binding for studio query.
#include "vscript/script_numeric.h"

namespace ServerStudio
{
using namespace ScriptNumeric;
struct Header
{
    u8 pad[0x9c];
    int flags;
    u8 reserved[0x44];
    int count;
};
struct Studio
{
    void* methods;
    Header* hdr;
};
struct Entity
{
    u8 pad[0xde];
    short modelIndex;
    u8 base[0xfd8 - 0xe0];
    Studio* studio;
};
struct ModelInfo
{
    virtual void Unused() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" void LoadStudio_140B4F170(Entity*);
extern "C" void PushBool_141061CD0(VM*, int);
}
using namespace ServerStudio;

// @decomp va=0x140d23990 symbol=SQ_StudioQuery_140D23990 status=cleaned name=SQ_StudioQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StudioQuery_140D23990(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* entity = static_cast<Entity*>(receiver);
    if (!entity->studio && g_ModelInfo_14D4EC360->GetModel(entity->modelIndex))
        LoadStudio_140B4F170(entity);
    Studio* studio = entity->studio;
    int count = 1;
    PushBool_141061CD0(vm, studio && studio->hdr && (studio->hdr->flags & 8));
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        count = -1;
    }
    return count;
}
