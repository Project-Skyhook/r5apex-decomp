// Server template entity name fixup helper.
#include <string.h>

namespace
{
struct Template
{
    char* name;
    char* data;
    char pad[8];
    int size;
    char* fixedData;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual char* Allocate(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static __forceinline Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

extern "C" Template** g_Entities_165D2D4C0;
extern "C" int g_TemplateIndex_14D4ECC70;
extern "C" char g_TemplateMarker_141577EF8[];
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

static __forceinline char* Allocate(size_t size)
{
    return Memory()->Allocate(size);
}

static __forceinline bool IsMarker(const char* p)
{
    if (*p != g_TemplateMarker_141577EF8[0])
        return false;
    for (int i = 1; i < 5; ++i)
        if ((unsigned char)(p[i] - '0') > 9)
            return false;
    return true;
}

// @decomp va=0x140e1b210 symbol=FixTemplateNames_140E1B210 status=cleaned name=FixTemplateNames subsys=server_and_world
extern "C" char* FixTemplateNames_140E1B210(int index)
{
    if (!g_Entities_165D2D4C0[index]->fixedData)
    {
        g_Entities_165D2D4C0[index]->fixedData = Allocate(g_Entities_165D2D4C0[index]->size);
        Template* item = g_Entities_165D2D4C0[index];
        size_t size = item->size;
        char* dest = item->fixedData;
        strncpy(dest, item->data, size);
        if ((long long)size > 0)
            dest[size - 1] = 0;
    }

    char* suffix = Allocate(6);
    Format_14047CBE0(suffix, 6, "%c%.4d", g_TemplateMarker_141577EF8[0], g_TemplateIndex_14D4ECC70);
    char* p = g_Entities_165D2D4C0[index]->fixedData;
    do
    {
        if (IsMarker(p))
        {
            memcpy(p, suffix, 5);
            p += 5;
        }
    } while (*++p);

    Memory()->Free(suffix);
    return g_Entities_165D2D4C0[index]->fixedData;
}
