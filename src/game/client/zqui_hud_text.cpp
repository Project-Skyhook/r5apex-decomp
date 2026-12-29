// HUD panels: updates text buffers with CUtlMemory growth.
#include "tier0/platform.h"

extern "C" size_t strlen(const char*);
namespace
{
struct StringBuffer
{
    char* data;
    s64 capacity;
    s64 growSize;
    s64 length;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void UtlMem1_Grow(StringBuffer*, s64);
extern "C" void CUtlString_SetDirect(StringBuffer*, const char*, s64);

FORCEINLINE void ResetText(StringBuffer* text, const char* value)
{
    text->length = 0;
    if (text->capacity < 0)
    {
        UtlMem1_Grow(text, -text->capacity);
        if (text->capacity < 0)
            text->length = text->capacity;
    }
    if (text->growSize >= 0)
    {
        if (text->data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->Free(text->data);
            text->data = nullptr;
        }
        text->capacity = 0;
    }
    if (value)
        CUtlString_SetDirect(text, value, strlen(value) + 1);
}
}

// @decomp va=0x140948cb0 symbol=Hud_SetText_140948CB0 status=cleaned name=Hud_SetText_948CB0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetText_140948CB0(byte* __restrict self, const char* value)
{
    ResetText(reinterpret_cast<StringBuffer*>(self + 0x520), value);
}

// @decomp va=0x14094dff0 symbol=Hud_SetText_14094DFF0 status=cleaned name=Hud_SetText_94DFF0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetText_14094DFF0(byte* __restrict self, const char* value)
{
    ResetText(reinterpret_cast<StringBuffer*>(self + 0x340), value);
}

