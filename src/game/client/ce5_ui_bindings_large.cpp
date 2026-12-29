#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetCodeTopology, SetDrawGroup, PlayBinkChannel, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientUiBindings
{
using namespace ScriptBinding;
struct Panel { byte data[6]; u8 group; byte reserved[33]; };
extern "C" void* GetTopology_140720DC0(VM*, int);
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void RemovePanel_14071C580(unsigned);
extern "C" void InsertPanel_14071C470(unsigned);
extern "C" void* g_Topologies_164708D00[];
extern "C" Panel g_Panels_1646E4680[];
extern "C" const char g_InvalidCategory_141409020[];
extern "C" const char g_InvalidGroup_141408A60[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* g_Engine_14D415040;
extern "C" void* g_Video_14D40B2F0;

static FORCEINLINE int Integer(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

static FORCEINLINE int FinishUI(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1407a3f70 symbol=SetCodeTopology_1407A3F70 status=cleaned name=SetCodeTopology subsys=client_entities
extern "C" DECOMP_NOINLINE int SetCodeTopology_1407A3F70(VM* vm)
{
    void* topology = GetTopology_140720DC0(vm, 1);
    int result;
    if (!topology)
        result = -1;
    else
    {
        int index = Integer(vm->args[2]);
        if (unsigned(index) >= 1)
        {
            ScriptError_1408DDB70(g_InvalidCategory_141409020, index, 1);
            result = -1;
        }
        else
        {
            g_Topologies_164708D00[index] = topology;
            result = 0;
        }
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407a44b0 symbol=SetDrawGroup_1407A44B0 status=cleaned name=SetDrawGroup subsys=client_entities
extern "C" DECOMP_NOINLINE int SetDrawGroup_1407A44B0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    int group = Integer(vm->args[2]);
    int result;
    if (unsigned(group - 2) >= 6)
    {
        ScriptError_1408DDB70(g_InvalidGroup_141408A60, group);
        result = -1;
    }
    else
    {
        unsigned index = handle & 0xfff;
        RemovePanel_14071C580(index);
        g_Panels_1646E4680[index].group = u8(group);
        InsertPanel_14071C470(index);
        result = 0;
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407aebb0 symbol=PlayBinkChannel_1407AEBB0 status=cleaned name=PlayBinkChannel subsys=client_entities
extern "C" DECOMP_NOINLINE int PlayBinkChannel_1407AEBB0(VM* vm)
{
    const Value* args = vm->args;
    float volume = args[4].type == 0x5000004 ? args[4].number : float(args[4].integer);
    int loop = args[3].integer;
    int channel = Integer(args[1]);
    const char* path = args[2].stringObject + 0x40;
    if (unsigned(channel) > 9)
        ScriptError_1408DDB70("Bink channel %i invalid. ID must be in the range 0 - %u\n", channel, 9);
    else
    {
        using Play = void (*)(void*, int, const char*, bool, float);
        (*static_cast<Play**>(g_Video_14D40B2F0))[0x88 / 8](g_Video_14D40B2F0, channel, path, loop != 0, volume);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407afe30 symbol=HasEntitlement_1407AFE30 status=cleaned name=HasEntitlement subsys=client_entities
extern "C" DECOMP_NOINLINE int HasEntitlement_1407AFE30(VM* vm)
{
    using Count = unsigned (*)(void*);
    using Query = bool (*)(void*, int);
    int index = Integer(vm->args[1]);
    s64 count = (*static_cast<Count**>(g_Engine_14D415040))[0xe8 / 8](g_Engine_14D415040);
    bool result;
    if (index >= 0 && s64(index) < count)
        result = (*static_cast<Query**>(g_Engine_14D415040))[0xf0 / 8](g_Engine_14D415040, index);
    else
    {
        ScriptError_1408DDB70("Only 0-%d entitlements currently supported by code.", count);
        result = false;
    }
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
}
