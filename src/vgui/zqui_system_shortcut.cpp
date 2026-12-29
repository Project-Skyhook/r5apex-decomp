#include <string.h>
#include "tier0/platform.h"

namespace {
struct Persist {
    struct Methods {
        void* slots[2];
        unsigned (*Release)(Persist*);
        void* slots3[3];
        int (*Save)(Persist*, const wchar_t*, int);
    }* methods;
};
struct Link {
    struct Methods {
        int (*Query)(Link*, const void*, Persist**);
        void* addRef;
        unsigned (*Release)(Link*);
        void* slots3[6];
        int (*SetWorkingDirectory)(Link*, const char*);
        void* getArguments;
        int (*SetArguments)(Link*, const char*);
        void* slots12[5];
        int (*SetIcon)(Link*, const char*, int);
        void* slots18[2];
        int (*SetPath)(Link*, const char*);
    }* methods;
};
extern "C" int FileStat_1411BA30C(const char*, void*);
extern "C" const byte linkIID_1412A5700[];
extern "C" const byte linkClass_1412ECD40[];
extern "C" const byte persistIID_1412ECD20[];
extern "C" __declspec(dllimport) int CoCreateInstance(const void*, void*, unsigned, const void*, Link**);
extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned, unsigned, const char*, int, wchar_t*, int);
}

// @decomp va=0x140512af0 symbol=System_Shortcut_140512AF0 status=cleaned name=vgui::System::CreateShortcut subsys=vgui_and_input
extern "C" bool System_Shortcut_140512AF0(void*, const char* name, const char* path, const char* arguments, const char* directory, const char* icon)
{
    bool saved = false;
    char filename[260];
    strcpy(filename, name);
    byte info[56];
    if (FileStat_1411BA30C(name, info) != -1)
        return false;
    Link* link;
    if (CoCreateInstance(linkClass_1412ECD40, nullptr, 1, linkIID_1412A5700, &link) >= 0)
    {
        link->methods->SetPath(link, path);
        link->methods->SetArguments(link, arguments);
        if (directory && *directory)
            link->methods->SetWorkingDirectory(link, directory);
        if (icon && *icon)
            link->methods->SetIcon(link, icon, 0);
        Persist* persist;
        if (link->methods->Query(link, persistIID_1412ECD20, &persist) >= 0)
        {
            wchar_t wide[260];
            MultiByteToWideChar(0, 1, filename, -1, wide, 260);
            if (persist->methods->Save(persist, wide, 1) >= 0)
                saved = true;
            persist->methods->Release(persist);
        }
        link->methods->Release(link);
    }
    return saved;
}
