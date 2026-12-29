// Server: entity restore callback helper.
#include "tier0/platform.h"
namespace {
struct Controller;
struct ControllerMethods { void* first; void (*SetEventHandler)(Controller*, void*); };
struct Controller { ControllerMethods* methods; };
struct Entity { byte pad[0xb38]; Controller* controller; byte handler[8]; };
extern "C" void Restore_140CF9FD0(Entity*);
}

// @decomp va=0x140d44b80 symbol=OnRestore_140D44B80 status=cleaned name=OnRestore subsys=server_and_world
extern "C" DECOMP_NOINLINE void OnRestore_140D44B80(Entity* self)
{
    Restore_140CF9FD0(self);
    if (self->controller)
        self->controller->methods->SetEventHandler(self->controller, self->handler);
}
