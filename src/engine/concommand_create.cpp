#include "tier0/platform.h"
namespace
{
struct ConCmdBase
{
    void** vtable;
    ConCmdBase* next;
    u8 registered;
    u8 padding[7];
    const char* name;
    const char* help;
    const char* tip;
    u64 reserved;
    u32 flags;
};
extern "C" ConCmdBase* g_Commands_14D40E7C0;
extern "C" void* g_Accessor_14D40E7C8;
}

// @decomp va=0x14046f3f0 size=114 status=cleaned symbol=ConCommandBase_CreateSimple subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_CreateSimple(ConCmdBase* self, const char* name, const char* help, u32 flags, const char* tip)
{
    self->registered = 0;
    self->name = name;
    self->help = help ? help : "";
    self->flags = flags;
    self->tip = tip ? tip : "";
    ConCmdBase* next = nullptr;
    self->reserved = 0;
    if (!(flags & 0x41084280u))
    {
        flags |= 2;
        self->flags = flags;
    }
    if (!(flags & 1))
    {
        next = g_Commands_14D40E7C0;
        g_Commands_14D40E7C0 = self;
    }
    using Init = void (*)(ConCmdBase*);
    if (g_Accessor_14D40E7C8)
    {
        self->next = next;
        return reinterpret_cast<Init>(self->vtable[0x68 / 8])(self);
    }
    self->next = next;
}
