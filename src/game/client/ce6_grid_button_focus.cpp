#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GridButton::vfunc_187 (GridButton_RequestFocus).
// ---------------------------------------------------------------------------

namespace {
struct Button;
struct KeyValues;
struct KeyValuesSystem;
struct Flyout;
struct FocusListener;
struct ButtonMethods {
    void* pad00[0x138 / 8];
    bool (*IsVisible)(Button*);
    void* pad140[(0x170 - 0x140) / 8];
    Button* (*GetParent)(Button*);
    void* pad178[(0x1c0 - 0x178) / 8];
    void (*Post)(Button*, KeyValues*);
    void* pad1c8[(0x1f8 - 0x1c8) / 8];
    bool (*IsEnabled)(Button*);
    void* pad200[(0x5d8 - 0x200) / 8];
    void (*RequestFocus)(Button*);
    void (*OnFocusLost)(Button*);
};
struct KeyValuesMethods {
    void* pad00;
    KeyValues* (*Allocate)(KeyValuesSystem*, size_t);
};
struct ListenerMethods {
    void (*OnSelected)(FocusListener*, Button*);
};
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct FocusListener { ListenerMethods* methods; };
struct Button {
    ButtonMethods* methods;
    byte pad008[0x18 - 8];
    int movement;
    byte pad01c[0x485 - 0x1c];
    bool focused;
    byte pad486[0x778 - 0x486];
    int index;
};
struct Flyout {
    byte pad000[0x2e8];
    Button* selected;
    FocusListener* listener;
};

extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues*, const char*, const char*, int);
extern "C" Button* PreviousButton_1404D3A90(Button*);
extern "C" Button* NextButton_1404D3930(Button*);
extern "C" void SetFocus_1404D3460(Button*);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_FlyoutType_14288DDB8[];
extern "C" Flyout* DynamicCast_14119FA5C(Button*, int, const void*, const void*, int);

}

// @decomp va=0x14092ecb0 symbol=GridButton_RequestFocus status=cleaned name=GridButton::vfunc_187 subsys=client_entities
extern "C" void GridButton_RequestFocus(Button* button) {
    const bool visible = button->methods->IsVisible(button);
    const int initialCount = 0;
    if (!visible && button->movement != 5) {
        KeyValues* message = g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, 0x50);
        if (message) {
            message = InitKeyValueInt_140472FB0(message, "ScrollToItem", "nIndex", button->index);
        } else {
            message = nullptr;
        }
        button->methods->Post(button, message);
    }
    if (!button->methods->IsEnabled(button)) {
        Button* replacement = button;
        int count = initialCount;
        if (button->movement) {
            do {
                replacement = PreviousButton_1404D3A90(replacement);
                if (!replacement)
                    return;
                if (replacement->methods->IsEnabled(replacement) && replacement->methods->IsVisible(replacement))
                    break;
                ++count;
                if (replacement == button)
                    return;
            } while (count < 1000);
        } else {
            do {
                replacement = NextButton_1404D3930(replacement);
                if (!replacement)
                    return;
                if (replacement->methods->IsEnabled(replacement) && replacement->methods->IsVisible(replacement))
                    break;
                ++count;
                if (replacement == button)
                    return;
            } while (count < 1000);
        }
        if (replacement != button) {
            button->methods->OnFocusLost(button);
            replacement->methods->RequestFocus(replacement);
        }
    } else {
        SetFocus_1404D3460(button);
        Button* parent = button->methods->GetParent(button);
        if (Flyout* flyout = DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_FlyoutType_14288DDB8, initialCount)) {
            FocusListener* listener = flyout->listener;
            flyout->selected = button;
            if (listener) {
                listener->methods->OnSelected(listener, button);
            }
        }
        button->focused = true;
    }
}
