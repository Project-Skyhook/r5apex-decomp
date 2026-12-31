#include "tier0/platform.h"
#include <cstdarg>

namespace
{
struct MessageChars
{
    struct Methods
    {
        void* reserved[3];
        void (*PrintfColor)(MessageChars*, s32, s32, s32, s32, s32, s32, s32, s32, const char*, ...);
    }* methods;
};
}

// @decomp va=0x14074eaf0 symbol=MessageChars_PrintDefault_14074EAF0 status=cleaned name=CMessageChars::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE void MessageChars_PrintDefault_14074EAF0(MessageChars* self, float, s32 x, s32 y,
    s32 flags, s32 font, const char* format, ...)
{
    auto* methods = self->methods;
    va_list args;
    va_start(args, format);
    methods->PrintfColor(self, x, y, flags, 0xc0, 0xc0, 0xc0, 0xff, font, format, args);
    va_end(args);
}
