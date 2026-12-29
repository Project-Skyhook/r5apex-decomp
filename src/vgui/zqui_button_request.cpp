// VGUI: responds to RequestInfo queries such as CanBeDefaultButton for vgui::Button.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte reserved[3], low;
    byte pad[0x14];
    int integer;
    byte pad2[12];
    byte type, flags;
    u16 high;
};
struct Keys
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(Keys*, int);
    }* methods;
};
struct Button
{
    struct Methods
    {
        void* slots[287];
        bool (*State)(Button*);
        void* unused[13];
        bool (*CanDefault)(Button*);
    }* methods;
    byte reserved[0x320];
    KeyValues* command;
};
extern "C" Keys g_KeySystem_141F105C0;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" bool LabelRequest_1404AC490(Button*, KeyValues*);

static FORCEINLINE const char* Name(KeyValues* kv)
{
    return kv ? g_KeySystem_141F105C0.methods->Name(&g_KeySystem_141F105C0, (kv->high << 8) | kv->low) : "";
}

static FORCEINLINE void SetInt(KeyValues* kv, const char* name, int n)
{
    if (auto field = FindKey_1404744E0(kv, name, true))
    {
        field->integer = n;
        field->type = 2;
    }
}
}

// @decomp va=0x140499190 symbol=Button_RequestInfo_140499190 status=cleaned name=Button_RequestInfo subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Button_RequestInfo_140499190(Button* self, KeyValues* kv)
{
    if (!Compare_140466D30(Name(kv), "CanBeDefaultButton"))
    {
        SetInt(kv, "result", self->methods->CanDefault(self) ? 1 : 0);
        return true;
    }
    if (!Compare_140466D30(Name(kv), "GetState"))
    {
        SetInt(kv, "state", self->methods->State(self));
        return true;
    }
    if (!Compare_140466D30(Name(kv), "GetCommand"))
    {
        if (self->command)
        {
            const char* text = GetString_140474AE0(self->command, "command", "");
            if (auto field = FindKey_1404744E0(kv, "command", true))
                SetString_140474FD0(field, text);
        }
        else if (auto field = FindKey_1404744E0(kv, "command", true))
            SetString_140474FD0(field, "");
        return true;
    }
    return LabelRequest_1404AC490(self, kv);
}
