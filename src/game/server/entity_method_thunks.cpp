// Server entity method forwarding thunks and CUtlVectorDataOps clear helper.
#include "tier0/platform.h"

extern "C" void Sub_14047ED80(void* self, const char* text); // 0x14047ed80
extern "C" void Sub_140D6E040(void* self, bool enabled); // 0x140d6e040
extern "C" void Sub_140DD76C0(void* self, float value, bool first, bool second); // 0x140dd76c0
extern "C" void Sub_140E460D0(void* self, bool enabled, u32 mask); // 0x140e460d0
extern "C" void Sub_140F406F0(void* data); // 0x140f406f0
extern byte g_Object_1423935B0[];

// @decomp va=0x140c67670 symbol=Method_Forward_140C67670 status=cleaned name=Method_Forward subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_Forward_140C67670(const char* text)
{
    Sub_14047ED80(g_Object_1423935B0, text);
}

// @decomp va=0x140d0c540 symbol=Method_Forward_140D0C540 status=cleaned name=sub_140d0c540 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_Forward_140D0C540(void* self, bool enabled)
{
    Sub_140E460D0(self, enabled, 0x1000000u);
}

// @decomp va=0x140d6e140 symbol=Method_Forward_140D6E140 status=cleaned name=Method_Forward subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_Forward_140D6E140(byte* self)
{
    Sub_140D6E040(self, self[0xb15] == 0);
}

// @decomp va=0x140dd7790 symbol=Method_Forward_140DD7790 status=cleaned name=Method_Forward subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_Forward_140DD7790(void* self, float value, bool second)
{
    Sub_140DD76C0(self, value, false, second);
}

// @decomp va=0x140f37fb0 symbol=CUtlVectorDataOps_ClearVector_140F37FB0 status=cleaned name=CUtlVectorDataOps::ClearVector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_ClearVector_140F37FB0(void*, void** data)
{
    Sub_140F406F0(*data);
}
