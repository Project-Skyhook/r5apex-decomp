#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetClientMessage.
// ---------------------------------------------------------------------------

namespace ClientUiMessage
{
using namespace ScriptBinding;
struct MessageQueue;
struct QueueMethods
{
    void* reserved[0xc78/8];
    int (*GetMessage)(MessageQueue*, const char**);
    void (*Acknowledge)(MessageQueue*, int);
};
struct MessageQueue { QueueMethods* methods; };

extern "C" MessageQueue* g_Queue_14D415040;
extern "C" int g_Struct_1422D9D98, g_Id_1422E28A0, g_Text_1422DCB38;
extern "C" void SQ_NewStruct_141063280(VM*, int);
extern "C" void SQ_SetField_1410633B0(VM*, int);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

// @decomp va=0x1407a78b0 symbol=GetClientMessage_1407A78B0 status=cleaned name=GetClientMessage subsys=client_entities
extern "C" DECOMP_NOINLINE int GetClientMessage_1407A78B0(VM* vm)
{
    const char* text;
    int id = g_Queue_14D415040->methods->GetMessage(g_Queue_14D415040, &text);
    SQ_NewStruct_141063280(vm, g_Struct_1422D9D98);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = id;
    PushValue(vm, result);
    SQ_SetField_1410633B0(vm, g_Id_1422E28A0);
    SQ_PushString_141061A50(vm, text, -1);
    SQ_SetField_1410633B0(vm, g_Text_1422DCB38);
    g_Queue_14D415040->methods->Acknowledge(g_Queue_14D415040, id);
    return Finish(vm, 1);
}
}
