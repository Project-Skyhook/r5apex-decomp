// Server world: releases script references and tears down an entity output record.
#include "tier0/platform.h"

struct OutputAction
{
    union { OutputAction* freeNext; int type; };
    byte pad[0x20];
    int script;
    byte data[0x1c];
    OutputAction* next;
};
struct EntityOutput
{
    void* methods;
    byte pad[0x18];
    OutputAction* first;
};
extern "C" byte methods_1414DB3D0[];
extern "C" byte* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, void*);
extern "C" int g_Used_1423A43FC;
extern "C" OutputAction* g_Free_1423A4410;

// @decomp va=0x140d0d0c0 symbol=DestroyOutput_140D0D0C0 status=cleaned name=DestroyOutput subsys=server_and_world
extern "C" void DestroyOutput_140D0D0C0(EntityOutput* self)
{
    self->methods = methods_1414DB3D0;
    OutputAction* action = self->first;
    while (action)
    {
        OutputAction* next = action->next;
        if (action->type == 1 && action->script & 0x8000000)
        {
            byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
            Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, &action->script);
        }
        --g_Used_1423A43FC;
        action->freeNext = g_Free_1423A4410;
        g_Free_1423A4410 = action;
        action = next;
    }
}
