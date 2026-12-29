// Client UI: clears and optionally unbinds entries in KeyboardBindingsPanel.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues;
struct BindingList
{
    struct Methods
    {
        void* slots[72];
        void (*Invalidate)(BindingList*, bool, bool);
        void* reserved[196];
        KeyValues* (*GetItem)(BindingList*, int);
        void* unused;
        void (*ApplyChanges)(BindingList*, int);
        void* pad[2];
        int (*Count)(BindingList*);
        int (*ItemId)(BindingList*, int);
    }* methods;
};
struct Bindings
{
    byte reserved[0x3f0];
    BindingList* list;
};
extern "C" const char* g_Columns_14131AB00[2];
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" size_t Start_14029A840(char*, const char*);
extern "C" __declspec(noalias) void Append_1409B48F0(char*, size_t*, const char*, ...);

static FORCEINLINE void Escape(char* buffer, const char* key)
{
    char* out = buffer;
    for (; *key; ++key)
    {
        char c = *key;
        if (c == '\\' || c == '"')
        {
            if (out >= buffer + 254)
                break;
            *out++ = '\\';
        }
        else if (c == '\r')
        {
            if (out >= buffer + 254)
                break;
            out[0] = '\\';
            out[1] = 'r';
            out += 2;
            continue;
        }
        else if (c == '\n')
        {
            if (out >= buffer + 254)
                break;
            out[0] = '\\';
            out[1] = 'n';
            out += 2;
            continue;
        }
        else
        {
            if (out == buffer + 255)
                break;
        }
        *out++ = c;
    }
    *out = 0;
}
}

// @decomp va=0x1409a0d50 symbol=ClearBindings_1409A0D50 status=cleaned name=KeyboardBindingsPanel::ClearBindings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearBindings_1409A0D50(Bindings* self, bool unbind)
{
    char command[256];
    size_t length = Start_14029A840(command, "unbind_batch");
    for (int row = 0; row < self->list->methods->Count(self->list); ++row)
    {
        KeyValues* item = self->list->methods->GetItem(self->list, self->list->methods->ItemId(self->list, row));
        if (!item)
            continue;
        auto* column = g_Columns_14131AB00;
        for (size_t i = 0; i < 2; ++i, ++column)
        {
            if (unbind)
            {
                const char* key = GetString_140474AE0(item, *column, "");
                if (key && *key)
                {
                    char escaped[256];
                    Escape(escaped, key);
                    if (strlen(escaped) + 3 + length > sizeof(command))
                    {
                        command[length] = '\n';
                        command[length + 1] = 0;
                        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
                        length = Start_14029A840(command, "unbind_batch");
                    }
                    Append_1409B48F0(command, &length, " %s", escaped);
                }
            }
            if (auto field = FindKey_1404744E0(item, *column, true))
                SetString_140474FD0(field, "");
        }
        self->list->methods->ApplyChanges(self->list, row);
    }
    if (unbind)
    {
        Append_1409B48F0(command, &length, "\n");
        command[length] = 0;
        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
    }
    self->list->methods->Invalidate(self->list, false, false);
}
