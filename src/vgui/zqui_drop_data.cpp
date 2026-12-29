#include <string.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
struct DropFormat {
    u16 format;
    void* target;
    int aspect;
    int index;
    int medium;
};
struct Medium {
    int type;
    void* handle;
    void* release;
};
struct DataObject {
    struct Methods {
        void* slots[3];
        int (*GetData)(DataObject*, DropFormat*, Medium*);
    }* methods;
};
extern "C" __declspec(dllimport) void* GlobalLock(void*);
extern "C" __declspec(dllimport) int GlobalUnlock(void*);
extern "C" __declspec(dllimport) void ReleaseStgMedium(Medium*);
extern "C" __declspec(dllimport) unsigned DragQueryFileA(void*, unsigned, char*, unsigned);
extern "C" KeyValues* CreatePair_140473060(void*, const char*, const char*, const char*, const char*, const char*);
extern "C" KeyValues* CreateText_140472DC0(void*, const char*, const char*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x140513310 symbol=Drop_GetData_140513310 status=cleaned name=vgui::DropTarget::GetDragData subsys=vgui_and_input
extern "C" KeyValues* Drop_GetData_140513310(void*, DataObject* object)
{
    DropFormat format;
    format.format = 1;
    format.aspect = 1;
    format.index = -1;
    format.medium = 1;
    format.target = nullptr;
    Medium medium;
    KeyValues* result = nullptr;
    if (!object->methods->GetData(object, &format, &medium))
    {
        if (medium.type == 1)
        {
            auto text = static_cast<const char*>(GlobalLock(medium.handle));
            auto mem = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
            if (mem)
                result = CreatePair_140473060(mem, "DragDrop", "type", "text", "text", text);
            GlobalUnlock(medium.handle);
        }
        ReleaseStgMedium(&medium);
    }
    else
    {
        format.format = 15;
        if (!object->methods->GetData(object, &format, &medium) && medium.type == 1)
        {
            auto mem = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
            result = mem ? CreateText_140472DC0(mem, "DragDrop", "type", "files") : nullptr;
            auto list = FindKey_1404744E0(result, "list", true);
            auto drop = GlobalLock(medium.handle);
            char path[512];
            int count = DragQueryFileA(drop, -1, path, sizeof(path) - 1);
            for (int i = 0; i < count; ++i)
            {
                char index[32];
                Format_14047CBE0(index, sizeof(index), "%d", i);
                DragQueryFileA(drop, i, path, sizeof(path) - 1);
                if (auto key = FindKey_1404744E0(list, index, true))
                    SetString_140474FD0(key, path);
            }
            GlobalUnlock(medium.handle);
        }
    }
    return result;
}
