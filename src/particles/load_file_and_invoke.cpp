// @decomp va=0x140bd6320 symbol=LoadFileAndInvoke_140BD6320 status=cleaned subsys=particles
#include "tier0/platform.h"
#include <malloc.h>

namespace
{
struct Callback
{
    using Fn = void (*)(Callback*, const char*, const char*);
    Fn* vtbl;
};

struct FSInner
{
    struct Vtbl
    {
        void* pad00[2];
        void* (*Open)(FSInner*, const char*, const char*, const char*, u32);
        void (*Close)(FSInner*, void*);
        void* pad20[3];
        u64 (*Size)(FSInner*, void*);
    };
    Vtbl* vtbl;
};

struct FileSystem
{
    struct Vtbl
    {
        void* pad00[0x1e0 / 8];
        void (*Read)(FileSystem*, void*, u64, u64, void*);
    };
    Vtbl* vtbl;
    FSInner inner;
};

extern "C" const char g_Mode_141323CD0[];
extern "C" const char g_PathId_141323CC8[];
extern "C" const char g_WarnFmt_141459AC8[];
extern "C" const char g_Channel_1414E45A0[];
extern "C" void Warning_140464C60(const char*, const char*, const char*);
} // namespace

extern "C" DECOMP_NOINLINE void LoadFileAndInvoke_140BD6320(const char* name, Callback* cb, FileSystem* fs)
{
    void* fh = fs->inner.vtbl->Open(&fs->inner, name, g_Mode_141323CD0, g_PathId_141323CC8, 0);
    if (fh)
    {
        u64 sz = fs->inner.vtbl->Size(&fs->inner, fh);
        u64 allocSz = sz + 1;
        char* buf = static_cast<char*>(_alloca((allocSz + 15) & ~15ULL));
        fs->vtbl->Read(fs, buf, allocSz, sz, fh);
        fs->inner.vtbl->Close(&fs->inner, fh);
        buf[sz] = '\0';
        cb->vtbl[1](cb, name, buf);
    }
    else
    {
        Warning_140464C60(g_Channel_1414E45A0, name, g_WarnFmt_141459AC8);
    }
}
