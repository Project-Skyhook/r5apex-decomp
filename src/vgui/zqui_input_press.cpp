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
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    bool restrictSubtree;
    byte pad4a[5];
    Panel* subtree;
    Panel* listener;
    byte pad4b[0x68];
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
extern "C" KeyValues* IntegerKey_140472FB0(void*, const char*, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void Destroy_140473210(KeyValues*);
}

struct Surface {
    struct Methods {
        void* slots[84];
        void (*SetTopLevelFocus)(Surface*, Panel*);
    }* methods;
};
extern "C" Surface* surface_14D410958;
extern "C" void UpdateMouse_14051D3C0(Input*, int, int);

extern "C" void SetMouseCapture_14051D730(Input*, Panel*);
extern "C" Panel* GetMouseOver_14051CFA0(Input*);

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e940 symbol=Input_MousePressed_14051E940 status=cleaned name=vgui::Input::InternalMousePressed subsys=vgui_and_input
extern "C" bool Input_MousePressed_14051E940(Input* self, int code)
{
    bool handled = false;
    bool update = false;
    InputContext* context = self->Current();
    UpdateMouse_14051D3C0(self, context->mouseX, context->mouseY);
    Panel* target = context->over;
    Panel* capture = context->capture;
    if (capture && CanReceive(self, capture) && IsAllowed_14051D8A0(self, capture))
    {
        if (code == 113 || code == 114)
            return true;
        handled = true;
        const bool release = code == context->captureCode || context->captureCode == -1;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MousePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        target = context->capture;
        if (release)
            SetMouseCapture_14051D730(self, nullptr);
        update = true;
    }
    else if (context->focus && CanSend_14051D930(self, context->focus, true))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MousePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        handled = true;
        target = context->focus;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        update = true;
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
    }
    else if (context->subtree && context->listener)
    {
        Panel* over = GetMouseOver_14051CFA0(self);
        if (over && static_cast<bool>(!context->restrictSubtree) != IsAllowed_14051D8A0(self, over))
        {
            if (code == 113 || code == 114)
                return true;
            void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
            auto message = memory ? IntegerKey_140472FB0(memory, "UnhandledMouseClick", "code", code) : nullptr;
            vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->listener, message, nullptr, 0.0f);
            handled = true;
            target = context->listener;
            update = true;
        }
    }
    if (CanSend_14051D930(self, target, true))
        surface_14D410958->methods->SetTopLevelFocus(surface_14D410958, target);
    if (update)
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    return handled;
}
