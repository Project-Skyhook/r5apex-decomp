// Source Engine tier1: ConCommandBase_Delete, ConCommand_Delete, ConCommandBase_SetText, and ConVar_SetText implementations.
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

namespace
{
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" byte g_BaseTable_14136BB38[];

struct CommandBase
{
    void* vtable;
    byte fields[0x28];
    char* text;

    FORCEINLINE void SetText(const char* value)
    {
        if (text)
            VecAllocEC3()->Free(text);
        text = value ? CopyString_1401B3310(value) : nullptr;
    }

    FORCEINLINE void Destroy(unsigned flags, size_t size)
    {
        vtable = g_BaseTable_14136BB38;
        if (text)
        {
            VecAllocEC3()->Free(text);
            text = nullptr;
        }
        if (flags & 1)
            Delete_14117FCF0(this, size);
    }
};

struct Variable
{
    byte fields[0x48];
    CommandBase* parent;
};
}

// @decomp va=0x14046f360 symbol=ConCommandBase_Delete_14046F360 status=cleaned name=ConCommandBase_Delete subsys=engine_core
extern "C" DECOMP_NOINLINE CommandBase* ConCommandBase_Delete_14046F360(CommandBase* self, unsigned flags)
{
    self->Destroy(flags, 0x40);
    return self;
}

// @decomp va=0x14046f7d0 symbol=ConCommand_Delete_14046F7D0 status=cleaned name=ConCommand_Delete subsys=engine_core
extern "C" DECOMP_NOINLINE CommandBase* ConCommand_Delete_14046F7D0(CommandBase* self, unsigned flags)
{
    self->Destroy(flags, 0x68);
    return self;
}

// @decomp va=0x14046f4f0 symbol=ConCommandBase_SetText_14046F4F0 status=cleaned name=ConCommandBase_SetText subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_SetText_14046F4F0(CommandBase* self, const char* value)
{
    self->SetText(value);
}

// @decomp va=0x14046fee0 symbol=ConVar_SetText_14046FEE0 status=cleaned name=ConVar_SetText subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVar_SetText_14046FEE0(Variable* self, const char* value)
{
    self->parent->SetText(value);
}
