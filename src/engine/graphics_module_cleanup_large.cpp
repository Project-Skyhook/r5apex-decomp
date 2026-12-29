// Source Engine: Releases graphics module resources during teardown.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace
{
struct Resource
{
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual unsigned release() = 0;
};
struct GraphicsModule
{
    void* methods;
    HMODULE module;
    Resource* first;
    Resource* second;
    HGDIOBJ object;
    u64 reserved;
    void* data;
    s64 index;
    u8 pad[12];
    unsigned job;
};
}
extern "C" CRITICAL_SECTION g_lock_16069FBC8;
extern "C" void Wait_14045BF20(unsigned, int, s64);

// @decomp va=0x1402a4930 symbol=ReleaseGraphicsModule_1402A4930 status=cleaned name=ReleaseGraphicsModule subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseGraphicsModule_1402A4930(GraphicsModule* self)
{
    Wait_14045BF20(self->job, 0, -1);
    EnterCriticalSection(&g_lock_16069FBC8);
    if (self->second)
        self->second->release();
    if (self->first)
        self->first->release();
    if (self->object)
        DeleteObject(self->object);
    if (self->module)
    {
        FreeLibrary(self->module);
        self->module = nullptr;
    }
    self->first = nullptr;
    self->second = nullptr;
    self->data = nullptr;
    self->index = -1;
    self->object = nullptr;
    self->module = nullptr;
    LeaveCriticalSection(&g_lock_16069FBC8);
}
