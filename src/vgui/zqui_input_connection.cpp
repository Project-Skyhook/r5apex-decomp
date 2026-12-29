#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    byte pad2[0x18];
    Panel* modal;
    byte pad3[0xa0];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerPair_140473140(void*, const char*, const char*, int, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Destroy_140473210(KeyValues*);
}

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)focus)))->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e470 symbol=Input_ControllerConnectionChanged_14051E470 status=cleaned name=vgui::Input::InternalControllerConnectionChanged subsys=vgui_and_input
extern "C" bool Input_ControllerConnectionChanged_14051E470(Input* self, bool connected, int controllerId)
{
    InputContext* context = self->Current();
    Panel* focus = context->focus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "ControllerConnectionChanged", "connected", connected, "controllerId", controllerId) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        bool handled = true;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
        return handled;
    }
    return false;
}
