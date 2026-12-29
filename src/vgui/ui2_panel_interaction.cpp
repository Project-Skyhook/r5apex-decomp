// Source Engine vgui: vgui::RichTextThreadSafe::SetRichTextGroup and FindDragSource helpers.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct LockedRichText
{
    byte reserved[0x328];
    char value[32];
    byte fields[0x80];
    byte lock[40];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct ScopedLock
{
    void* lock;
    FORCEINLINE explicit ScopedLock(void* section) : lock(section) { EnterCriticalSection(lock); }
    FORCEINLINE ~ScopedLock() { LeaveCriticalSection(lock); }
};

struct Panel
{
    struct Methods
    {
        void* reserved[46];
        Panel* (*GetParent)(Panel*);
        void* reserved2[120];
        bool (*CanStartDrag)(Panel*);
        void* reserved3[5];
        Panel* (*FindDragSource)(Panel*, const void*);
    }* methods;
    byte reserved[0x28];
    struct DragState
    {
        byte fields[0x58];
        bool draggable;
    }* drag;
};
}

// @decomp va=0x1404e0160 symbol=SetRichTextGroup_1404E0160 status=cleaned name=vgui::RichTextThreadSafe::SetRichTextGroup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SetRichTextGroup_1404E0160(LockedRichText* panel, const char* name)
{
    ScopedLock lock(panel->lock);
    if (strlen(name) >= sizeof(panel->value))
        return false;
    strcpy(panel->value, name);
    return true;
}

// @decomp va=0x1404d0380 symbol=FindDragSource_1404D0380 status=cleaned name=FindDragSource subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FindDragSource_1404D0380(Panel* panel, const void* event)
{
    if (panel->drag->draggable && panel->methods->CanStartDrag(panel))
        return panel;
    if (panel->methods->GetParent(panel))
    {
        Panel* parent = panel->methods->GetParent(panel);
        return parent->methods->FindDragSource(parent, event);
    }
    return nullptr;
}
