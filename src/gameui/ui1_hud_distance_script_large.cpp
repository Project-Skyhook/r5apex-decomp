// Source Engine gameui: ScriptSetAutoTextVector and ScriptSetAutoTextEntity implementations.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[193];
        bool (*IsLabel)(Panel*);
    }* methods;
};

struct AutoText
{
    virtual ~AutoText() = default;
    void* reserved;
    AutoText* next;
    AutoText* previous;
};

struct Element
{
    byte reserved[0x28];
    Panel* panel;
    byte pad[0x128];
    AutoText* text;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte g_HudType_142337A70;
extern "C" Element* GetNative_141056980(void*, void*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" AutoText* g_First_14D4E6D00;
extern "C" AutoText* InitVector_140972F70(void*, Panel*, const void*, const char*, bool);
extern "C" AutoText* InitEntity_140973290(void*, Panel*, const void*, const char*, bool);

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE AutoText* Create(Panel* panel, const void* target, const char* format, bool precise)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto memory = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, size);
    return memory ? init(memory, panel, target, format, precise) : nullptr;
}

template<size_t size, AutoText* (*init)(void*, Panel*, const void*, const char*, bool)>
static FORCEINLINE void Update(Element* item, const void* target, int type, const char* format, const char* error)
{
    if (item->text)
    {
        delete item->text;
        item->text = nullptr;
    }
    auto panel = item->panel;
    if (panel && panel->methods->IsLabel(panel))
    {
        switch (type)
        {
        case 43:
            item->text = Create<size, init>(panel, target, format, false);
            break;
        case 44:
            item->text = Create<size, init>(panel, target, format, true);
            break;
        default:
            Report_1408DDB70(error);
            break;
        }
    }
    auto text = item->text;
    if (text && !text->next && !text->previous && g_First_14D4E6D00 != text)
    {
        if (g_First_14D4E6D00)
            g_First_14D4E6D00->previous = text;
        text->next = g_First_14D4E6D00;
        g_First_14D4E6D00 = text;
    }
}
}

// @decomp va=0x14097e200 symbol=ScriptSetAutoTextVector_14097E200 status=cleaned name=ScriptSetAutoTextVector subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScriptSetAutoTextVector_14097E200(void* object, const void* target, int type, const char* format)
{
    auto item = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!item)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return;
    }
    Update<0x58, InitVector_140972F70>(item, target, type, format,
        "SetAutoTextVector must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}

// @decomp va=0x14097e4f0 symbol=ScriptSetAutoTextEntity_14097E4F0 status=cleaned name=ScriptSetAutoTextEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScriptSetAutoTextEntity_14097E4F0(void* object, const void* target, int type, const char* format)
{
    auto item = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!item)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return;
    }
    Update<0x50, InitEntity_140973290>(item, target, type, format,
        "SetAutoTextEntity must be called with HATT_DISTANCE_METERS or HATT_DISTANCE_METERS_PRECISE");
}

