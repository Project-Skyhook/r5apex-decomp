#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CompleteCaptionEmitCommand.
// ---------------------------------------------------------------------------

namespace
{
struct CaptionTable
{
    struct Methods
    {
        void* reserved[20];
        const char* (*GetName)(CaptionTable*, int index);
        void* reserved1;
        int (*First)(CaptionTable*);
        int (*Next)(CaptionTable*, int index);
    }* methods;
};

extern "C" CaptionTable* g_CaptionTable_14D40B388;
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static DECOMP_FORCEINLINE int UpperAscii(int c)
{
    return static_cast<unsigned>(c - 'a') <= 'z' - 'a' ? c - ('a' - 'A') : c;
}

static DECOMP_FORCEINLINE bool CaptionPrefixMatches(const char* name, const char* prefix, size_t length)
{
    if (prefix && length)
    {
        do
        {
            int a = static_cast<signed char>(*name++);
            const int b = static_cast<signed char>(*prefix++);
            --length;
            if (a != b)
            {
                a = UpperAscii(a);
                if (a != UpperAscii(b))
                    return false;
            }
            if (!a)
                break;
        } while (length);
    }
    return true;
}
}

// @decomp va=0x1406f9d70 symbol=CompleteCaptionEmitCommand status=cleaned name=CompleteCaptionEmitCommand subsys=client_entities
extern "C" DECOMP_NOINLINE int CompleteCaptionEmitCommand(const char* query, char (*commands)[128])
{
    int count = 0;
    if (!g_CaptionTable_14D40B388)
        return 0;

    const char* prefix = nullptr;
    size_t prefixLength = 0;
    if (strstr(query, "cc_emit") && strlen(query) > 8)
    {
        prefix = query + 8;
        prefixLength = strlen(prefix);
    }

    int index = g_CaptionTable_14D40B388->methods->First(g_CaptionTable_14D40B388);
    while (index != -1)
    {
        if (count >= 128)
            break;
        const char* name = g_CaptionTable_14D40B388->methods->GetName(g_CaptionTable_14D40B388, index);
        if (name && (!prefix || CaptionPrefixMatches(name, prefix, prefixLength)))
        {
            Format_14047CBE0(commands[count], sizeof(commands[count]), "%s %s", "cc_emit", name);
            ++count;
        }
        index = g_CaptionTable_14D40B388->methods->Next(g_CaptionTable_14D40B388, index);
    }

    return count;
}
