// @decomp va=0x14051aae0 symbol=ImageBorder__SetName_vm status=cleaned subsys=vgui_and_input
// @decomp-ltcg
#include "tier0/memalloc.h"
#include "tier0/wide_bits.h"
#include <string.h>

namespace
{
struct ImageBorder
{
    u8 pad00[0x18];
    char* m_pszName;
};

static __forceinline void MemFree(void* ptr)
{
    MemAlloc_Get()->FreeImpl(ptr);
}
} // namespace

extern "C" DECOMP_NOINLINE void ImageBorder__SetName_vm(ImageBorder* self, const char* name)
{
    if (self->m_pszName)
    {
        MemFree(self->m_pszName);
    }
    s32 n = static_cast<s32>(strlen(name));
    IMemAlloc* p = g_pMemAlloc_14D40B538;
    if (!p)
    {
        p = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = p;
    }
    s64 len = static_cast<s64>(n) + 1;
    char* dst = static_cast<char*>(p->AllocImpl(len));
    self->m_pszName = dst;
    strncpy(dst, name, len);
    if (len > 0)
    {
        dst[WideOps::ThroughCarry(static_cast<u64>(len)) - 1] = '\0';
    }
}
