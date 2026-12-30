#include "tier0/platform.h"

namespace
{
struct StrField
{
    const char* ptr; // 0x00
    u64 pad08;       // 0x08
    u64 pad10;       // 0x10
    u64 len;         // 0x18
};
static_assert(sizeof(StrField) == 0x20, "StrField");

struct Loader
{
    u8 pad0[0x50];
    StrField dir;  // 0x50
    StrField name; // 0x70
    u8 pad90[0x138 - 0x90];
    StrField* items; // 0x138
    u8 pad140[0x10];
    s32 itemCount;        // 0x150
};

struct IFileSystem
{
    struct Vtbl
    {
        void* pad[22];
        void (*AddSearchPath)(IFileSystem*, const char*, const char*); // +0xb0
    }* vtbl;
};

extern "C" IFileSystem* g_pFileSystem_14D40B390;
extern "C" {
    s32 Format_14047CBE0(char* out, s32 maxLen, const char* fmt, ...);
    void Loader_LoadLst_14044DD20(Loader* self, const char* name);
    char* StudioLog_CtorFormat(char* buf, const char* fmt, const char* arg);
}
}

// @decomp va=0x14044e240 symbol=Loader_LoadAllLists_14044E240 status=cleaned name=Loader::LoadAllLists subsys=engine_core
extern "C" DECOMP_NOINLINE void Loader_LoadAllLists_14044E240(Loader* self)
{
    const char* name = "";
    if (self->name.len)
        name = self->name.ptr;
    const char* dir = "";
    if (self->dir.len)
        dir = self->dir.ptr;
    char path[0x104];
    Format_14047CBE0(path, sizeof(path), "%s\\%s", dir, name);
    g_pFileSystem_14D40B390->vtbl->AddSearchPath(g_pFileSystem_14D40B390, path, "GAME");
    Loader_LoadLst_14044DD20(self, "all.lst");
    Loader_LoadLst_14044DD20(self, "engine.lst");
    for (s32 i = 0; i < self->itemCount; ++i)
    {
        StrField* it = &self->items[i];
        const char* s = "";
        if (it->len)
            s = it->ptr;
        char buf[0x118];
        Loader_LoadLst_14044DD20(self, StudioLog_CtorFormat(buf, "%s.lst", s) + 9);
    }
}
