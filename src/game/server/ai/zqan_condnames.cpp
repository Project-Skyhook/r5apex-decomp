#include "tier0/platform.h"

namespace
{
struct Writer;
struct WriterMethods
{
    void* reserved[22];
    void (*Write)(Writer*, const char*);
};
struct Writer
{
    WriterMethods* methods;
    void Write(const char* value) { methods->Write(this, value); }
};
extern "C" const char* g_ConditionNames_165DB0F08[];
}

// @decomp va=0x140eb6c60 symbol=WriteConditionNames_140EB6C60 status=cleaned name=WriteConditionNames subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void WriteConditionNames_140EB6C60(void*, Writer* writer, const u32* bits)
{
    for (int i = 0; i < 78; ++i)
    {
        if (bits[i >> 5] & (1u << (i & 31)))
            writer->Write(i == -1 ? "<<null>>" : g_ConditionNames_165DB0F08[i]);
    }
    writer->Write("");
}
