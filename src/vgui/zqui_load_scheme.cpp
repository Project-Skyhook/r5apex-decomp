#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct String
{
    char* text;
    s64 capacity, grow, length;
};
struct KeyValues
{
    byte pad[0x30];
    KeyValues* next;
    KeyValues* child;
};
struct Scheme
{
    byte pad[0x10];
    String file, tag;
    KeyValues *data, *base, *colors, *properties, *groups;
    byte pad2[0x50];
    void* owner;
};
struct Setting
{
    const char* key;
    const char* alias;
    const char* fallback;
};
extern "C" const Setting defaults_14171D120[115];
extern "C" void Assign_14047FA30(String*, const char*, size_t);
extern "C" void Grow_1401C8320(String*, s64);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetValue_140474FD0(KeyValues*, const char*);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" const char* Resolve_140527040(Scheme*, const char*);
extern "C" void LoadFonts_140524B10(Scheme*);
extern "C" void LoadBorders_140526780(Scheme*);
extern "C" void LoadProperty_140524790(Scheme*, KeyValues*, char*, int);
}

// @decomp va=0x140524510 symbol=LoadScheme_140524510 status=cleaned name=vgui::Scheme::LoadFromFile subsys=vgui_and_input
extern "C" void LoadScheme_140524510(Scheme* self, void* owner, const char* file, const char* tag, KeyValues* data)
{
    auto& path = self->file;
    Assign_14047FA30(&path, file, file ? strlen(file) + 1 : 0);
    if (!path.length) {
        path.length = 1;
        _ReadWriteBarrier();
        if (path.capacity < 1) {
            Grow_1401C8320(&path, 1 - path.capacity);
            if (path.capacity < 1)
                path.length = path.capacity;
        }
        path.text[0] = 0;
    }
    for (char* c = path.text; *c; ++c) {
        if (*c == '/' || *c == '\\')
            *c = '\\';
    }

    self->data = data;
    self->owner = owner;
    self->base = Find_1404744E0(self->data, "BaseSettings", true);
    self->colors = Find_1404744E0(self->data, "Colors", true);
    self->properties = Find_1404744E0(self->data, "InheritableProperties", true);
    self->groups = Find_1404744E0(self->data, "ButtonChildGroups", true);
    auto name = Find_1404744E0(self->data, "Name", true);
    if (auto key = Find_1404744E0(name, "Name", true))
        SetValue_140474FD0(key, tag);
    if (tag) {
        Assign_14047FA30(&self->tag, tag, strlen(tag) + 1);
    } else {
        const char* source = "";
        if (path.length)
            source = path.text;
        Warning_140464C60("You need to name the scheme (%s)!", source);
        Assign_14047FA30(&self->tag, "default", 8);
    }

    auto entry = defaults_14171D120;
    for (int n = 0; n < 115; ++n, ++entry) {
        const auto& setting = *entry;
        if (!Find_1404744E0(self->base, setting.key, false)) {
            auto value = setting.alias ? Resolve_140527040(self, setting.alias) : setting.fallback;
            if (auto key = Find_1404744E0(self->base, setting.key, true))
                SetValue_140474FD0(key, value);
        }
    }
    LoadFonts_140524B10(self);
    LoadBorders_140526780(self);
    if (self->properties) {
        char buffer[128];
        for (auto item = self->properties->child; item; item = item->next)
            LoadProperty_140524790(self, item, buffer, 0);
    }
}
